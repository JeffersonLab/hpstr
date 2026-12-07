# 3.74 GeV mass-sliced background MC (pass5 configuration)

Lists per process and piece, built by `make_lists.py` from the production manifest
`/sdf/data/hps/users/mgignac/run/lhe_slices_3pt74_v1/downstream/hpstr_files.csv`
(copied here as `hpstr_files.csv`, existing ntuples only). Rerun `make_lists.py` when more ntuples land.
Production details: `/sdf/data/hps/users/mgignac/run/lhe_slices_3pt74_v1/production_manifest.md`.

| Process | Pieces (slice lower edge) |
|---|---|
| tritrig | `incl` (unsliced, new fixed generator), `m50`, `m100`, `m200`, `m300` |
| RAD | `central` (unsliced, central 2021 pool), `m100`, `m200`, `m300` |
| WAB | `central` (unsliced, central 2021 pool), `m100`, `m200`, `m300` |

The jobs in `job_params.sh` are `lhe_<process>_<piece>_{displaced,prompt}` (pass5 configs, `--smearing`).
These ntuples carry truth links on TargetConstrained-vertex tracks too, so the prompt jobs smear with
the truth match (unlike the older pass5 tritrig/WAB).

## Combining the pieces (stitching)

The pieces overlap (piece k covers s >= lo_k), so they are combined with a per-event weight, not with
`summary.json` lumi scaling:

    w(s) = 1 / sum_{k: lo_k <= s} (N_k / sigma_k)      [pb per event]

with N_k = sum of `N_slic_events` and sigma_k = mean `sigma_pb` over the piece's rows in `hpstr_files.csv`.
Use the CSV's N (events actually simulated), not the requested counts. Expected yield = sum w x L_data.

The slicing variable s is recomputed from the generator-level MCParticles (GenStatus 3):

- tritrig: max m(e+e-) over the two pairings
- RAD: max(m(e+e-), m(e+, recoil e-)); RAD events carry two identical sets of status-3 copies (deduplicate);
  1-7% of events have none (likely pulser-only triggers)
- WAB: m(e-, gamma) of the generated photon (before conversion)

Caveats: tritrig must not be mixed with the central 2021 tritrig (cut-caching bug fixed here). WAB's
hodoscope pre-filter pass rate shows two levels (~17% higher in about 1 in 10 files), cause not yet known.
