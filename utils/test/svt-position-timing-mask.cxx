#include "SvtPositionTimingMask.h"

#include <cstdint>
#include <iostream>

using State = SvtPositionTimingMask::State;

struct Query {
    int run;
    std::int64_t time;
    State expected;
};

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: svt-position-timing-mask-test MASK.csv\n";
        return 2;
    }
    const SvtPositionTimingMask mask(argv[1]);
    // These integer boundaries come from the frozen run 14493 calibration.
    // Run-end timestamps in the calibration are inclusive at both limits.
    const Query cases[] = {
        {14493, 3195954170, State::Uncovered},
        {14493, 3195954171, State::Guard},
        {14493, 5256449865, State::Guard},
        {14493, 5256449866, State::Nominal},
        {14493, 3523033348945, State::Nominal},
        {14493, 3523033348946, State::Guard},
        {14493, 3525099734181, State::Guard},
        {14493, 3525099734182, State::Off},
        {14493, 3667153648879, State::Off},
        {14493, 3667153648880, State::Guard},
        {14493, 3669220350222, State::Guard},
        {14493, 3669220350223, State::Uncovered},
        // The same TI occurs in other runs and does not designate a global time.
        {14567, 3525099734182, State::Nominal},
        {14562, 3525099734182, State::Uncovered},
        {14494, 3525099734182, State::Uncovered},
        // Run 14243 changes in the other direction, from off to nominal.
        {14243, 342823994534, State::Off},
        {14243, 342823994535, State::Guard},
        {14243, 344870441074, State::Nominal},
        {14493, 0, State::Uncovered},
        {14493, -1, State::Uncovered},
    };
    for (const auto& query : cases) {
        if (mask.classify(query.run, query.time) != query.expected) {
            std::cerr << "Unexpected classification at run " << query.run
                      << ", TI " << query.time << " ns\n";
            return 1;
        }
    }
    return 0;
}
