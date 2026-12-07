#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

/** SVT mechanical position from calibrated half-open intervals in the DAQ TI clock. */
class SvtPositionTimingMask {
  public:
    // Stored in the output tree. Keep the integer values stable.
    enum class State {
        Nominal = 0, Off = 1, Guard = 2, Uncovered = 3,
        Uncalibrated = 4, OutsideSupport = 5
    };

    struct Decision {
        State state;
        bool veto;
    };

    /** Load and validate a version-2 CSV. An invalid or empty mask throws. */
    explicit SvtPositionTimingMask(const std::string& path);

    /** Look up the interval, then the explicit run default; unlisted runs pass as Uncovered. */
    Decision classify(int run, std::int64_t ti_ns) const;

  private:
    struct Interval {
        std::int64_t begin;
        std::int64_t end;
        Decision decision;
    };
    struct Run {
        Decision fallback;
        std::vector<Interval> intervals;
    };
    std::map<int, Run> runs_;
};
