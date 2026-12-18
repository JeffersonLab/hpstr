#!/bin/bash
# Job parameter definitions for 2021 analysis workflow
# Each job type defines: file lists, sample type, output dir, and extra args
#
# Usage: source job_params.sh; load_job_params <job_name>
#
# To add a new job type, add entries to each associative array below.

# Declare associative arrays for job parameters
declare -A JOB_FILE_LISTS      # Space-separated list of input file lists
declare -A JOB_SAMPLE          # Sample type: data, sim_bkgd, ap_signal, simp_signal
declare -A JOB_OUTPUT_DIR      # Output directory
declare -A JOB_HPSTR_CONFIG    # hpstr configuration file
declare -A JOB_EXTRA_ARGS      # Extra arguments to pass to hpstr

# Base paths (can be overridden before sourcing)
: "${BASE_OUTPUT_DIR:=/sdf/data/hps/physics2021/preselection}"
: "${MC_LISTS_DIR:=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/mc_lists/pass5}"
: "${DATA_LISTS_DIR:=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/data_lists/pass5}"
: "${PASS6_LISTS_DIR:=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/mc_lists/pass6}"

# ============================================================================
# DATA JOBS
# ============================================================================

JOB_FILE_LISTS["data_small"]="${DATA_LISTS_DIR}/small.txt"
JOB_SAMPLE["data_small"]="data"
JOB_OUTPUT_DIR["data_small"]="${BASE_OUTPUT_DIR}//data_1pc_pScaleCorr/"
JOB_HPSTR_CONFIG["data_small"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["data_small"]=""

JOB_FILE_LISTS["data"]="${DATA_LISTS_DIR}/data_1pc.txt"
JOB_SAMPLE["data"]="data"
JOB_OUTPUT_DIR["data"]="${BASE_OUTPUT_DIR}/data_1pc/"
JOB_HPSTR_CONFIG["data"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["data"]=""

JOB_FILE_LISTS["data_5pc"]="${DATA_LISTS_DIR}/data_5pc.txt"
JOB_SAMPLE["data_5pc"]="data"
JOB_OUTPUT_DIR["data_5pc"]="${BASE_OUTPUT_DIR}/data_5pc"
JOB_HPSTR_CONFIG["data_5pc"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["data_5pc"]=""

JOB_FILE_LISTS["data_10pc"]="${DATA_LISTS_DIR}/single.txt"
JOB_SAMPLE["data_10pc"]="data"
JOB_OUTPUT_DIR["data_10pc"]="${BASE_OUTPUT_DIR}/data_10pc_psum2p8"
JOB_HPSTR_CONFIG["data_10pc"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["data_10pc"]=""

JOB_FILE_LISTS["data_prompt"]="${DATA_LISTS_DIR}/data_1pc.txt"
JOB_SAMPLE["data_prompt"]="data"
JOB_OUTPUT_DIR["data_prompt"]="${BASE_OUTPUT_DIR}/data_1pc_tc"
JOB_HPSTR_CONFIG["data_prompt"]="config_prompt_2021_pass5.py"
JOB_EXTRA_ARGS["data_prompt"]=""

JOB_FILE_LISTS["data_10pc_prompt"]="${DATA_LISTS_DIR}/data_10pc.txt"
JOB_SAMPLE["data_10pc_prompt"]="data"
JOB_OUTPUT_DIR["data_10pc_prompt"]="${BASE_OUTPUT_DIR}/data_10pc_prompt_TC_psum2p8"
JOB_HPSTR_CONFIG["data_10pc_prompt"]="config_prompt_2021_pass5.py"
JOB_EXTRA_ARGS["data_10pc_prompt"]=""

# ============================================================================
# BACKGROUND MC JOBS
# ============================================================================

JOB_FILE_LISTS["wab"]="${MC_LISTS_DIR}/wab.list"
JOB_SAMPLE["wab"]="sim_bkgd"
JOB_OUTPUT_DIR["wab"]="${BASE_OUTPUT_DIR}/wab"
JOB_HPSTR_CONFIG["wab"]="config_displaced_2021_pass5.py" #/sdf/data/hps/users/mgignac/software/2021-ana/hpstr/processors/config/anaTrkEff_2021_cfg.py"
JOB_EXTRA_ARGS["wab"]=""

JOB_FILE_LISTS["wab_14596"]="${MC_LISTS_DIR}/wab_hit_kill.list"
JOB_SAMPLE["wab_14596"]="sim_bkgd"
JOB_OUTPUT_DIR["wab_14596"]="${BASE_OUTPUT_DIR}/wab_smeared_hitkill_14596"
JOB_HPSTR_CONFIG["wab_14596"]="config_displaced_2021_pass5.py" #/sdf/data/hps/users/mgignac/software/2021-ana/hpstr/processors/config/anaTrkEff_2021_cfg.py"
JOB_EXTRA_ARGS["wab_14596"]="--smearing"

JOB_FILE_LISTS["wab_smeared"]="${MC_LISTS_DIR}/wab.list"
JOB_SAMPLE["wab_smeared"]="sim_bkgd"
JOB_OUTPUT_DIR["wab_smeared"]="${BASE_OUTPUT_DIR}/wab_smeared"
JOB_HPSTR_CONFIG["wab_smeared"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["wab_smeared"]="--smearing"

JOB_FILE_LISTS["tritrig"]="${MC_LISTS_DIR}/tritrig.list"
JOB_SAMPLE["tritrig"]="sim_bkgd"
JOB_OUTPUT_DIR["tritrig"]="${BASE_OUTPUT_DIR}/tritrig"
JOB_HPSTR_CONFIG["tritrig"]="config_displaced_2021_pass5.py" #/sdf/data/hps/users/mgignac/software/2021-ana/hpstr/processors/config/anaTrkEff_2021_cfg.py" 
JOB_EXTRA_ARGS["tritrig"]=""

JOB_FILE_LISTS["tritrig_smeared"]="${MC_LISTS_DIR}/tritrig.list"
JOB_SAMPLE["tritrig_smeared"]="sim_bkgd"
JOB_OUTPUT_DIR["tritrig_smeared"]="${BASE_OUTPUT_DIR}/tritrig_smeared"
JOB_HPSTR_CONFIG["tritrig_smeared"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["tritrig_smeared"]="--smearing"

JOB_FILE_LISTS["tritrig_14596"]="${MC_LISTS_DIR}/tritrig_hit_kill.list" #tritrig_14596.list"
JOB_SAMPLE["tritrig_14596"]="sim_bkgd"
JOB_OUTPUT_DIR["tritrig_14596"]="${BASE_OUTPUT_DIR}/tritrig_smeared_hitkill_14596"
JOB_HPSTR_CONFIG["tritrig_14596"]="config_displaced_2021_pass5.py" 
JOB_EXTRA_ARGS["tritrig_14596"]="--smearing"

JOB_FILE_LISTS["tritrig_noHit"]="${MC_LISTS_DIR}/tritrig_14272_noHit.list"
JOB_SAMPLE["tritrig_noHit"]="sim_bkgd"
JOB_OUTPUT_DIR["tritrig_noHit"]="${BASE_OUTPUT_DIR}/tritrig_noHitKillingSmearing"
JOB_HPSTR_CONFIG["tritrig_noHit"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["tritrig_noHit"]=""

# Prompt (TargetConstrainedV0Vertices_KF) data/MC comparison; pair with data_prompt.
# These pass5 tuples carry no truth links on TC-vertex tracks (cvtx had no mcPartRelLcio),
# so smearing must not require a truth match or it is silently skipped.
JOB_FILE_LISTS["tritrig_prompt_smeared"]="${MC_LISTS_DIR}/tritrig.list"
JOB_SAMPLE["tritrig_prompt_smeared"]="sim_bkgd"
JOB_OUTPUT_DIR["tritrig_prompt_smeared"]="${BASE_OUTPUT_DIR}/tritrig_tc_smeared"
JOB_HPSTR_CONFIG["tritrig_prompt_smeared"]="config_prompt_2021_pass5.py"
JOB_EXTRA_ARGS["tritrig_prompt_smeared"]="--smearing --smear-without-truth-match"

JOB_FILE_LISTS["wab_prompt_smeared"]="${MC_LISTS_DIR}/wab.list"
JOB_SAMPLE["wab_prompt_smeared"]="sim_bkgd"
JOB_OUTPUT_DIR["wab_prompt_smeared"]="${BASE_OUTPUT_DIR}/wab_tc_smeared"
JOB_HPSTR_CONFIG["wab_prompt_smeared"]="config_prompt_2021_pass5.py"
JOB_EXTRA_ARGS["wab_prompt_smeared"]="--smearing --smear-without-truth-match"

JOB_FILE_LISTS["rad"]="${MC_LISTS_DIR}/rad.list"
JOB_SAMPLE["rad"]="sim_bkgd"
JOB_OUTPUT_DIR["rad"]="${BASE_OUTPUT_DIR}/rad"
JOB_HPSTR_CONFIG["rad"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["rad"]=""

JOB_FILE_LISTS["rad_smeared"]="${MC_LISTS_DIR}/rad.list"
JOB_SAMPLE["rad_smeared"]="sim_bkgd"
JOB_OUTPUT_DIR["rad_smeared"]="${BASE_OUTPUT_DIR}/rad_smeared/"
JOB_HPSTR_CONFIG["rad_smeared"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["rad_smeared"]="--smearing"

JOB_FILE_LISTS["rad_fixed_smeared"]="${MC_LISTS_DIR}/rad_recoil_fix.list"
JOB_SAMPLE["rad_fixed_smeared"]="ap_signal"
JOB_OUTPUT_DIR["rad_fixed_smeared"]="${BASE_OUTPUT_DIR}/rad_fix_smeared/"
JOB_HPSTR_CONFIG["rad_fixed_smeared"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["rad_fixed_smeared"]="--smearing"

# ============================================================================
# PASS6 (v6) JOBS
# ============================================================================

JOB_FILE_LISTS["data_v6"]="${PASS6_LISTS_DIR}/data.txt"
JOB_SAMPLE["data_v6"]="data"
JOB_OUTPUT_DIR["data_v6"]="${BASE_OUTPUT_DIR}/data_v6"
JOB_HPSTR_CONFIG["data_v6"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["data_v6"]=""

JOB_FILE_LISTS["tritrig_v6"]="${PASS6_LISTS_DIR}/tritrig.txt"
JOB_SAMPLE["tritrig_v6"]="sim_bkgd"
JOB_OUTPUT_DIR["tritrig_v6"]="${BASE_OUTPUT_DIR}/tritrig_v6"
JOB_HPSTR_CONFIG["tritrig_v6"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["tritrig_v6"]=""

JOB_FILE_LISTS["tritrig_v6_smeared"]="${PASS6_LISTS_DIR}/tritrig.txt"
JOB_SAMPLE["tritrig_v6_smeared"]="sim_bkgd"
JOB_OUTPUT_DIR["tritrig_v6_smeared"]="${BASE_OUTPUT_DIR}/tritrig_v6_smeared"
JOB_HPSTR_CONFIG["tritrig_v6_smeared"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["tritrig_v6_smeared"]="--smearing"

JOB_FILE_LISTS["tritrig_v6_unsmeared"]="${PASS6_LISTS_DIR}/tritrig.txt"
JOB_SAMPLE["tritrig_v6_unsmeared"]="sim_bkgd"
JOB_OUTPUT_DIR["tritrig_v6_unsmeared"]="${BASE_OUTPUT_DIR}/tritrig_v6_unsmeared"
JOB_HPSTR_CONFIG["tritrig_v6_unsmeared"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["tritrig_v6_unsmeared"]=""

JOB_FILE_LISTS["tritrig_v6_fixbs_unsmeared"]="${PASS6_LISTS_DIR}/tritrig_fixbs.txt"
JOB_SAMPLE["tritrig_v6_fixbs_unsmeared"]="sim_bkgd"
JOB_OUTPUT_DIR["tritrig_v6_fixbs_unsmeared"]="${BASE_OUTPUT_DIR}/tritrig_v6_fixbs_unsmeared"
JOB_HPSTR_CONFIG["tritrig_v6_fixbs_unsmeared"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["tritrig_v6_fixbs_unsmeared"]=""

JOB_FILE_LISTS["wab_v6_fixbs_unsmeared"]="${PASS6_LISTS_DIR}/wab_fixbs.txt"
JOB_SAMPLE["wab_v6_fixbs_unsmeared"]="sim_bkgd"
JOB_OUTPUT_DIR["wab_v6_fixbs_unsmeared"]="${BASE_OUTPUT_DIR}/wab_v6_fixbs_unsmeared"
JOB_HPSTR_CONFIG["wab_v6_fixbs_unsmeared"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["wab_v6_fixbs_unsmeared"]=""

JOB_FILE_LISTS["tritrig_v6_fixbs_smeared"]="${PASS6_LISTS_DIR}/tritrig_fixbs.txt"
JOB_SAMPLE["tritrig_v6_fixbs_smeared"]="sim_bkgd"
JOB_OUTPUT_DIR["tritrig_v6_fixbs_smeared"]="${BASE_OUTPUT_DIR}/tritrig_v6_fixbs_smeared"
JOB_HPSTR_CONFIG["tritrig_v6_fixbs_smeared"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["tritrig_v6_fixbs_smeared"]="--smearing"

JOB_FILE_LISTS["wab_v6_fixbs_smeared"]="${PASS6_LISTS_DIR}/wab_fixbs.txt"
JOB_SAMPLE["wab_v6_fixbs_smeared"]="sim_bkgd"
JOB_OUTPUT_DIR["wab_v6_fixbs_smeared"]="${BASE_OUTPUT_DIR}/wab_v6_fixbs_smeared"
JOB_HPSTR_CONFIG["wab_v6_fixbs_smeared"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["wab_v6_fixbs_smeared"]="--smearing"


JOB_FILE_LISTS["wab_v6_unsmeared"]="${PASS6_LISTS_DIR}/wab.txt"
JOB_SAMPLE["wab_v6_unsmeared"]="sim_bkgd"
JOB_OUTPUT_DIR["wab_v6_unsmeared"]="${BASE_OUTPUT_DIR}/wab_v6_unsmeared"
JOB_HPSTR_CONFIG["wab_v6_unsmeared"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["wab_v6_unsmeared"]=""

JOB_FILE_LISTS["wab_v6_smeared"]="${PASS6_LISTS_DIR}/wab.txt"
JOB_SAMPLE["wab_v6_smeared"]="sim_bkgd"
JOB_OUTPUT_DIR["wab_v6_smeared"]="${BASE_OUTPUT_DIR}/wab_v6_smeared"
JOB_HPSTR_CONFIG["wab_v6_smeared"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["wab_v6_smeared"]="--smearing"

JOB_FILE_LISTS["rad_v6_fixbs_unsmeared"]="${PASS6_LISTS_DIR}/rad_fixbs.txt"
JOB_SAMPLE["rad_v6_fixbs_unsmeared"]="sim_bkgd"
JOB_OUTPUT_DIR["rad_v6_fixbs_unsmeared"]="${BASE_OUTPUT_DIR}/rad_v6_fixbs_unsmeared"
JOB_HPSTR_CONFIG["rad_v6_fixbs_unsmeared"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["rad_v6_fixbs_unsmeared"]=""

JOB_FILE_LISTS["rad_v6_fixbs_smeared"]="${PASS6_LISTS_DIR}/rad_fixbs.txt"
JOB_SAMPLE["rad_v6_fixbs_smeared"]="sim_bkgd"
JOB_OUTPUT_DIR["rad_v6_fixbs_smeared"]="${BASE_OUTPUT_DIR}/rad_v6_fixbs_smeared"
JOB_HPSTR_CONFIG["rad_v6_fixbs_smeared"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["rad_v6_fixbs_smeared"]="--smearing"

JOB_FILE_LISTS["ap_v6_smeared"]="${PASS6_LISTS_DIR}/ap.txt"
JOB_SAMPLE["ap_v6_smeared"]="ap_signal"
JOB_OUTPUT_DIR["ap_v6_smeared"]="${BASE_OUTPUT_DIR}/ap_displaced_v6_smeared"
JOB_HPSTR_CONFIG["ap_v6_smeared"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["ap_v6_smeared"]="--smearing"

JOB_FILE_LISTS["ap_v6_fixbs_smeared"]="${PASS6_LISTS_DIR}/ap_180.txt"
JOB_SAMPLE["ap_v6_fixbs_smeared"]="ap_signal"
JOB_OUTPUT_DIR["ap_v6_fixbs_smeared"]="${BASE_OUTPUT_DIR}/ap_v6_fixbs_smeared"
JOB_HPSTR_CONFIG["ap_v6_fixbs_smeared"]="config_displaced_2021_pass6.py"
JOB_EXTRA_ARGS["ap_v6_fixbs_smeared"]="--smearing"

JOB_FILE_LISTS["ap_v5_old_smeared"]="${MC_LISTS_DIR}/ap180MeV.list"
JOB_SAMPLE["ap_v5_old_smeared"]="ap_signal"
JOB_OUTPUT_DIR["ap_v5_old_smeared"]="${BASE_OUTPUT_DIR}/ap_v5_old_smeared"
JOB_HPSTR_CONFIG["ap_v5_old_smeared"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["ap_v5_old_smeared"]="--smearing"

# ============================================================================
# A' SIGNAL MC JOBS
# ============================================================================

JOB_FILE_LISTS["ap_prompt_old_smeared"]="${MC_LISTS_DIR}/prompt_ap.list" 
JOB_SAMPLE["ap_prompt_old_smeared"]="ap_signal"
JOB_OUTPUT_DIR["ap_prompt_old_smeared"]="${BASE_OUTPUT_DIR}/ap_signal_prompt_old_smeared"
JOB_HPSTR_CONFIG["ap_prompt_old_smeared"]="config_prompt_2021_pass5.py" #config_displaced_2021.py"
JOB_EXTRA_ARGS["ap_prompt_old_smeared"]="--smearing --smear-without-truth-match"

JOB_FILE_LISTS["ap_prompt_new_smeared"]="${MC_LISTS_DIR}/prompt_ap_fix.list" 
JOB_SAMPLE["ap_prompt_new_smeared"]="ap_signal"
JOB_OUTPUT_DIR["ap_prompt_new_smeared"]="${BASE_OUTPUT_DIR}/ap_signal_prompt_truthMatchFix_smeared"
JOB_HPSTR_CONFIG["ap_prompt_new_smeared"]="config_prompt_2021_pass5.py"
JOB_EXTRA_ARGS["ap_prompt_new_smeared"]="--smearing" #--smear-without-truth-match"

# All A' mass points combined
JOB_FILE_LISTS["ap_signal"]="${MC_LISTS_DIR}/ap*.list"
JOB_SAMPLE["ap_signal"]="ap_signal"
JOB_OUTPUT_DIR["ap_signal"]="${BASE_OUTPUT_DIR}/ap_signal"
JOB_HPSTR_CONFIG["ap_signal"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["ap_signal"]=""

JOB_FILE_LISTS["ap_signal_smeared"]="${MC_LISTS_DIR}/ap*.list"
JOB_SAMPLE["ap_signal_smeared"]="ap_signal"
JOB_OUTPUT_DIR["ap_signal_smeared"]="${BASE_OUTPUT_DIR}/ap_signal_displaced_smeared"
JOB_HPSTR_CONFIG["ap_signal_smeared"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["ap_signal_smeared"]="--smearing"


JOB_FILE_LISTS["ap_tgt_sys"]="${MC_LISTS_DIR}/sys_ap80MeV_tgt_m0pt1mm.list"
JOB_SAMPLE["ap_tgt_sys"]="ap_signal"
JOB_OUTPUT_DIR["ap_tgt_sys"]="${BASE_OUTPUT_DIR}/sys/ap_tgt_m0pt1mm/"
JOB_HPSTR_CONFIG["ap_tgt_sys"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["ap_tgt_sys"]="--smearing"

# All A' mass points combined
JOB_FILE_LISTS["ap_signal_tc"]="${MC_LISTS_DIR}/ap*.list"
JOB_SAMPLE["ap_signal_tc"]="ap_signal"
JOB_OUTPUT_DIR["ap_signal_tc"]="${BASE_OUTPUT_DIR}/ap_signal_tc"
JOB_HPSTR_CONFIG["ap_signal_tc"]="config_prompt_2021_pass5.py"
JOB_EXTRA_ARGS["ap_signal_tc"]=""

JOB_FILE_LISTS["ap_signal_tc_smeared"]="${MC_LISTS_DIR}/ap*.list"
JOB_SAMPLE["ap_signal_tc_smeared"]="ap_signal"
JOB_OUTPUT_DIR["ap_signal_tc_smeared"]="${BASE_OUTPUT_DIR}/ap_signal_tc_smeared"
JOB_HPSTR_CONFIG["ap_signal_tc_smeared"]="config_prompt_2021_pass5.py"
JOB_EXTRA_ARGS["ap_signal_tc_smeared"]="--smearing"

# ============================================================================
# MASS-SLICED BACKGROUND MC (3.74 GeV LHE slices, pass5 configuration)
# Lists: mc_lists/pass5/lhe_slices_3pt74_v1/<process>_<piece>.list (rebuild with make_lists.py).
# One job per piece and selection: lhe_<process>_<piece>_{displaced,prompt}.
# Pieces overlap (piece covers s >= lo); combine them with the stitching weights in that
# directory's README, not with summary.json lumi scaling.
# ============================================================================

# Written to a fresh pass5 output area (pass5/v1), together with the nominal tritrig/WAB/RAD the analysis
# used so far, for a like-for-like statistics comparison. Override LHE_OUTPUT_BASE before sourcing.
: "${LHE_OUTPUT_BASE:=/sdf/data/hps/physics2021/preselection/pass5/v1}"
LHE_SLICES_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/mc_lists/pass5/lhe_slices_3pt74_v1"
LHE_SLICE_PIECES=(tritrig_incl tritrig_m50 tritrig_m100 tritrig_m200 tritrig_m300
                  rad_central rad_m100 rad_m200 rad_m300
                  wab_central wab_m100 wab_m200 wab_m300)
for _piece in "${LHE_SLICE_PIECES[@]}"; do
  for _sel in displaced prompt; do
    _job="lhe_${_piece}_${_sel}"
    JOB_FILE_LISTS["${_job}"]="${LHE_SLICES_DIR}/${_piece}.list"
    JOB_SAMPLE["${_job}"]="sim_bkgd"
    JOB_OUTPUT_DIR["${_job}"]="${LHE_OUTPUT_BASE}/lhe_slices_3pt74_v1/${_sel}/${_piece}"
    JOB_HPSTR_CONFIG["${_job}"]="config_${_sel}_2021_pass5.py"
    JOB_EXTRA_ARGS["${_job}"]="--smearing"
  done
done
unset _piece _sel _job

# Momentum-scale study (HPS_momentum_scale_calibration_plan.md): fully resolved tridents. Same prompt
# selection and TrackCorrector JSON as the physics jobs (MC smeared), but no psum cut and recoil-electron
# candidates saved. Data: 1% list, raw momenta: pinned to preselection_2021_pass5_noMscale.json (the default applies the FitV12 scale).
for _piece in tritrig_incl tritrig_m50 tritrig_m100; do
  _job="mscale_trident_${_piece}"
  JOB_FILE_LISTS["${_job}"]="${LHE_SLICES_DIR}/${_piece}.list"
  JOB_SAMPLE["${_job}"]="sim_bkgd"
  JOB_OUTPUT_DIR["${_job}"]="${LHE_OUTPUT_BASE}/mscale_trident/${_piece}"
  JOB_HPSTR_CONFIG["${_job}"]="config_prompt_2021_pass5.py"
  JOB_EXTRA_ARGS["${_job}"]="--smearing --psum-cut -1 --save-recoil --track-corrections analysis/data/corrections/preselection_2021_pass5_noMscale.json"
done
unset _piece _job
JOB_FILE_LISTS["mscale_trident_data_1pc"]="${DATA_LISTS_DIR}/data_1pc.txt"
JOB_SAMPLE["mscale_trident_data_1pc"]="data"
JOB_OUTPUT_DIR["mscale_trident_data_1pc"]="${LHE_OUTPUT_BASE}/mscale_trident/data_1pc"
JOB_HPSTR_CONFIG["mscale_trident_data_1pc"]="config_prompt_2021_pass5.py"
JOB_EXTRA_ARGS["mscale_trident_data_1pc"]="--psum-cut -1 --save-recoil --track-corrections analysis/data/corrections/preselection_2021_pass5_noMscale.json"
# 1.92 GeV (run 14629, field scaled with the beam energy): data = merged moller-run tuples; MC = pass5_v9_1pt92GeV
# trigSingles tritrig, hadd'ed 50 tuples per input (inputs/tritrig_1p92). Same pass5 TrackCorrector JSON, MC smeared.
JOB_FILE_LISTS["mscale_trident_data_1p92"]="${DATA_LISTS_DIR}/data_14629_1p92.txt"
JOB_SAMPLE["mscale_trident_data_1p92"]="data"
JOB_OUTPUT_DIR["mscale_trident_data_1p92"]="${LHE_OUTPUT_BASE}/mscale_trident/data_1p92"
JOB_HPSTR_CONFIG["mscale_trident_data_1p92"]="config_prompt_2021_pass5.py"
JOB_EXTRA_ARGS["mscale_trident_data_1p92"]="--psum-cut -1 --save-recoil --beam-energy 1.92 --track-corrections analysis/data/corrections/preselection_2021_pass5_noMscale.json"
JOB_FILE_LISTS["mscale_trident_tritrig_1p92"]="${MC_LISTS_DIR}/tritrig_1p92_mscale.list"
JOB_SAMPLE["mscale_trident_tritrig_1p92"]="sim_bkgd"
JOB_OUTPUT_DIR["mscale_trident_tritrig_1p92"]="${LHE_OUTPUT_BASE}/mscale_trident/tritrig_1p92"
JOB_HPSTR_CONFIG["mscale_trident_tritrig_1p92"]="config_prompt_2021_pass5.py"
JOB_EXTRA_ARGS["mscale_trident_tritrig_1p92"]="--smearing --psum-cut -1 --save-recoil --beam-energy 1.92 --track-corrections analysis/data/corrections/preselection_2021_pass5_noMscale.json"
# Nominal at 1.92 GeV: x1.0 hit smearing and NO curvature smearing, which matches data and is effectively x0.75 hits plus
# the 3.74 GeV omega smearing (the x0.75 Moller MC gets the 3.74 sigma_omega offline to match).
JOB_FILE_LISTS["mscale_trident_tritrig_1p92_nosmear"]="${MC_LISTS_DIR}/tritrig_1p92_mscale.list"
JOB_SAMPLE["mscale_trident_tritrig_1p92_nosmear"]="sim_bkgd"
JOB_OUTPUT_DIR["mscale_trident_tritrig_1p92_nosmear"]="${LHE_OUTPUT_BASE}/mscale_trident/tritrig_1p92_nosmear"
JOB_HPSTR_CONFIG["mscale_trident_tritrig_1p92_nosmear"]="config_prompt_2021_pass5.py"
JOB_EXTRA_ARGS["mscale_trident_tritrig_1p92_nosmear"]="--psum-cut -1 --save-recoil --beam-energy 1.92 --track-corrections analysis/data/corrections/preselection_2021_pass5_noMscale.json"

# Cross-check: the same trident inputs through the DISPLACED config (UnconstrainedV0Vertices_KF, vertex-fitted momenta,
# displaced selection: >=10 hits on both tracks, vertex chi2 cut on); same lists, smearing and raw-momentum JSON as above.
for _src in tritrig_incl tritrig_m50 tritrig_m100 data_1pc data_1p92 tritrig_1p92_nosmear; do
  _job="mscale_trident_disp_${_src}"
  JOB_FILE_LISTS["${_job}"]="${JOB_FILE_LISTS["mscale_trident_${_src}"]}"
  JOB_SAMPLE["${_job}"]="${JOB_SAMPLE["mscale_trident_${_src}"]}"
  JOB_OUTPUT_DIR["${_job}"]="${LHE_OUTPUT_BASE}/mscale_trident_displaced/${_src}"
  JOB_HPSTR_CONFIG["${_job}"]="config_displaced_2021_pass5.py"
  JOB_EXTRA_ARGS["${_job}"]="${JOB_EXTRA_ARGS["mscale_trident_${_src}"]}"
done
unset _src _job

# Momentum-scale validation with the FitV12 corrections applied in hpstr (fully resolved tridents and V0 psum, data vs
# tritrig + WAB). Prompt selection, no psum cut, recoil-electron candidates saved. Track corrections are the --beam-energy
# defaults (preselection_2021_pass5.json at 3.74 GeV, preselection_2021_pass5_1p92.json at 1.92 GeV; data scale + common
# MC curvature smearing). Data also run uncorrected (_raw, preselection_2021_pass5_noMscale.json) for before/after.
# MC: merged v2rad lists (mc_lists/pass5/lhe_slices_3pt74_v2rad, lhe_1pt92_v2rad; stitching in their READMEs); simulated with
# the correct beamspot, so no z0 smearing (--no-smear-z0).
MSCALE_V12_OUT="${LHE_OUTPUT_BASE}/mscale_v12"
MSCALE_V12_ARGS="--psum-cut -1 --save-recoil"
for _e in 3p74 1p92; do
  if [[ ${_e} == 3p74 ]]; then _list="${DATA_LISTS_DIR}/data_1pc.txt"; _eargs=""
  else _list="${DATA_LISTS_DIR}/data_14629_1p92.txt"; _eargs=" --beam-energy 1.92"; fi
  for _v in "" _raw; do
    _job="mscale_v12_data_${_e}${_v}"
    JOB_FILE_LISTS["${_job}"]="${_list}"
    JOB_SAMPLE["${_job}"]="data"
    JOB_OUTPUT_DIR["${_job}"]="${MSCALE_V12_OUT}/data_${_e}${_v}"
    JOB_HPSTR_CONFIG["${_job}"]="config_prompt_2021_pass5.py"
    JOB_EXTRA_ARGS["${_job}"]="${MSCALE_V12_ARGS}${_eargs}"
    [[ -n ${_v} ]] && JOB_EXTRA_ARGS["${_job}"]+=" --track-corrections analysis/data/corrections/preselection_2021_pass5_noMscale.json"
  done
done
for _piece in tritrig_incl tritrig_m50 tritrig_m100 tritrig_m200 tritrig_m300 wab_central wab_m50 wab_m100 wab_m200 wab_m300; do
  _job="mscale_v12_${_piece}_3p74"
  JOB_FILE_LISTS["${_job}"]="${MC_LISTS_DIR}/lhe_slices_3pt74_v2rad/${_piece}.list"
  JOB_SAMPLE["${_job}"]="sim_bkgd"
  JOB_OUTPUT_DIR["${_job}"]="${MSCALE_V12_OUT}/${_piece}_3p74"
  JOB_HPSTR_CONFIG["${_job}"]="config_prompt_2021_pass5.py"
  JOB_EXTRA_ARGS["${_job}"]="--smearing --no-smear-z0 ${MSCALE_V12_ARGS}"
done
for _proc in tritrig wab; do
  _job="mscale_v12_${_proc}_1p92"
  JOB_FILE_LISTS["${_job}"]="${MC_LISTS_DIR}/lhe_1pt92_v2rad/${_proc}.list"
  JOB_SAMPLE["${_job}"]="sim_bkgd"
  JOB_OUTPUT_DIR["${_job}"]="${MSCALE_V12_OUT}/${_proc}_1p92"
  JOB_HPSTR_CONFIG["${_job}"]="config_prompt_2021_pass5.py"
  JOB_EXTRA_ARGS["${_job}"]="--smearing --no-smear-z0 ${MSCALE_V12_ARGS} --beam-energy 1.92"
done
# Same MC without curvature smearing (_nosmear), to measure the curvature smearing each probe wants offline from the stored omega.
for _job in $(printf '%s\n' "${!JOB_EXTRA_ARGS[@]}" | grep -E '^mscale_v12_(tritrig|wab)_' | grep -v _nosmear); do
  _ns="${_job}_nosmear"
  JOB_FILE_LISTS["${_ns}"]="${JOB_FILE_LISTS["${_job}"]}"
  JOB_SAMPLE["${_ns}"]="sim_bkgd"
  JOB_OUTPUT_DIR["${_ns}"]="${JOB_OUTPUT_DIR["${_job}"]}_nosmear"
  JOB_HPSTR_CONFIG["${_ns}"]="config_prompt_2021_pass5.py"
  JOB_EXTRA_ARGS["${_ns}"]="${JOB_EXTRA_ARGS["${_job}"]/--smearing/--no-smearing}"
done
unset _ns
unset _e _v _list _eargs _piece _proc _job

# 10% pass5_v9 data through the prompt selection with the FitV12 data momentum scale: the --beam-energy 3.74 default
# corrections (analysis/data/corrections/preselection_2021_pass5.json); nominal options otherwise (psum cut 2.8 GeV).
JOB_FILE_LISTS["data_10pc_prompt_v12"]="${DATA_LISTS_DIR}/data_10pc.txt"
JOB_SAMPLE["data_10pc_prompt_v12"]="data"
JOB_OUTPUT_DIR["data_10pc_prompt_v12"]="${LHE_OUTPUT_BASE}/nominal/prompt/data_10pc_v12"
JOB_HPSTR_CONFIG["data_10pc_prompt_v12"]="config_prompt_2021_pass5.py"
JOB_EXTRA_ARGS["data_10pc_prompt_v12"]=""

# 1% pass5_v9 data through the prompt selection with and without the FitV12 data momentum scale, for the mass-shape
# comparison; the noMscale JSON differs from the default only by the momentumScale block.
for _v in v12 noMscale; do
  _job="data_1pc_prompt_${_v}"
  JOB_FILE_LISTS["${_job}"]="${DATA_LISTS_DIR}/data_1pc.txt"
  JOB_SAMPLE["${_job}"]="data"
  JOB_OUTPUT_DIR["${_job}"]="${LHE_OUTPUT_BASE}/nominal/prompt/data_1pc_${_v}"
  JOB_HPSTR_CONFIG["${_job}"]="config_prompt_2021_pass5.py"
done
JOB_EXTRA_ARGS["data_1pc_prompt_v12"]=""
JOB_EXTRA_ARGS["data_1pc_prompt_noMscale"]="--track-corrections analysis/data/corrections/preselection_2021_pass5_noMscale.json"
unset _v _job

# Nominal pass5_v9 14272 hitSmearKill samples, same selections and output version as the slices
for _proc in tritrig wab rad rad_recoil_fix; do
  for _sel in displaced prompt; do
    _job="nominal_${_proc}_${_sel}"
    JOB_FILE_LISTS["${_job}"]="${MC_LISTS_DIR}/${_proc}.list"
    JOB_SAMPLE["${_job}"]="sim_bkgd"
    JOB_OUTPUT_DIR["${_job}"]="${LHE_OUTPUT_BASE}/nominal/${_sel}/${_proc}"
    JOB_HPSTR_CONFIG["${_job}"]="config_${_sel}_2021_pass5.py"
    # the nominal tuples have no truth links on TargetConstrained-vertex tracks
    if [[ "${_sel}" == "prompt" ]]; then
      JOB_EXTRA_ARGS["${_job}"]="--smearing --smear-without-truth-match"
    else
      JOB_EXTRA_ARGS["${_job}"]="--smearing"
    fi
  done
done
unset _proc _sel _job

# ============================================================================
# SIMP SIGNAL MC JOBS
# ============================================================================

JOB_FILE_LISTS["simp_signal"]="${MC_LISTS_DIR}/simp*.list"
JOB_SAMPLE["simp_signal"]="simp_signal"
JOB_OUTPUT_DIR["simp_signal"]="${BASE_OUTPUT_DIR}/simp_signal"
JOB_HPSTR_CONFIG["simp_signal"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["simp_signal"]=""

JOB_FILE_LISTS["simp_signal_smeared"]="${MC_LISTS_DIR}/simp*.list"
JOB_SAMPLE["simp_signal_smeared"]="simp_signal"
JOB_OUTPUT_DIR["simp_signal_smeared"]="${BASE_OUTPUT_DIR}/simp_signal_smeared/"
JOB_HPSTR_CONFIG["simp_signal_smeared"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["simp_signal_smeared"]="--smearing"

JOB_FILE_LISTS["simp90_0p18"]="${MC_LISTS_DIR}/sys_simp90_0p18.txt"
JOB_SAMPLE["simp90_0p18"]="simp_signal"
JOB_OUTPUT_DIR["simp90_0p18"]="${BASE_OUTPUT_DIR}/sys/simp90_n0p18/"
JOB_HPSTR_CONFIG["simp90_0p18"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["simp90_0p18"]="--smearing"

JOB_FILE_LISTS["simp90_1p8"]="${MC_LISTS_DIR}/sys_simp90_n1p8.txt"
JOB_SAMPLE["simp90_1p8"]="simp_signal"
JOB_OUTPUT_DIR["simp90_1p8"]="${BASE_OUTPUT_DIR}/sys/simp90_n1p8/"
JOB_HPSTR_CONFIG["simp90_1p8"]="config_displaced_2021_pass5.py"
JOB_EXTRA_ARGS["simp90_1p8"]="--smearing"

# ============================================================================
# HELPER FUNCTIONS
# ============================================================================

# List all available job names
list_jobs() {
  echo "Available jobs:"
  for job in "${!JOB_SAMPLE[@]}"; do
    printf "  %-20s  sample=%-12s  output=%s\n" \
      "${job}" "${JOB_SAMPLE[$job]}" "${JOB_OUTPUT_DIR[$job]}"
  done | sort
}

# Load job parameters into current shell variables
# Usage: load_job_params <job_name>
# Sets: FILE_LISTS, SAMPLE, OUTPUT_DIR, HPSTR_CONFIG, EXTRA_ARGS
load_job_params() {
  local job_name="${1:-}"

  if [[ -z "${job_name}" ]]; then
    echo "ERROR: Job name required" >&2
    return 1
  fi

  if [[ -z "${JOB_OUTPUT_DIR[$job_name]:-}" ]]; then
    echo "ERROR: Unknown job '${job_name}'" >&2
    echo "Run with --list to see available jobs" >&2
    return 1
  fi

  # Export parameters
  FILE_LISTS="${JOB_FILE_LISTS[$job_name]}"
  SAMPLE="${JOB_SAMPLE[$job_name]}"
  OUTPUT_DIR="${JOB_OUTPUT_DIR[$job_name]}"
  HPSTR_CONFIG="${JOB_HPSTR_CONFIG[$job_name]}"
  EXTRA_ARGS="${JOB_EXTRA_ARGS[$job_name]}"

  return 0
}

# ===========================================================================
# TRACK-EFFICIENCY TAG-AND-PROBE (TrackEfficiencyProcessor, anaTrkEff_2021_cfg.py)
# Cluster pairs from FinalStateParticles_KF; found/missed track per cluster vs cluster E.
# baseConfig takes no --sample and defaults to year 2019, so no JOB_SAMPLE and explicit
# -y 2021 (data: -t 1, which overrides the batch script's default -t 0).
# ===========================================================================
TRKEFF_CFG="${SCRIPT_DIR}/../../processors/config/anaTrkEff_2021_cfg.py"
for _proc in data tritrig wab; do
  _job="trkeff_${_proc}"
  if [[ "${_proc}" == "data" ]]; then
    JOB_FILE_LISTS["${_job}"]="${DATA_LISTS_DIR}/data_1pc.txt"
    JOB_EXTRA_ARGS["${_job}"]="-t 1 -y 2021"
  else
    JOB_FILE_LISTS["${_job}"]="${MC_LISTS_DIR}/${_proc}.list"
    JOB_EXTRA_ARGS["${_job}"]="-y 2021"
  fi
  JOB_OUTPUT_DIR["${_job}"]="${LHE_OUTPUT_BASE}/trkeff/${_proc}"
  JOB_HPSTR_CONFIG["${_job}"]="${TRKEFF_CFG}"
  JOB_SAMPLE["${_job}"]=""
done
unset _proc _job

# Validate that a job exists
job_exists() {
  [[ -n "${JOB_OUTPUT_DIR[${1:-}]:-}" ]]
}
