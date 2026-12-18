# 1.92 GeV v2rad background MC, merged (pass5 configuration)

Merged hpstr ntuples of the 1.92 GeV v2rad production (`/sdf/data/hps/users/mgignac/run/lhe_1pt92/merged/`), the
same generator and simulation setup as the 3.74 GeV v2rad slices: detector HPS_Run2021Pass1_v9_1pt92GeV_14629,
run 14629, TrigSingles readout, x0.75 hit smearing with the 14600 hit-kill map
(PhysicsRun2021MCRecon_KF_WithSpacing_pass5_physics_HitSmear075_HitKill_14600_fixedBeamPos). Unsliced.

| Process | List | Files | L (pb^-1) | w (pb per event) |
|---|---|---|---|---|
| tritrig | `tritrig.list` | 30 | 0.00626345 | 159.66 |
| WAB | `wab.list` | 20 | 0.000684903 | 1460.07 |

Weight every event of a process by 1 / its total luminosity, then sum tritrig and WAB.
`wab_1pt92_incl_lowxsec.root` is left out on purpose: it is not counted in the WAB luminosity.
Run with `--beam-energy 1.92`.
