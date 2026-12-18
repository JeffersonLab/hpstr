/**
 * @file Track.h
 * @brief Class used to encapsulate track information.
 * @author Omar Moreno, SLAC National Accelerator Laboratory
 * @author PF, SLAC National Accelerator Laboratory
 */

#ifndef _TRACK_H_
#define _TRACK_H_

//----------------//
//   C++ StdLib   //
//----------------//
#include <cstdio>
#include <vector>
#include <cmath>

//----------//
//   ROOT   //
//----------//
#include "TObject.h"
#include "TClonesArray.h"
#include "TRefArray.h"
#include "TRef.h"


//TODO static?
namespace TRACKINFO {
    enum STRATEGY  {MATCH = 0, S345, S456, S123C4, S123C5, GBL};
}

class Track : public TObject {

    public:

        /** Constructor */
        Track();

        /** Destructor */
        ~Track();

        /** Reset the Track object */ 
        void Clear(Option_t *option="");

        /**
         * Add a reference to an TrackerHit.
         *
         * @param hit : A TrackerHit object
         */
        void addHit(TObject* hit); 
        
        /**
         * Set the reference to a truth object
         * 
         * @param track : A truth object (truth track)
         */
        
        void setTruthLink(TObject* obj) {truth_link_ = obj;};
        TRef getTruthLink() {return truth_link_;}
        
        /** 
         * @return A reference to the hits associated with this track. 
         */
        TRefArray getSvtHits() const { return tracker_hits_; };
        
        /**
         * Set the track parameters.
         *
         * @param d0 Distance of closest approach to the reference point.
         * @param phi0 The azimuthal angle of the momentum at the distance of
         *             closest approach. 
         * @param omega The curvature of the track.
         * @param tan_lambda The slope of the track in the SY plane.
         * @param z0 The y position of the track at the distance of closest 
         *           approach.
         */
        void setTrackParameters(const double d0, 
                                const double phi0, 
                                const double omega, 
                                const double tan_lambda,
                                const double z0);
        
        /** @return The track parameters. */ 
        std::vector<double> getTrackParameters(); 
        
        
        double getD0       () const {return d0_;}
        double getPhi      () const {return phi0_;}
        void   setPhi      (const double phi0) {phi0_ = phi0;}
        double getOmega    () const {return omega_;}
        void   setOmega    (const double omega) {omega_ = omega;}
        double getTanLambda() const {return tan_lambda_;}
        double getZ0       () const {return z0_;}
        void   setZ0       (const double z0) {z0_ = z0;}
        
        /** Set the covariance matrix **/
        void setCov(const std::vector<float>& cov) {cov_ = cov;}
        
        std::vector<float> getCov() {return cov_;}

        std::vector<int> getHitLayers() {return hit_layers_;}
        void addHitLayer(int layer) {hit_layers_.push_back(layer);}
        
        void addMcpHit(int layer, int mcpID) {mcp_hits_.push_back(std::make_pair(layer,mcpID));}
        std::vector<std::pair<int,int>> getMcpHits() {return mcp_hits_;}
        
        double getD0Err () const {return sqrt(cov_[0]);}
        double getPhiErr () const {return sqrt(cov_[2]);}
        double getOmegaErr () const {return sqrt(cov_[5]);}
        double getTanLambdaErr () const {return sqrt(cov_[14]);}
        double getZ0Err() const {return sqrt(cov_[9]);}
        //double getPtErr() const { return pt_err;}

        void setNdf(const float ndf) {ndf_ = ndf;}
        double getNdf() const {return ndf_;}

        /**
         * Set the chi^2 of the fit to the track.
         *
         * @param chi2 The chi^2 of the fit to the track.
         */
        void setChi2(const double chi2) { chi2_ = chi2; };

        /** @return the chi^2 of the fit to the track. */
        double getChi2() const { return chi2_; };

        /** @return the chi^2 / ndf of the fit to the track. */
        double getChi2Ndf() const { 
            //avoid check for 0
            if (ndf_ > 1e-6) 
                return chi2_ / ndf_;
            else  
                return -999;
        };

        /**
         * Set the isolation variable of the given layer.
         *
         * @param layer Layer number associated with the given isolation value.
         * @param isolation The isolation variable. 
         */ 
        void setIsolation(const int layer, const double isolation) { isolation_[layer] = isolation; };


        /**
         * Get the isolation value of the given layer.
         *
         * @param layer The SVT layer of interest.
         * @return The isolation value of the given layer.
         */
        double getIsolation(const int layer) const { return isolation_[layer]; }; 


        /** @param track_time The track time. */
        void setTrackTime(const double track_time) { track_time_ = track_time; };

        /**
         * Get the time of the track.
         *
         * @return The track time.
         */
        double getTrackTime() const { return track_time_; }; 

        /**
         * The the volume (Top/Bottom) that the track is located in.
         *
         * @param track_volume The track volume.
         */
        void setTrackVolume(const int track_volume) { track_volume_ = track_volume; };

        /**
         * Set the Particle associated with this track.  This can be used to
         * retrieve additional track properties such as the momentum and charge.
         *
         * @param particle : Final state particle associated with this track
         */
        void setParticle(TObject* particle) { particle_ = particle; };

        /** @return The {@link Particle} associated with this track. */
        TObject* getParticle() const { return static_cast<TObject*>(particle_.GetObject()); }; 

        /**
         * Set the extrapolated track position at the Ecal face. The 
         * extrapolation is assumed to use the full 3D field map.
         *
         * @parm position The extrapolated track position at the Ecal
         */
        void setPositionAtEcal(const double* position);

        /** @return Extrapolated track position at Ecal face. */
        std::vector<double> getPositionAtEcal(); 

        /**
         * Set the track state position. The 
         * extrapolation is assumed to use the full 3D field map.
         *
         * @parm position The extrapolated track position at track state
         */
        void setPosition(const double* position);

        /** @return Extrapolated track position. */
        std::vector<double> getPosition(); 

        /**
         * Set the track type.  For more details, see {@link StrategyType} and
         * {@link TrackType}.
         *
         * @param type The track type. 
         */
        void setType(const int type) { type_ = type; }; 

        /** @return The track type. */
        int getType() const { return type_; }; 

        /** @return The track decoded type: GSSSSM. */

        //Run Dependent Corrections
        void applyCorrection(std::string var, double correction);

        //bit1
        bool is345Seed     () const  { return   ((type_  >> 1) & 0x1);}

        bool is456Seed     () const  { return   ((type_  >> 2) & 0x1);}

        bool is123SeedC4   () const  { return   ((type_  >> 3) & 0x1);}

        bool is123SeedC5   () const  { return   ((type_  >> 4) & 0x1);}

        bool isMatchedTrack() const  { return    (type_ & 0x1);}

        bool isGBLTrack    () const  { return   ((type_ >> 5)  & 0x1);}
        
        bool isKalmanTrack () const  { return   type_ == 1 ; }

        bool isStrategy(TRACKINFO::STRATEGY strategy) {return (type_ >> strategy) & 0x1;};

        /** 
         * Set the track charge. 
         *
         * @param charge Track charge.
         */
        void setCharge(const int charge) { charge_ = charge; };

        /**
         * Get the charge of a the track.
         *
         * @return The charge associated of the track.
         */
        int getCharge() const { return charge_; };  


        /** 
         * Set the track id.
         *
         */
        
        void setID(const int id){id_ = id;};
        
        /** 
         * Get the track id.
         *
         */
        
        int getID() const {return id_;};


        /**
         * Set the momentum of the track from track parameters and b-field
         *
         * @param bfield
         */
        
        void setMomentum(double bfield = 0.52);
        

        /** 
         * Set the momentum of the track.  The momentum is extracted from
         * the corresponding ReconstructedParticle.
         *
         * @param momentum The momentum of the track.
         */
        void setMomentum(std::vector<double> momentum); 

        void setMomentum(double px, double py, double pz);

        /** @return The track momentum. */
        std::vector<double> getMomentum() { return {px_, py_, pz_}; }; 
        
        /**
         * @return momentum magnitude
         */
        
        double getP() const {return sqrt(px_*px_ + py_*py_ + pz_*pz_);};
        
        double getPt() const {return sqrt(px_*px_ + py_*py_);}
        
        /**
         * Set the lambda kink of the given layer.
         *
         * @param layer Layer number associated with the given lambda kink.
         * @param lambda_kink The lambda kink value.
         */
        void setLambdaKink(const int layer, const double lambda_kink) { lambda_kinks_[layer] = lambda_kink; }
        
        /**
         * Get the lambda kink value of the given layer.
         *
         * @param layer The SVT layer of interest.
         * @return The lambda kink value of the given layer.
         */
        double getLambdaKink(const int layer) const { return lambda_kinks_[layer]; }
        
        /**
         * Set the phi kink of the given layer.
         *
         * @param layer Layer number associated with the given phi kink.
         * @param phi_kink The phi kink value.
         */
        void setPhiKink(const int layer, const double phi_kink) { phi_kinks_[layer] = phi_kink; }

        /**
         * Get the phi kink value of the given layer.
         *
         * @param layer The SVT layer of interest.
         * @return The phi kink value of the given layer.
         */
        double getPhiKink(const int layer) const { return phi_kinks_[layer]; }

        /*
         * Per-sensor hit-level quantities, indexed like hit_layers_ (sensor 0-13); -999 where the
         * track has no hit on that sensor.
         */

        /** Kalman unbiased residual of the hit on this sensor and its variance (sigma_hit^2 + sigma_pred^2) */
        void setUnbiasedResidual(const int layer, const float res, const float var) {
            ub_res_[layer] = res;
            ub_res_var_[layer] = var;
        }
        float getUnbiasedResidual(const int layer) const { return ub_res_[layer]; }
        float getUnbiasedResidualVar(const int layer) const { return ub_res_var_[layer]; }

        /** Variance of the unbiased prediction on this sensor, sigma_pred^2 ;
         *  sigma_hit^2 = getUnbiasedResidualVar - getUnbiasedPredVar. */
        void setUnbiasedPredVar(const int layer, const float var) { ub_pred_var_[layer] = var; }
        float getUnbiasedPredVar(const int layer) const { return ub_pred_var_[layer]; }

        /** GBL (with the Kalman kinks) unbiased residual of the hit on this sensor and its variance;
         *  var -1 = GBL fit failed or degenerate hit. */
        void setGblResidual(const int layer, const float res, const float var) {
            gbl_res_[layer] = res;
            gbl_res_var_[layer] = var;
        }
        float getGblResidual(const int layer) const { return gbl_res_[layer]; }
        float getGblResidualVar(const int layer) const { return gbl_res_var_[layer]; }

        /** Time, raw charge and strip multiplicity of the hit on this sensor. */
        void setHitInfo(const int layer, const float time, const float rawcharge, const int nstrips) {
            hit_time_[layer] = time;
            hit_rawcharge_[layer] = rawcharge;
            hit_nstrips_[layer] = nstrips;
        }
        float getHitTime(const int layer) const { return hit_time_[layer]; }
        float getHitRawCharge(const int layer) const { return hit_rawcharge_[layer]; }
        int getHitNStrips(const int layer) const { return hit_nstrips_[layer]; }

        /** Bit s set: the hit on sensor s is also used by another track in the collection. */
        void setSharedHitMask(const int mask) { shared_hit_mask_ = mask; }
        int getSharedHitMask() const { return shared_hit_mask_; }

        /** GBL fit chi2 and ndf (KFHitInfo); -1 = GBL fit failed. */
        void setGblChi2Ndf(const float chi2, const int ndf) {
            gbl_chi2_ = chi2;
            gbl_ndf_ = ndf;
        }
        float getGblChi2() const { return gbl_chi2_; }
        int getGblNdf() const { return gbl_ndf_; }

        /** Hit swap on this sensor (KFSwapRobust, V0 legs): chi2 gain of the best other hit, and its chi2. */
        void setSwap(const int layer, const float gain, const float altChi2) {
            swap_gain_[layer] = gain;
            swap_alt_chi2_[layer] = altChi2;
        }
        float getSwapGain(const int layer) const { return swap_gain_[layer]; }
        float getSwapAltChi2(const int layer) const { return swap_alt_chi2_[layer]; }

        /**
         * Leave-one-out of the hit on this sensor (KFSwapRobust, V0 legs): status (GblHitVariables: 0 ok, 1 no strip
         * data, 2 fit failed, 3 degenerate, 4 straight, 5 perigee failed), K = d(perigee)/d(meas) and da = perigee
         * change when the hit is removed (k = 0..4: d0, phi0, omega, z0, tanl), the measurement and kink parts of the
         * removal dchi2, and the number of other hits on the sensor.
         */
        void setLoo(const int layer, const int status, const float* K, const float* da, const float dchi2Hit,
                    const float dchi2Kink, const int nOther) {
            loo_status_[layer] = status;
            for (int k = 0; k < 5; ++k) {
                loo_K_[layer][k] = K[k];
                loo_da_[layer][k] = da[k];
            }
            loo_dchi2_hit_[layer] = dchi2Hit;
            loo_dchi2_kink_[layer] = dchi2Kink;
            n_other_[layer] = nOther;
        }
        int getLooStatus(const int layer) const { return loo_status_[layer]; }
        float getLooK(const int layer, const int k) const { return loo_K_[layer][k]; }
        float getLooDa(const int layer, const int k) const { return loo_da_[layer][k]; }
        float getLooDz0(const int layer) const { return loo_da_[layer][3]; }
        float getLooDtanl(const int layer) const { return loo_da_[layer][4]; }
        float getLooDchi2Hit(const int layer) const { return loo_dchi2_hit_[layer]; }
        float getLooDchi2Kink(const int layer) const { return loo_dchi2_kink_[layer]; }
        int getNOther(const int layer) const { return n_other_[layer]; }

        /** GBL fitted kinks and scattering prior width at this sensor's site, holes too (V0 legs; last site: no kink). */
        void setSite(const int layer, const float kinkLambda, const float kinkPhi, const float theta0) {
            gbl_kink_lambda_[layer] = kinkLambda;
            gbl_kink_phi_[layer] = kinkPhi;
            ms_theta0_[layer] = theta0;
        }
        float getGblKinkLambda(const int layer) const { return gbl_kink_lambda_[layer]; }
        float getGblKinkPhi(const int layer) const { return gbl_kink_phi_[layer]; }
        float getMsTheta0(const int layer) const { return ms_theta0_[layer]; }

        /**
         * Best hit swap of the track: its sensor (-1 = none), the perigee change da (k = 0..4: d0, phi0, omega, z0,
         * tanl), the chi2 change, and the swapped-in hit's sigma.
         */
        void setBestSwap(const int sensor, const float* da, const float dchi2, const float sigma) {
            swap_sensor_ = sensor;
            for (int k = 0; k < 5; ++k) swap_da_[k] = da[k];
            swap_dchi2_ = dchi2;
            swap_sigma_ = sigma;
        }
        int getBestSwapSensor() const { return swap_sensor_; }
        float getBestSwapDa(const int k) const { return swap_da_[k]; }
        float getBestSwapDz0() const { return swap_da_[3]; }
        float getBestSwapDtanl() const { return swap_da_[4]; }
        float getBestSwapDchi2() const { return swap_dchi2_; }
        float getBestSwapSigma() const { return swap_sigma_; }

        /**
         * GBL fit state (KFHitInfo, all tracks): perigee a (d0, phi0, omega, z0, tanl) relative to the reference point ref
         * (the Kalman AtTarget state's point on the target plane), its covariance (15, lower triangle), and the
         * measurement and kink parts of the chi2.
         */
        void setGblNominal(const float* a, const float* cov, const float* ref, const float chi2Hit, const float chi2Kink) {
            for (int k = 0; k < 5; ++k) gbl_perigee_[k] = a[k];
            for (int k = 0; k < 15; ++k) gbl_cov_[k] = cov[k];
            for (int k = 0; k < 3; ++k) gbl_ref_[k] = ref[k];
            gbl_chi2_hit_ = chi2Hit;
            gbl_chi2_kink_ = chi2Kink;
        }
        float getGblPerigee(const int k) const { return gbl_perigee_[k]; }
        float getGblCov(const int k) const { return gbl_cov_[k]; }
        float getGblRef(const int k) const { return gbl_ref_[k]; }
        float getGblChi2Hit() const { return gbl_chi2_hit_; }
        float getGblChi2Kink() const { return gbl_chi2_kink_; }

        /** Measurement error of the hit on this sensor as used in the fit (KFHitInfo). */
        void setMeasErr(const int layer, const float sigma) { meas_err_[layer] = sigma; }
        float getMeasErr(const int layer) const { return meas_err_[layer]; }

        /** Swap candidate (KFSwapRobust, V0 legs, optional): another hit within the road on a hit sensor. */
        void addSwapCandidate(const int sensor, const int nStrips, const int shared, const float dv, const float sigma,
                              const float time, const float rawCharge) {
            cand_sensor_.push_back(sensor);
            cand_nstrips_.push_back(nStrips);
            cand_shared_.push_back(shared);
            cand_dv_.push_back(dv);
            cand_sigma_.push_back(sigma);
            cand_time_.push_back(time);
            cand_rawcharge_.push_back(rawCharge);
        }
        int getNSwapCandidates() const { return cand_sensor_.size(); }
        int getCandSensor(const int i) const { return cand_sensor_[i]; }
        int getCandNStrips(const int i) const { return cand_nstrips_[i]; }
        int getCandShared(const int i) const { return cand_shared_[i]; }
        float getCandDv(const int i) const { return cand_dv_[i]; }
        float getCandSigma(const int i) const { return cand_sigma_[i]; }
        float getCandTime(const int i) const { return cand_time_[i]; }
        float getCandRawCharge(const int i) const { return cand_rawcharge_[i]; }

        /** Set every per-sensor hit-level quantity back to its default (-999, mask 0). */
        void resetHitLevel();

        /** Copy the per-sensor hit-level quantities and the kinks from another track. */
        void copyHitLevel(const Track& other);

        /**
         * @returns True if the track is in the top SVT volume, false otherwise.
         */
        bool isTopTrack() const { return track_volume_ ? false : true; };

        /**
         * @return True if the track is in the bottom SVT volume, false otherwise.
         */
        bool isBottomTrack() const { return track_volume_ ? true : false; };

        /**
         * Set the number of tracker hits associated with this track.
         */
        void setTrackerHitCount(int nHits) { n_hits_ = nHits; };

        /**
         * @return Number of tracker hits associated with this track.
         */
        int getTrackerHitCount() const { return n_hits_; };

        /** Set number of shared 3D hits */
        void setNShared(const int nShared) { nShared_ = nShared;};

        int getNShared() const {return nShared_;};

        void setSharedLy0(const bool isShared) {SharedLy0_ = isShared;};
        void setSharedLy1(const bool isShared) {SharedLy1_ = isShared;};

        bool getSharedLy0() const {return SharedLy0_;};
        bool getSharedLy1() const {return SharedLy1_;};


        //TODO doc

        void Print (Option_t *option="") const;

    private:

        /** Reference to the 3D hits associated with this track. */
        TRefArray tracker_hits_{TRefArray{}};

        /** Reference to the reconstructed particle associated with this track. */
        TRef particle_;

        /** Array used to store the isolation variables for each of the sensor layers. Updated to 2019 geometry. */
        double isolation_[14];

        /** The number of 3D hits associated with this track. */
        int n_hits_{0}; 

        /** The volume to which this track belongs to. */
        int track_volume_{-999}; 

        /** The track type. */
        int type_{-999}; 

        /** Cov matrix */
        std::vector<float> cov_;

        /** hit layers */
        std::vector<int> hit_layers_;

        /** truth mcp hits */
        std::vector<std::pair<int,int>> mcp_hits_;

        /** The distance of closest approach to the reference point. */
        double d0_{-999.}; 

        /**
         * The azimuthal angle of the momentum at the position of closest
         * approach to the reference point. 
         */
        double phi0_{-999.};

        /**
         * The track curvature. The curvature is positive (negative) if the particle has a
         * positive (negative) charge.
         */
        double omega_{-999.}; 

        /**
         * The slope of the track in the SY plane where S is the arc length of 
         * the helix in the xz plane.
         */ 
        double tan_lambda_{-999.};

        /** 
         * The y position of the track at the distance of closest approach 
         * in the xz plane.
         */
        double z0_{-999.}; 

        /** The chi^2 of the track fit. */ 
        double chi2_{-999.};

        /** The ndfs of the track fit. */
        double ndf_{0.};

        /** 
         * The time of the track.  This is currently the average time of all
         * hits composing the track.
         */
        double track_time_{-999.};

        /** The x position of the extrapolated track at the Ecal face. */ 
        double x_at_ecal_{-999.};

        /** The y position of the extrapolated track at the Ecal face. */ 
        double y_at_ecal_{-999.};

        /** The z position of the extrapolated track at the Ecal face. */ 
        double z_at_ecal_{-999.};

        /** The x position track. */ 
        double x_{-999.};

        /** The y position track. */ 
        double y_{-999.};

        /** The z position track. */ 
        double z_{-999.};

        /** Array used to store the lambda kinks for each of the sensor layers. */
        double lambda_kinks_[14];  

        /** Array used to store the phi kinks for each of the sensor layers. */
        double phi_kinks_[14];

        /** Per-sensor hit-level quantities.
         *  -999 = not set. */
        float ub_res_[14];
        float ub_res_var_[14];
        float ub_pred_var_[14];
        float gbl_res_[14];
        float gbl_res_var_[14];
        float hit_time_[14];
        float hit_rawcharge_[14];
        int hit_nstrips_[14];
        int shared_hit_mask_{0};
        float gbl_chi2_{-999};
        int gbl_ndf_{-999};
        float swap_gain_[14];
        float swap_alt_chi2_[14];
        int swap_sensor_{-1};
        float swap_da_[5];
        float swap_dchi2_{-999};
        float swap_sigma_{-999};
        float meas_err_[14];
        int loo_status_[14];
        float loo_K_[14][5];
        float loo_da_[14][5];
        float loo_dchi2_hit_[14];
        float loo_dchi2_kink_[14];
        int n_other_[14];
        float gbl_kink_lambda_[14];
        float gbl_kink_phi_[14];
        float ms_theta0_[14];
        float gbl_perigee_[5];
        float gbl_cov_[15];
        float gbl_ref_[3];
        float gbl_chi2_hit_{-999};
        float gbl_chi2_kink_{-999};
        std::vector<int> cand_sensor_;
        std::vector<int> cand_nstrips_;
        std::vector<int> cand_shared_;
        std::vector<float> cand_dv_;
        std::vector<float> cand_sigma_;
        std::vector<float> cand_time_;
        std::vector<float> cand_rawcharge_;

        /** Track momentum. */
        double px_{-9999.}; 
        double py_{-9999.}; 
        double pz_{-9999.};
                
        /** Track id. */
        int id_{0};

        /** Track charge. */
        int charge_{0};

        /** N Shared hits. */
        int nShared_{0};

        /** Has Ly0 Shared hits. */
        bool SharedLy0_{false};
        
        /** Has Ly1 Shared hits. */
        bool SharedLy1_{false};
        
        /** Reference to a truth track */
        TRef truth_link_;
        
        /** Reference to MC Particle. */
        TRef mcp_link_;
        
        ClassDef(Track, 2);
}; // Track

#endif // __TRACK_H__
