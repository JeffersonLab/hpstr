#include "GenSliceVariables.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace utils {

namespace {

using P3 = std::array<double, 3>;

bool addUnique(std::vector<P3>& v, const P3& p) {
    for (const auto& q : v)
        if (std::fabs(q[0] - p[0]) < 1e-6 && std::fabs(q[1] - p[1]) < 1e-6 && std::fabs(q[2] - p[2]) < 1e-6)
            return false;
    v.push_back(p);
    return true;
}

// invariant mass of two massless particles
double masslessPairMass(const P3& a, const P3& b) {
    const double ea = std::sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
    const double eb = std::sqrt(b[0] * b[0] + b[1] * b[1] + b[2] * b[2]);
    const double m2 = 2.0 * (ea * eb - (a[0] * b[0] + a[1] * b[1] + a[2] * b[2]));
    return std::sqrt(std::max(m2, 0.0));
}

}  // namespace

GenSliceVars genSliceVariables(const std::vector<MCParticle*>& mcps) {
    std::vector<P3> pos, ele, gam;
    GenSliceVars out;
    for (const MCParticle* mcp : mcps) {
        if (mcp == nullptr || mcp->getGenStatus() != 3) continue;
        const auto m = mcp->getMomentum();
        const P3 p{m.at(0), m.at(1), m.at(2)};
        bool added = false;
        switch (mcp->getPDG()) {
            case -11: added = addUnique(pos, p); break;
            case 11:
            case 13: added = addUnique(ele, p); break;
            case 22: added = addUnique(gam, p); break;
            default: break;
        }
        if (added) out.n_status3++;
    }
    for (const auto& e : ele) {
        for (const auto& p : pos) out.s_ee = std::max(out.s_ee, masslessPairMass(p, e));
        for (const auto& g : gam) out.s_egamma = std::max(out.s_egamma, masslessPairMass(e, g));
    }
    return out;
}

}  // namespace utils
