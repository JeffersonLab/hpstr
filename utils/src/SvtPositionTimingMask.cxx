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
    if (!readLine(input, line) || line != "# hpstr-svt-timing-v1")
        throw invalid("expected # hpstr-svt-timing-v1");
    ++lineNumber;
    if (!readLine(input, line) || line != "run,begin_ti_ns,end_ti_ns_exclusive,state")
        throw invalid("expected run,begin_ti_ns,end_ti_ns_exclusive,state");

    while (readLine(input, line)) {
        ++lineNumber;
        std::istringstream row(line);
        std::string runField, beginField, endField, stateField;
        int run;
        Interval interval;
        if (!std::getline(row, runField, ',') || !std::getline(row, beginField, ',') ||
            !std::getline(row, endField, ',') || !std::getline(row, stateField) ||
            !readUnsignedDecimal(runField, run) || run == 0 ||
            !readUnsignedDecimal(beginField, interval.begin) || !readUnsignedDecimal(endField, interval.end))
            throw invalid("expected a positive run, unsigned decimal TI bounds and a position state");
        if (interval.begin >= interval.end) throw invalid("interval must have positive duration");
        if (stateField == "off") interval.state = State::Off;
        else if (stateField == "nominal") interval.state = State::Nominal;
        else if (stateField == "guard") interval.state = State::Guard;
        else throw invalid("expected state off, nominal or guard");

        if (!intervals_.empty() && run < intervals_.rbegin()->first)
            throw invalid("runs must be sorted");
        auto& intervals = intervals_[run];
        if (!intervals.empty() && interval.begin < intervals.back().end)
            throw invalid("intervals must be sorted and disjoint");
        intervals.push_back(interval);
    }
    if (input.bad()) throw invalid("error reading SVT position timing mask");
    if (intervals_.empty()) throw invalid("mask contains no intervals");
}

SvtPositionTimingMask::State SvtPositionTimingMask::classify(int run, std::int64_t ti_ns) const {
    const auto found = intervals_.find(run);
    if (found == intervals_.end()) return State::Uncovered;
    const auto& intervals = found->second;
    const auto next = std::upper_bound(intervals.begin(), intervals.end(), ti_ns,
                                       [](std::int64_t time, const Interval& span) { return time < span.begin; });
    if (next == intervals.begin()) return State::Uncovered;
    const auto& span = *std::prev(next);
    return ti_ns < span.end ? span.state : State::Uncovered;
}
