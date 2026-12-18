import argparse
import os

parser = argparse.ArgumentParser(description="The baseConfig options for hpstr. ")

parser.add_argument('--debug', '-D', action="count", dest="debug", help="Increase debug level.", default=0)

#parser.add_option("-i", "--inFile", type="string", dest="inFilename",
#                  help="Input filename.", metavar="inFilename", default="")
parser.add_argument('--outDir', '-d', type=str, dest="outDir", action='store',
                    help="Specify the output directory.", metavar="outDir", default=".")
parser.add_argument("-o", "--outFile", type=str, dest="outFilename", action='store',
                    help="Output filename.", metavar="outFilename", default="out.root")
parser.add_argument("-t", "--isData", type=int, dest="isData",
                    help="Type of lcio ntuple: 1=data, 0=MC", metavar="isData", default=-1)
parser.add_argument("-y", "--year", type=int, dest="year",
                    help="Select year of the data", metavar="year", default=2019)
parser.add_argument("-n", "--nevents", type=int, dest="nevents",
                    help="Number of events to process", metavar="nevents", default=-1)
parser.add_argument("-sk", "--skip", type=int, dest="skip_events",
                    help="What event would you like to run on first", metavar="skip_events", default=0)
parser.add_argument("-a", "--analysis", type=str, dest="analysis",
                    help="Which analysis is being run ", metavar="analysis", default="vertex")
parser.add_argument('--infile', '-i', type=str, dest="inFilename", metavar='infiles', nargs="+",
                    help="Input files, specify on or more.")
parser.add_argument('--seed', '-s', type=int, dest='seed',metavar='seed',default=42)


def parse_2021_preselection_args():
    """Configure the 2021 real-data SVT position annotation and optional filter."""
    parser.add_argument('--svt-position-mask', metavar='CSV',
                        help='Override the installed 2021 data SVT position mask')
    parser.add_argument('--apply-svt-position-veto', action='store_true',
                        help='Drop events flagged by the padded SVT position veto')
    options = parser.parse_args()
    if (options.svt_position_mask or options.apply_svt_position_veto) and options.isData != 1:
        parser.error('SVT position options require real data (-t 1)')
    return options


def configure_2021_svt_position(processor, options):
    if processor.parameters["isData"]:
        data_dir = os.environ.get("HPSTR_DATA") or os.path.join(os.environ["HPSTR_BASE"], "processors", "dat")
        processor.parameters["svtPositionMaskFile"] = options.svt_position_mask or os.path.join(
            data_dir, "svt_position_2021_v2.csv")
        processor.parameters["applySvtPositionVeto"] = int(options.apply_svt_position_veto)


#options = parser.parse_args()
#if options.analysis != "simps" and options.analysis != "vertex":
#    print("WARNING analysis not set to simps or vertex -- truth info will be weird")

beamE = {}
beamE["2016"] = 2.3
beamE["2019"] = 4.55
beamE["2021"] = 3.74
beamE["2022"] = 1.92

bfield = {}
bfield["2016"] = 0.52
bfield["2019"] = 1.034
bfield["2021"] = 0.85
bfield["2022"] = 0.437
