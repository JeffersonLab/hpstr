#include "SvtPositionTimingMask.h"

#include <cstdint>
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: svt-position-timing-mask <distributed-mask.csv>\n";
        return 2;
    }
    const SvtPositionTimingMask mask(argv[1]);
    using State = SvtPositionTimingMask::State;
    struct Case {
        int run;
        std::int64_t time;
        State state;
        bool veto;
    };
    // Independent integer boundaries from the frozen 2021 motor/DAQ calibration.
    // Both transition directions, exact 10-second padding edges and the
    // inclusive upper endpoint of the run 14493 log are represented.
    const Case cases[] = {
        {14493, 3195954171, State::Guard, false},
        {14493, 5256449866, State::Nominal, false},
        {14493, 3513033348945, State::Nominal, false},
        {14493, 3513033348946, State::Nominal, true},
        {14493, 3523033348945, State::Nominal, true},
        {14493, 3523033348946, State::Guard, true},
        {14493, 3525099734182, State::Off, true},
        {14493, 3667153648879, State::Off, true},
        {14493, 3667153648880, State::Guard, true},
        {14493, 3669220350222, State::Guard, true},
        {14243, 342823994534, State::Off, true},
        {14243, 342823994535, State::Guard, true},
        {14243, 344870441074, State::Nominal, true},
        {14243, 354870441073, State::Nominal, true},
        {14243, 354870441074, State::Nominal, false},
        {14493, 3669220350223, State::OutsideSupport, false},
        {14166, 1435435371419, State::OutsideSupport, true},
        {14166, 1435435371420, State::Nominal, false},
        {14166, 1517199283589, State::OutsideSupport, true},
        {14592, 111014255127, State::OutsideSupport, true},
        {14592, 111014255128, State::Guard, true},
        {14592, 121014255128, State::Off, true},
        {14592, 562949664528, State::Off, true},
        {14592, 562949664529, State::Guard, true},
        {14592, 572949664529, State::OutsideSupport, true},
        {14236, 1000000000, State::Uncalibrated, true},
        {14492, 3525099734182, State::Uncovered, false},
    };
    for (const auto& c : cases) {
        const auto actual = mask.classify(c.run, c.time);
        if (actual.state != c.state || actual.veto != c.veto) {
            std::cerr << "Wrong SVT decision at run " << c.run << ", TI " << c.time << '\n';
            return 1;
        }
    }
    return 0;
}
