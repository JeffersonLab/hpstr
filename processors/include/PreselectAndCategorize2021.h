/*
 * @file PreselectAndCategorize.h
 * @author Sarah Gaiser adapting Tom Eichlersmith's PreselectAndCategorize
 * @date Apr 2025
 */

#ifndef __PRESELECT_AND_CATEGORIZE_2021_H__
#define __PRESELECT_AND_CATEGORIZE_2021_H__

#include <optional>
#include <sstream>
#include <string>
#include <set>


#include "Math/Vector4D.h"
#include "PreselectAndCategorize.h"
#include "TMath.h"
#include "TSData.h"
#include "SvtPositionTimingMask.h"
#include "TH2D.h"
#include "TrackBiasingTool.h"
#include "TrackCorrector.h"
#include "TrackSmearingTool.h"
#include "TruthMatchingUtils.h"
#include "TrackTools.h"

class PreselectAndCategorize2021 : public PreselectAndCategorize {
  public:
    PreselectAndCategorize2021(const std::string& name, Process& process) : PreselectAndCategorize(name, process) {}
    ~PreselectAndCategorize2021() = default;
    virtual void configure(const ParameterSet& parameters) final;
    virtual void initialize(TTree* tree) final;
    virtual void setFile(TFile* out_file) final;
    virtual bool process(IEvent* ievent) final;
    virtual void finalize() final;

  private:
    std::optional<SvtPositionTimingMask> svtPositionMask_;
    std::unique_ptr<TH2D> svtPositionCounts_;
    bool applySvtPositionVeto_{false};

    std::string trkColl_{"KalmanFullTracks"};
    // std::string hitColl_{"SiClustersOnTrack"};
    // Track corrections: one TrackCorrector JSON; the per-job settings below stay parameters.
    std::string trackCorrectionsCfg_{""};  // TrackCorrector JSON ("" = no track corrections)
    std::shared_ptr<TrackCorrector> corrector_;
    std::shared_ptr<TrackCorrector> recoilCorrector_;  //!< same JSON, no truth-match requirement (recoil tracks lack truth links)
    int smearingSeed_{42};  // configurable seed (default 42 for backward compat)
    bool doSmearing_{true};      // MC smearing on/off for this job
    int requireTruthMatch_{-1};  // require truth match for smearing; -1 = use the JSON value
    int smearZ0_{-1};            // MC z0 smearing; -1 = use the JSON value, 0 = off, 1 = on
    bool isSimpSignal_{false};
    bool isApSignal_{false};
    int apPDG_{622};  // PDG code for A': 622 for displaced, 623 for prompt
    bool debug_{false};  // debug output for smearing validation
    bool disablePreselection_{false};  // if true, skip all vertex-level cuts
    bool disableTimingCuts_{false};    // if true, skip all track/cluster timing cuts
    bool disableVertexChi2Cut_{false}; // if true, skip the vertex chi2 cut
    bool requireSingleVertex_{true};   // if true (default), veto events with >=2 preselected
                                       // vertices; if false, keep the event and select the
                                       // preselected vertex with the lowest vertex chi2 instead
    bool useVertexMomentum_{true};     // if true, replace each particle's track momentum with the
                                       // vertex-fitted momentum (P1/P2); if false, keep the
                                       // standalone track-fit momentum
    int minHits_{10};  // default minimum number of 2D tracker hits; fallback for both tracks
    int eleMinHits_{10};  // minimum number of 2D tracker hits required for the electron track
    int posMinHits_{10};  // minimum number of 2D tracker hits required for the positron track
    std::string triggerSelection_{"singles2"};  // which trigger to require: "singles2" (default,
                                                // singles2||singles3) or "pairs" (OR of all pair triggers)
    double psumCut_{-1.0};  // minimum psum (|p_{e-} + p_{e+}|) [GeV]; filtering disabled when < 0
    double beamE_{3.74};          // beam energy [GeV] used for recoil inference
    double thetaBeamMrad_{30.5};  // beam angle [mrad] used for recoil inference
    std::vector<double> determine_time_cuts(bool isData, int runNumber);
    std::vector<double> time_cuts_{6.9, 5.2, 9.0};

    // Diagnostics for the requireSingleVertex_=false best-chi2 selection: filled whenever an
    // event has >=2 preselected vertices, regardless of whether requireSingleVertex_ would have
    // vetoed it, so the effect of relaxing the veto can be studied even with it left enabled.
    std::unique_ptr<TH1F> multivtx_chosen_chi2_h_;    // chi2 of the vertex that would be chosen
    std::unique_ptr<TH1F> multivtx_discarded_chi2_h_; // chi2 of every other preselected vertex

    // Inferred recoil-electron angle relative to the beam direction, in mrad.
    // The recoil 3-momentum is reconstructed from momentum conservation:
    //   p_recoil = p_beam - p_ele - p_pos
    // and theta_R is the angle between p_recoil and the beam direction.
    double calculate_theta_R(const TVector3& ele_mom, const TVector3& pos_mom) const;

    bool saveAllTracks_{false}; // if true, save all tracks in the event
    bool calcMultiTrackVars_{false}; // if true, calculate event-level variables (min_dTanlambda, etc.)
    bool copyHitLevel_{false};  // if true, legs take hit-level arrays and kinks from trkColl_ (matched by ID)
    long nHitLevelNoMatch_{0};  // legs with no trkColl_ track of the same ID
    long nNoSwapRobust_{0};     // matched legs without any swap gain or leave-one-out shift (KFSwapRobust)

    // Minimum 2D tracker hits for all_preselected_tracks. 
    // Negative (default) means follow the preselection
    int extraTrackMinHits_{-1};

    int input_entry_{-1};

    // Reconstructed recoil-electron candidates (momentum-scale calibration with
    // fully resolved tridents). Off by default; physics output is unchanged.
    // Candidates: e- tracks in trkColl_ that are not the vertex electron, with
    // |t_trk - t_pair| < recoilTimeWindow_ (wide, so a Delta-t sideband is kept),
    // n_hits >= recoilMinHits_, chi2/ndf <= recoilMaxChi2Ndf_ and p >= recoilMinP_.
    bool saveRecoilCandidates_{false};
    double recoilTimeWindow_{20.0};  // ns, relative to the mean e-/e+ track time
    int recoilMinHits_{8};
    double recoilMaxChi2Ndf_{20.0};
    double recoilMinP_{0.0};  // GeV
    void fillRecoilCandidates(Track& ele_trk, Track& pos_trk);

    Track createInferredTrack(Vertex* vtx, Track* ele_track, Track* pos_track);

    bool isQualityTrack(Track* trk, const Particle& pos) const;
    void calculatePairwiseQuantities(const std::vector<Track*>& all_tracks,  Particle& ele, Particle& pos);
};

#endif  //__PRESELECT_AND_CATEGORIZE_2021_H__
