# 3.74 GeV mass-sliced v2rad background MC, merged (pass5 configuration)

Merged hpstr ntuples of the v2rad production (`/sdf/data/hps/users/mgignac/run/lhe_slices_3pt74_v2`): the 4,718
per-job files listed in `downstream/hpstr_files_v2rad_final_20261208.csv` merged into 134 chunks in
`/sdf/data/hps/users/mgignac/run/lhe_slices_3pt74_v2/merged/{tritrig,wab}/`. Each chunk's event count matches the
manifest's `hpstr_events`. `chunks.csv` lists every chunk with its slice, lower edge, number of input files, generated
events (`n_gen`), expected events and the slice luminosity. This is the MC used for the FitV12 momentum-scale fit.

RAD is not included: it is a subset of tritrig. MC background = tritrig + WAB (each stitched separately, then summed).

## Stitching

Piece k covers s >= lo_k, so pieces overlap. Per-event weight, from the generator-level s of the event:

    w(s) = 1 / sum_{k: lo_k <= s} L_k      [pb per event],   L_k = N_gen,k / sigma_k

summed over the pieces of the same process only. Expected data yield = sum w x L_data. s: tritrig = max m(e+e-) over
the two pairings (`gen_s_ee`); WAB = m(e-, gamma) of the generated photon (`gen_s_egamma`).

| Process | List | Chunks | lo (MeV) | L_k (pb^-1) | w for lo <= s < next lo (pb) |
|---|---|---|---|---|---|
| tritrig | `tritrig_incl.list` | 12 | 0 | 0.0180853 | 55.2936 |
| tritrig | `tritrig_m50.list` | 56 | 50 | 0.156144 | 5.73955 |
| tritrig | `tritrig_m100.list` | 10 | 100 | 0.103903 | 3.59541 |
| tritrig | `tritrig_m200.list` | 9 | 200 | 0.995241 | 0.785316 |
| tritrig | `tritrig_m300.list` | 2 | 300 | 1.49597 | 0.361096 |
| wab | `wab_central.list` | 1 | 0 | 0.00023573 | 4242.15 |
| wab | `wab_m50.list` | 1 | 50 | 0.00278277 | 331.29 |
| wab | `wab_m100.list` | 7 | 100 | 0.0666805 | 14.3474 |
| wab | `wab_m200.list` | 28 | 200 | 0.967168 | 0.964444 |
| wab | `wab_m300.list` | 8 | 300 | 0.756477 | 0.557617 |

Same numbers as `downstream/slice_weights_final_20261208.json`.
