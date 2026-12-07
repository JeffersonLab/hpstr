#pragma once

#include <vector>

#include "MCParticle.h"

namespace utils {

/**
 * @brief Generator-level slicing variables of the mass-sliced LHE background samples
 *
 * Computed from the generator-level (GenStatus 3) MCParticle copies. Duplicate copies (RAD carries
 * two identical sets) are removed by momentum; leptons are treated as massless, as in the generator
 * cuts.
 *
 *   s_ee      = max over the generated electrons e-_i of m(e+, e-_i). This is the tritrig slicing
 *               variable (max over the two e+e- pairings) and the RAD one (max(m(e+e-),
 *               m(e+, recoil e-))); a status-3 mu- (the LHE recoil in RAD) counts as an electron.
 *   s_egamma  = max over generated (e-, gamma) pairs of m(e-, gamma): the WAB slicing variable.
 *   n_status3 = number of unique status-3 e+, e-/mu- and photons.
 *
 * s_ee and s_egamma are -1 when the needed particles are absent (e.g. events without status-3 copies).
 */
struct GenSliceVars {
    double s_ee{-1.0};
    double s_egamma{-1.0};
    int n_status3{0};
};

/**
 * @brief Compute the slicing variables from an event's MCParticle collection
 *
 * @param mcps The event's MC particles (null entries are skipped)
 * @return The slicing variables; see GenSliceVars
 */
GenSliceVars genSliceVariables(const std::vector<MCParticle*>& mcps);

}  // namespace utils
