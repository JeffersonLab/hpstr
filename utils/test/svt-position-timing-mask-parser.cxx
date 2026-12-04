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
    "# hpstr-svt-timing-v1\nrun,begin_ti_ns,end_ti_ns_exclusive,state\n";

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
        "", "1,2,3,unknown", "1,2,3,off,", "1,2,off", "1,2,2,guard", "1,3,2,off",
        "0,2,3,off", "1,-1,2,off", "1,1.5,2,off", "1,1,2e1,off", "2147483648,2,3,off",
        "1,0,9223372036854775808,off", "1,2,3,off\n1,1,2,guard",
        "1,2,5,off\n1,4,6,guard", "2,2,5,off\n1,5,6,guard"}) {
        file.write(header + row);
        requireRejected(file.path);
    }

    file.write(header +
        "1,0,1,nominal\n1,1,2,guard\n1,9007199254740993,9007199254740994,off\n"
        "2,9007199254740993,9223372036854775807,nominal");
    const SvtPositionTimingMask mask(file.path);
    using State = SvtPositionTimingMask::State;
    const auto expect = [&](int run, std::int64_t ti, State state) {
        if (mask.classify(run, ti) != state)
            throw std::runtime_error("wrong state at run " + std::to_string(run) + ", TI " + std::to_string(ti));
    };
    expect(1, -1, State::Uncovered);
    expect(1, 0, State::Nominal);
    expect(1, 1, State::Guard);
    expect(1, 2, State::Uncovered);
    expect(1, 9007199254740992, State::Uncovered);
    expect(1, 9007199254740993, State::Off);
    expect(1, 9007199254740994, State::Uncovered);
    expect(2, 9007199254740993, State::Nominal);
    expect(2, 9223372036854775807, State::Uncovered);
    expect(3, 9007199254740993, State::Uncovered);
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
