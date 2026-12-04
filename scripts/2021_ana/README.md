# 2021 Analysis Batch Processing

Scripts for running hpstr preselection on 2021 HPS data using SLURM batch jobs.

## 2021 SVT position timing veto

The `PreselectAndCategorize2021` steering files `config_prompt_2021_pass5.py`,
`config_displaced_2021_pass5.py` and `config_displaced_2021_pass6.py` accept
a data-only mask. Run this command from the hpstr source directory for displaced
pass5 data.

```bash
hpstr scripts/2021_ana/config_displaced_2021_pass5.py -t 1 -i input.root -o selected.root \
    --svt-timing-veto-file processors/dat/svt_position_2021_pass5_v1.csv
```

The supplied pass5 mask has calibrated timing coverage for 26 runs. Choose a
mask validated for the input's DAQ run and TI clock. Leaving the option empty
disables the veto. MC always uses the ordinary preselection.

The processor compares `EventHeader::getRunNumber()` and integer DAQ TI time
in nanoseconds from `EventHeader::getEventTime()` before trigger or candidate
selection. It vetoes only the `off` state. Calibrated `nominal` intervals,
uncertainty intervals (`guard`) and events outside the mask (`uncovered`)
continue through selection. The enabled processor writes all four input counts
to `svt_position_timing_h` and adds an event-cutflow bin after readout.
In ROOT mode the framework reads each event and runs every processor in the
configured sequence. This veto affects the preselection processor's output.
Blinded analyses must still restrict input access independently.

Other processors can construct `SvtPositionTimingMask(path)` from the utils
module and call `classify(run, ti_ns)`. Custom steering sets the string
parameter `svtTimingVetoFile`. The CSV starts with `# hpstr-svt-timing-v1`
followed by `run,begin_ti_ns,end_ti_ns_exclusive,state`. Each interval includes
its start and excludes its end. Rows use positive run numbers, nonnegative
signed-64-bit decimal TI bounds and one of `nominal`, `off` or `guard`.
Rows must be sorted by run and start time, with disjoint positive-length
intervals. A missing or invalid mask stops data-job configuration.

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
