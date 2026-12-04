#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

/** SVT mechanical position from calibrated half-open intervals in the DAQ TI clock. */
class SvtPositionTimingMask {
  public:
    enum class State { Nominal, Off, Guard, Uncovered };

    /** Load and validate a version-1 CSV. An invalid or empty mask throws. */
    explicit SvtPositionTimingMask(const std::string& path);

    /** Gaps, unknown runs and times outside calibrated support are Uncovered. */
    State classify(int run, std::int64_t ti_ns) const;

  private:
    struct Interval {
        std::int64_t begin;
        std::int64_t end;
        State state;
    };
    std::map<int, std::vector<Interval>> intervals_;
};
