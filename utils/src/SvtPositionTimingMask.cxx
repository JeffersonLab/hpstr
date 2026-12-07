#include "SvtPositionTimingMask.h"

#include <algorithm>
#include <charconv>
#include <fstream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <system_error>

namespace {
template <typename T>
bool readUnsignedDecimal(const std::string& field, T& value) {
    if (field.empty() || field.front() < '0' || field.front() > '9') return false;
    const auto end = field.data() + field.size();
    const auto result = std::from_chars(field.data(), end, value);
    return result.ec == std::errc{} && result.ptr == end;
}

// Accept both Unix and Windows line endings.
bool readLine(std::istream& input, std::string& line) {
    if (!std::getline(input, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return true;
}
}

SvtPositionTimingMask::SvtPositionTimingMask(const std::string& path) {
    std::ifstream input(path);
    if (!input) throw std::runtime_error("Could not open SVT position timing mask: " + path);

    std::size_t lineNumber = 1;
    const auto invalid = [&](const std::string& detail) {
        return std::runtime_error(path + ":" + std::to_string(lineNumber) + ": " + detail);
    };
    std::string line;
    if (!readLine(input, line) || line != "# hpstr-svt-position-v2")
        throw invalid("expected # hpstr-svt-position-v2");
    ++lineNumber;
    if (!readLine(input, line) || line != "run,begin_ti_ns,end_ti_ns_exclusive,state,veto")
        throw invalid("expected run,begin_ti_ns,end_ti_ns_exclusive,state,veto");

    while (readLine(input, line)) {
        ++lineNumber;
        std::istringstream row(line);
        std::string runField, beginField, endField, stateField, vetoField;
        int run;
        if (!std::getline(row, runField, ',') || !std::getline(row, beginField, ',') ||
            !std::getline(row, endField, ',') || !std::getline(row, stateField, ',') ||
            !std::getline(row, vetoField) || !readUnsignedDecimal(runField, run) || run == 0)
            throw invalid("expected run,begin,end,state,veto");
        Decision decision;
        if (stateField == "off") decision.state = State::Off;
        else if (stateField == "nominal") decision.state = State::Nominal;
        else if (stateField == "guard") decision.state = State::Guard;
        else if (stateField == "uncalibrated") decision.state = State::Uncalibrated;
        else if (stateField == "outside_support") decision.state = State::OutsideSupport;
        else throw invalid("unknown SVT position state");

        if (vetoField == "0") decision.veto = false;
        else if (vetoField == "1") decision.veto = true;
        else throw invalid("expected veto 0 or 1");
        if ((decision.state == State::Off || decision.state == State::Uncalibrated) && !decision.veto)
            throw invalid("off and uncalibrated states require veto=1");

        if (!runs_.empty() && run < runs_.rbegin()->first)
            throw invalid("runs must be sorted");
        if (beginField == "*" && endField == "*") {
            if (decision.state != State::Off && decision.state != State::Uncalibrated &&
                decision.state != State::OutsideSupport)
                throw invalid("run default must be off, uncalibrated or outside_support");
            if (!runs_.emplace(run, Run{decision, {}}).second)
                throw invalid("duplicate run default");
            continue;
        }
        const auto found = runs_.find(run);
        if (found == runs_.end()) throw invalid("each run must begin with a *,* default");
        if (found->second.fallback.state != State::OutsideSupport)
            throw invalid("time intervals require an outside_support run default");
        if (decision.state != State::Off && decision.state != State::Nominal && decision.state != State::Guard)
            throw invalid("timed intervals require a physical position state");
        Interval interval{0, 0, decision};
        if (!readUnsignedDecimal(beginField, interval.begin) || !readUnsignedDecimal(endField, interval.end) ||
            interval.begin >= interval.end)
            throw invalid("interval must have increasing unsigned decimal TI bounds");
        auto& intervals = found->second.intervals;
        if (!intervals.empty() && interval.begin < intervals.back().end)
            throw invalid("intervals must be sorted and disjoint");
        intervals.push_back(interval);
    }
    if (input.bad()) throw invalid("error reading SVT position timing mask");
    if (runs_.empty()) throw invalid("mask contains no runs");
    for (const auto& [run, coverage] : runs_) {
        if (coverage.fallback.state == State::OutsideSupport && coverage.intervals.empty())
            throw invalid("run " + std::to_string(run) + " has outside_support default without timed intervals");
    }
}

SvtPositionTimingMask::Decision SvtPositionTimingMask::classify(int run, std::int64_t ti_ns) const {
    const auto found = runs_.find(run);
    if (found == runs_.end()) return {State::Uncovered, false};
    const auto& intervals = found->second.intervals;
    const auto next = std::upper_bound(intervals.begin(), intervals.end(), ti_ns,
                                       [](std::int64_t time, const Interval& span) { return time < span.begin; });
    if (next == intervals.begin()) return found->second.fallback;
    const auto& span = *std::prev(next);
    return ti_ns < span.end ? span.decision : found->second.fallback;
}
