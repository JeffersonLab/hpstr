# 2021 Analysis Batch Processing

Scripts for running hpstr preselection on 2021 HPS data using SLURM batch jobs.

## 2021 SVT position in preselection

The prompt and displaced data steering writes three branches on each normally selected
row. The default selection and event cutflow are preserved. The timing table combines
the run number and the EventHeader trigger-interface timestamp with a calibrated
motor-position history and a separate padded veto decision.

| Branch | Type | Meaning |
| --- | --- | --- |
| `event_ti_ns` | signed 64-bit integer | Original EventHeader TI timestamp in nanoseconds |
| `svt_position_state` | integer | 0 nominal, 1 off, 2 transition/endpoint guard, 3 unlisted run, 4 affected run without a usable clock, 5 outside the calibrated interval of a listed run |
| `svt_position_veto` | boolean | True when the candidate lies inside the conservative veto, including padding and any explicit run fallback |

The default preserves rows with a true veto bit for downstream studies. Pass
`--apply-svt-position-veto` to remove those rows in preselection. Both choices fill
`svt_position_timing_h` before trigger and vertex selection, with physical state on x
and the padded veto on y. MC uses its normal steering and has no position branches.
A missing or malformed configured mask aborts the job.

The packaged table is installed as `$HPSTR_DATA/svt_position_2021_v2.csv`. To study a
different calibrated table, pass `--svt-position-mask path.csv` with `-t 1`. Other
processors can use `SvtPositionTimingMask::classify(run, ti_ns)` for both values.
A mask starts with `# hpstr-svt-position-v2` and the CSV header
`run,begin_ti_ns,end_ti_ns_exclusive,state,veto`. Every listed run starts with a
`*,*` default; timed intervals override it using inclusive lower and exclusive upper
integer bounds. Unlisted runs give state 3 with a false veto. An affected run with
no reliable clock can use a state-4, true-veto fallback. A run-wide state 1 requires
independent evidence that the SVT remained off throughout the run. A state-5 fallback
applies to gaps and times outside a calibrated run's support.

All 57 affected runs are represented. For 39 runs a fitted clock covers the motor log
from run start to run end; state 5 outside those bounds passes the veto. For two
partially covered runs (14166 and 14592), state 5 carries a true veto. Run 14166
has a verified nominal interval. Run 14592 has a verified off interval inside the
measured trigger envelope, with a ten-second inward guard at each end. The remaining
16 affected runs have state 4 and a true veto for the whole run.

The inputs to the packaged mask are in `processors/dat/svt_position_2021_calibration.json`.
They include all affected run numbers, per-run defaults, motor-log coverage and the
calibrated TI bounds of each motor transition and run endpoint. Regenerate the CSV
from the repository root with

```sh
python3 scripts/2021_ana/helper_scripts/export_svt_position_mask.py \
  processors/dat/svt_position_2021_calibration.json processors/dat/svt_position_2021_v2.csv
```

Use the physical-state and coverage evidence when interpreting a veto. The additional
ten seconds around off-position transitions, timing guards and conservative run defaults
can veto events whose physical position is nominal or unresolved. Blinding permissions
for full-exposure events must come from the independently verified physical allowlist.

## Directory Structure

```
2021_ana/
├── config.sh          # Central configuration (paths, SLURM settings)
├── config_2021.py     # hpstr processor configuration
├── make_file_list.sh  # Generate input file lists
├── submit-jobs.sh     # Submit SLURM jobs
├── batch-script.sh    # SLURM batch script (runs hpstr)
├── hadd_data_files.sh # Merge output ROOT files
├── data_lists/        # Generated file lists
└── log/               # Job logs
```

## Quick Start

1. **Edit configuration** in `config.sh`:
   - `INPUT_DATA_DIR` - path to input ROOT files
   - `OUTPUT_DIR` - where output files will be written
   - `SLURM_PARTITION` and `SLURM_ACCOUNT` - SLURM settings

2. **Generate file list**:
   ```bash
   ./make_file_list.sh
   ```
   Or limit to N files for testing:
   ```bash
   ./make_file_list.sh 10
   ```

3. **Submit jobs**:
   ```bash
   ./submit-jobs.sh --sample data
   ```

4. **Monitor jobs**:
   ```bash
   squeue -u $USER
   ```
   Check logs in `log/job_<jobid>.log`

## Sample Types

The `--sample` argument is required and must be one of:

| Sample | Description |
|--------|-------------|
| `data` | Real data (requires `-D` flag internally) |
| `sim_bkgd` | Simulated background (tritrig, etc.) |
| `ap_signal` | A' signal MC |
| `simp_signal` | SIMP signal MC |

## Usage Examples

**Process all data files:**
```bash
./submit-jobs.sh --sample data
```

**Process with a custom file list:**
```bash
./submit-jobs.sh --sample data my_files.list
```

**Pass extra arguments to hpstr:**
```bash
./submit-jobs.sh --sample data -- -n 1000
```

**Output to a subdirectory (for systematics):**
```bash
PRESELECT_SUBDIR=systematic_v1 ./submit-jobs.sh --sample data
```

## Merging Output

After jobs complete, use `hadd` to merge output files:
```bash
hadd merged_output.root /path/to/output/*.root
```

## Configuration Details

### config.sh
Central bash configuration sourced by all scripts:
- `INPUT_DATA_DIR` - Input data location
- `OUTPUT_DIR` - Output directory
- `FILE_LIST` - Default file list path
- `HPSTR_CONFIG` - Python config file name

### config_2021.py
hpstr processor configuration that sets up the `PreselectAndCategorize2021` processor with appropriate parameters based on sample type.

## SLURM Resources

Default job resources (in `batch-script.sh`):
- CPUs: 1
- Memory: 4 GB
- Time limit: 4 hours
