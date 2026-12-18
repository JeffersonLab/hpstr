import HpstrConf
import sys
import os
import baseConfig as base

base.parser.add_argument(
        '--sample', choices=['data','sim_bkgd','ap_signal', 'simp_signal'],
        help='Signal which type of sample this is', required=False
)
base.parser.add_argument(
        '--smearing', dest='smearing', action='store_true',
        help='Enable track smearing (disabled by default)'
)
base.parser.add_argument(
        '--no-smearing', dest='noSmearing', action='store_true',
        help='Explicitly disable track smearing'
)
base.parser.add_argument(
        '--trigger', dest='trigger', choices=['singles2', 'pairs'], default='singles2',
        help='Which trigger to require in preselection (default: singles2)'
)
base.parser.add_argument(
        '--smear-without-truth-match', dest='smearNoTruthMatch', action='store_true',
        help='Smear all tracks, not only truth-matched ones (requireTruthMatch = 0); '
             'needed for samples whose tracks carry no truth link, e.g. v16 prompt'
)
base.parser.add_argument(
        '--hitLevel', dest='hitLevel', type=int, default=0,
        help='Copy the per-sensor hit-level arrays and kinks onto the legs from KalmanFullTracks'
)

base.parser.add_argument(
        '--track-corrections', dest='trackCorrections', default=None,
        help='TrackCorrector JSON, relative to HPSTR_BASE. Default by --beam-energy: preselection_2021_pass5.json at 3.74 GeV, '
             'preselection_2021_pass5_1p92.json at 1.92 GeV (FitV12 data momentum scale + common MC curvature smearing), '
             'preselection_2021_pass5_noMscale.json otherwise'
)
base.parser.add_argument(
        '--psum-cut', dest='psumCut', type=float, default=0.0,
        help='Minimum |p(e-) + p(e+)| [GeV] (default 0: no cut; -1 also disables)'
)
base.parser.add_argument(
        '--save-recoil', dest='saveRecoil', action='store_true',
        help='Save recoil-electron candidates (third track) for the momentum-scale trident study'
)
base.parser.add_argument(
        '--recoil-window', dest='recoilWindow', type=float, default=20.0,
        help='Recoil-candidate |t_trk - t_pair| window [ns] (default 20, keeps a sideband)'
)
base.parser.add_argument(
        '--beam-energy', dest='beamE', type=float, default=3.74,
        help='Beam energy [GeV] for the inferred-recoil variables (1.92 for run 14629 / 1.92 GeV MC)'
)
base.parser.add_argument(
        '--track-momentum', dest='trackMomentum', action='store_true',
        help='Keep the standalone track-fit momenta (useVertexMomentum = 0) instead of the vertex-fitted ones'
)

base.parser.add_argument(
        '--no-smear-z0', dest='noSmearZ0', action='store_true',
        help='MC: no z0 smearing (smearZ0 = 0), e.g. for samples simulated with the correct beamspot; default: the JSON smearing.smearZ0'
)

options = base.parse_2021_preselection_args()
if options.trackCorrections is None:
    if abs(options.beamE - 3.74) < 0.05:
        options.trackCorrections = 'analysis/data/corrections/preselection_2021_pass5.json'
    elif abs(options.beamE - 1.92) < 0.05:
        options.trackCorrections = 'analysis/data/corrections/preselection_2021_pass5_1p92.json'
    else:
        options.trackCorrections = 'analysis/data/corrections/preselection_2021_pass5_noMscale.json'
    print(f'[config_displaced_2021_pass5] beam energy {options.beamE} GeV: track corrections {options.trackCorrections}')

infile = options.inFilename
outfile = options.outFilename

print('Input file: %s' % infile)
print('Output file: %s' % outfile)

p = HpstrConf.Process()

p.run_mode = 1
p.skip_events = options.skip_events
p.max_events = options.nevents

p.add_library("libprocessors")

def file_in_hpstr(relpath):
    fullpath = os.environ['HPSTR_BASE']+"/"+relpath
    if not os.path.isfile(fullpath):
        raise ValueError(f'{fullpath} does not exist!')
    return fullpath

if options.isData:
    options.sample = 'data'
if not options.isData and options.sample == 'data':
    raise ValueError('If running on MC, sample cannot be "data", use "sim_bkgd", "ap_signal" or "simp_signal" instead')

preselect = HpstrConf.Processor('preselect', 'PreselectAndCategorize2021')
preselect.parameters["isData"] = 1 if ('data' in options.sample) else 0 
base.configure_2021_svt_position(preselect, options)
preselect.parameters["isSignal"] = 1 if ('signal' in options.sample) else 0
preselect.parameters["isSimpSignal"] = 1 if ('simp' in options.sample) else 0
preselect.parameters["isApSignal"] = 1 if ('ap' in options.sample) else 0
preselect.parameters["beamPosCfg"] = "" # has already been done for these samples
# Track corrections (z0 offsets / calibration, data scale corrections, MC smearing):
# one TrackCorrector JSON. doSmearing, the seed and requireTruthMatch stay per-job parameters.
preselect.parameters["trackCorrectionsCfg"] = file_in_hpstr(options.trackCorrections)
#preselect.parameters["debug"] = 1
#preselect.parameters["apPDG"] = 623
#preselect.parameters["disablePreselection"] = 1
preselect.parameters["disableTimingCuts"] = 0
preselect.parameters["vtxCollection"] = "UnconstrainedV0Vertices_KF"
# V0 projection fits for the vertex-projection significance only; the z0 offset taken from
# them (when wanted) is set in the trackCorrectionsCfg JSON.
preselect.parameters["v0ProjectionFitsCfg"] = file_in_hpstr(
        'analysis/data/v0_projection_2021_v9_config.json'
        if options.isData else
        'analysis/data/v0_projection_2021_v9_mc_14272_config.json'
)

#preselect.parameters["beamPosCfg"] = file_in_hpstr(
#        'analysis/data/beam_pos_2021_config.json'
#        if options.isData else
#        'analysis/data/beam_pos_2021_mc_config.json'
#)

preselect.parameters['calTimeOffset'] = 37.3
#preselect.parameters['calTimeOffset'] = 37.3 if options.isData else 24.

preselect.parameters["doV0ProjZ0"] = 0
preselect.parameters["eleMinHits"] = 10
preselect.parameters["posMinHits"] = 10
preselect.parameters["useVertexMomentum"] = 0 if options.trackMomentum else 1  # 0 = use standalone track momenta; 1 = vertex-fitted
preselect.parameters["requireSingleVertex"] = 1  # 0 = keep events w/ >=2 preselected vertices, select best chi2; 1 = veto them
preselect.parameters["triggerSelection"] = options.trigger
preselect.parameters["psumCut"] = options.psumCut
preselect.parameters["beamE"] = options.beamE
if options.saveRecoil:
    preselect.parameters["saveRecoilCandidates"] = 1
    preselect.parameters["recoilTimeWindow"] = options.recoilWindow
    preselect.parameters["recoilMinHits"] = 8
    preselect.parameters["recoilMaxChi2Ndf"] = 20.0
    preselect.parameters["recoilMinP"] = 0.0
preselect.parameters["doSmearing"] = 1 if (options.smearing and not options.noSmearing and options.sample != 'data') else 0
preselect.parameters["smearingSeed"] = options.seed
preselect.parameters["requireTruthMatch"] = 0 if options.smearNoTruthMatch else 1
preselect.parameters["smearZ0"] = 0 if options.noSmearZ0 else -1
preselect.parameters["copyHitLevel"] = options.hitLevel

p.sequence = [preselect]

p.input_files = infile
p.output_files = [outfile]

p.printProcess()
