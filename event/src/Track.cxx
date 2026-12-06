/**
 * @file Track.h
 * @brief Class used to encapsulate track information.
 * @author Omar Moreno, SLAC National Accelerator Laboratory
 */

#include "Track.h"

ClassImp(Track)

Track::Track()
    : TObject() {
    memset(isolation_, 0, sizeof(isolation_));
    for (int i = 0; i < 14; ++i) lambda_kinks_[i] = phi_kinks_[i] = -999.;
    resetHitLevel();
    }

void Track::resetHitLevel() {
    for (int i = 0; i < 14; ++i) {
        ub_res_[i] = ub_res_var_[i] = ub_pred_var_[i] = -999.0;
        gbl_res_[i] = gbl_res_var_[i] = -999.0;
        hit_time_[i] = hit_rawcharge_[i] = -999.0;
        hit_nstrips_[i] = -999;
        swap_gain_[i] = swap_alt_chi2_[i] = -999.0;
        meas_err_[i] = -999.0;
        loo_status_[i] = -999;
        for (int k = 0; k < 5; ++k) loo_K_[i][k] = loo_da_[i][k] = -999.0;
        loo_dchi2_hit_[i] = loo_dchi2_kink_[i] = -999.0;
        n_other_[i] = -999;
        gbl_kink_lambda_[i] = gbl_kink_phi_[i] = ms_theta0_[i] = -999.0;
    }
    shared_hit_mask_ = 0;
    gbl_chi2_ = -999.0;
    gbl_ndf_ = -999;
    swap_sensor_ = -1;
    for (int k = 0; k < 5; ++k) swap_da_[k] = -999.0;
    swap_dchi2_ = swap_sigma_ = -999.0;
    for (int k = 0; k < 5; ++k) gbl_perigee_[k] = -999.0;
    for (int k = 0; k < 15; ++k) gbl_cov_[k] = -999.0;
    for (int k = 0; k < 3; ++k) gbl_ref_[k] = -999.0;
    gbl_chi2_hit_ = gbl_chi2_kink_ = -999.0;
    cand_sensor_.clear();
    cand_nstrips_.clear();
    cand_shared_.clear();
    cand_dv_.clear();
    cand_sigma_.clear();
    cand_time_.clear();
    cand_rawcharge_.clear();
}

void Track::copyHitLevel(const Track& other) {
    for (int i = 0; i < 14; ++i) {
        lambda_kinks_[i] = other.lambda_kinks_[i];
        phi_kinks_[i] = other.phi_kinks_[i];
        ub_res_[i] = other.ub_res_[i];
        ub_res_var_[i] = other.ub_res_var_[i];
        ub_pred_var_[i] = other.ub_pred_var_[i];
        gbl_res_[i] = other.gbl_res_[i];
        gbl_res_var_[i] = other.gbl_res_var_[i];
        hit_time_[i] = other.hit_time_[i];
        hit_rawcharge_[i] = other.hit_rawcharge_[i];
        hit_nstrips_[i] = other.hit_nstrips_[i];
        swap_gain_[i] = other.swap_gain_[i];
        swap_alt_chi2_[i] = other.swap_alt_chi2_[i];
        meas_err_[i] = other.meas_err_[i];
        loo_status_[i] = other.loo_status_[i];
        for (int k = 0; k < 5; ++k) {
            loo_K_[i][k] = other.loo_K_[i][k];
            loo_da_[i][k] = other.loo_da_[i][k];
        }
        loo_dchi2_hit_[i] = other.loo_dchi2_hit_[i];
        loo_dchi2_kink_[i] = other.loo_dchi2_kink_[i];
        n_other_[i] = other.n_other_[i];
        gbl_kink_lambda_[i] = other.gbl_kink_lambda_[i];
        gbl_kink_phi_[i] = other.gbl_kink_phi_[i];
        ms_theta0_[i] = other.ms_theta0_[i];
    }
    shared_hit_mask_ = other.shared_hit_mask_;
    nShared_ = other.nShared_;
    gbl_chi2_ = other.gbl_chi2_;
    gbl_ndf_ = other.gbl_ndf_;
    swap_sensor_ = other.swap_sensor_;
    for (int k = 0; k < 5; ++k) swap_da_[k] = other.swap_da_[k];
    swap_dchi2_ = other.swap_dchi2_;
    swap_sigma_ = other.swap_sigma_;
    for (int k = 0; k < 5; ++k) gbl_perigee_[k] = other.gbl_perigee_[k];
    for (int k = 0; k < 15; ++k) gbl_cov_[k] = other.gbl_cov_[k];
    for (int k = 0; k < 3; ++k) gbl_ref_[k] = other.gbl_ref_[k];
    gbl_chi2_hit_ = other.gbl_chi2_hit_;
    gbl_chi2_kink_ = other.gbl_chi2_kink_;
    cand_sensor_ = other.cand_sensor_;
    cand_nstrips_ = other.cand_nstrips_;
    cand_shared_ = other.cand_shared_;
    cand_dv_ = other.cand_dv_;
    cand_sigma_ = other.cand_sigma_;
    cand_time_ = other.cand_time_;
    cand_rawcharge_ = other.cand_rawcharge_;
}

//TODO Fix particle->track->tracker hits relation. If Track is object of Particle then tracker_hits in on the stack and delete make it crash?
Track::~Track() {
    Clear();
    //delete tracker_hits_;
}


//TODO:: Why is tracker_hist->Delete() crashes.
void Track::Clear(Option_t* /* option */) {
    TObject::Clear();
    //if (tracker_hits_) 
    //   tracker_hits_->Delete();
    memset(isolation_, 0, sizeof(isolation_));
    n_hits_ = 0;
    resetHitLevel();
}

void Track::setTrackParameters(double d0, double phi0, double omega,
        double tan_lambda, double z0) {
    d0_         = d0;
    phi0_       = phi0;
    omega_      = omega;
    tan_lambda_ = tan_lambda;
    z0_         = z0;
    if (omega_ < 0)
        charge_   = 1;
    else
        charge_   =  -1;

}

std::vector<double> Track::getTrackParameters() { return { d0_, phi0_, omega_, tan_lambda_, z0_ }; }

void Track::setPositionAtEcal(const double* position) { 
    x_at_ecal_ = position[0]; 
    y_at_ecal_ = position[1];
    z_at_ecal_ = position[2];
}

std::vector<double> Track::getPositionAtEcal() { return { x_at_ecal_, y_at_ecal_, z_at_ecal_ }; }

void Track::setPosition(const double* position) { 
    x_ = position[0]; 
    y_ = position[1];
    z_ = position[2];
}

std::vector<double> Track::getPosition() { return { x_, y_, z_ }; }

void Track::setMomentum(double bfield) {
    
    double mom_param = 2.99792458e-04;
    double pt = fabs(1. / omega_) * bfield * mom_param;
    py_ = pt*tan_lambda_;
    px_ = pt*sin(phi0_);
    pz_ = pt*cos(phi0_);
    //pterr_ = pow(1./omega,2)*sqrt(cov_[5])*bfield*mom_param;
}


void Track::setMomentum(std::vector<double> momentum) { 
    px_ = momentum[0]; 
    py_ = momentum[1]; 
    pz_ = momentum[2]; 
}

void Track::setMomentum(double px, double py, double pz) {
    px_ = px;
    py_ = py;
    pz_ = pz;
}

void Track::addHit(TObject* hit) {
    ++n_hits_; 
    tracker_hits_.Add(hit); 
}

void Track::applyCorrection(std::string var, double correction){
    if(var == "z0"){
        z0_ = z0_ - correction;
    }
    if(var == "track_time"){
        track_time_ = track_time_ + correction;
    }
}

void Track::Print (Option_t *option) const {
    printf("d0     Phi     Omega     TanLambda     Z0     time     chi2\n");
    printf("% 6.4f  % 6.4f  % 6.4f  % 6.4f  % 6.4f  % 6.4f  % 6.4f\n",d0_,phi0_,omega_,tan_lambda_,z0_,track_time_,chi2_);
    printf("type: %d\n", type_);
}
