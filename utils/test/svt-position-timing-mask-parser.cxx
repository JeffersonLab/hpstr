#include "SvtPositionTimingMask.h"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unistd.h>

namespace {
const std::string header =
    "# hpstr-svt-position-v2\nrun,begin_ti_ns,end_ti_ns_exclusive,state,veto\n";

struct MaskFile {
    char path[36] = "/tmp/hpstr-svt-mask-XXXXXX";
    MaskFile() {
        const int fd = mkstemp(path);
        if (fd == -1) throw std::runtime_error("could not create test file");
        close(fd);
    }
    ~MaskFile() { std::remove(path); }

    void write(const std::string& contents) const {
        std::ofstream out(path);
        out.exceptions(std::ios::badbit | std::ios::failbit);
        out << contents;
        out.close();
    }
};

void requireRejected(const std::string& path) {
    try {
        SvtPositionTimingMask mask(path);
    } catch (const std::runtime_error&) {
        return;
    }
    throw std::runtime_error("accepted invalid mask " + path);
}
}

int main() try {
    const MaskFile file;
    requireRejected(std::string(file.path) + ".missing");
    for (const std::string invalid : {"", "bad header", "# hpstr-svt-timing-v2\n"}) {
        file.write(invalid);
        requireRejected(file.path);
    }
    for (const std::string row : {
        "1,*,*,outside_support,1", "1,2,3,unknown,0", "1,2,3,off,1,", "1,2,off", "1,2,2,guard,1", "1,3,2,off,1",
        "0,2,3,off,1", "1,-1,2,off,1", "1,1.5,2,off,1", "1,1,2e1,off,1", "2147483648,2,3,off,1",
        "1,0,9223372036854775808,off,1", "1,2,3,off,1\n1,1,2,guard,0",
        "1,2,5,off,1\n1,4,6,guard,0", "2,2,5,off,1\n1,5,6,guard,0", "1,2,3,off,0",
        "1,2,3,off,2", "1,2,3,nominal,", "1,2,3,off", "1,2,3,uncovered,1"}) {
        file.write(header + "1,*,*,outside_support,1\n" + row);
        requireRejected(file.path);
    }

    for (const std::string invalid : {
        "", "1,*,*,outside_support,0", "1,0,1,off,1", "1,*,*,uncalibrated,0", "1,*,*,nominal,0",
        "1,*,*,off,1\n1,0,2,off,1", "1,*,*,uncalibrated,1\n1,0,2,nominal,0",
        "2,*,*,outside_support,0\n1,*,*,outside_support,0"}) {
        file.write(header + invalid);
        requireRejected(file.path);
    }
    file.write(header +
        "1,*,*,outside_support,1\n"        "1,0,1,nominal,0\n1,1,2,guard,1\n1,2,12,nominal,1\n1,12,20,nominal,0\n"
        "1,9007199254740993,9007199254740994,off,1\n2,*,*,outside_support,0\n"
        "2,9007199254740993,9223372036854775807,guard,0\n3,*,*,uncalibrated,1\n4,*,*,off,1");
    const SvtPositionTimingMask mask(file.path);
    using State = SvtPositionTimingMask::State;
    const auto expect = [&](int run, std::int64_t ti, State state, bool veto) {
        const auto decision = mask.classify(run, ti);
        if (decision.state != state || decision.veto != veto)
            throw std::runtime_error("wrong decision at run " + std::to_string(run) + ", TI " + std::to_string(ti));
    };
    expect(1, -1, State::OutsideSupport, true);
    expect(1, 0, State::Nominal, false);
    expect(1, 1, State::Guard, true);
    expect(1, 2, State::Nominal, true);
    expect(1, 11, State::Nominal, true);
    expect(1, 12, State::Nominal, false);
    expect(1, 20, State::OutsideSupport, true);
    expect(1, 9007199254740992, State::OutsideSupport, true);
    expect(1, 9007199254740993, State::Off, true);
    expect(1, 9007199254740994, State::OutsideSupport, true);
    expect(2, 9007199254740993, State::Guard, false);
    expect(2, 9223372036854775807, State::OutsideSupport, false);
    expect(3, 9007199254740993, State::Uncalibrated, true);
    expect(4, 100, State::Off, true);
    expect(5, 100, State::Uncovered, false);
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
