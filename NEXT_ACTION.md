# R11 campaign and Replay validation complete

Read [START_HERE.md](START_HERE.md) for the active build and evidence.
The [R11 repository package](dist/USERCAP_R11/README.md) includes the tested
ASI, Headroom320 INI and the 150-capacity starting profile.

## Completed validation

The player reported completing the campaign without issues.
[Run 26716](analysis/USERCAP_R11_RUN26716_CAMPAIGN_2026-11-27.md) logged
68 minutes with the 280-model roster and Headroom320 INI. The UID table passed
85,000 live entries after about 28 minutes and reached 89,090, with zero
guard failures. All 24 traffic requests reached READY for all 280 models.
Keep the tested `UidEntries=340000` configuration.

The player reported smooth playback in
[run 12408](analysis/USERCAP_R11_RUN12408_REPLAY_2026-11-27.md). The 4 MiB
reader completed five constructions and five destructions without faults or
fallbacks. Six 280-model restores matched the imported roster, and Replay
unloaded cleanly. These two runs complete the planned R11 gameplay checks
for the 280-model configuration. A live R11 smoke test with original traffic
data and the 150-capacity profile would add coverage for that starting setup.

## Retained crash evidence

The R10 crash files are config/DSFV29s_usercap_r10_41664.log,
config/Driver_20261120_122512.dmp and config/Driver.log. Read the
[crash analysis](analysis/USERCAP_R10_PLAYTHROUGH41664_CRASH_2026-11-20.md).
All44 traffic phases reach READY; existing widened-system guards remain healthy.
Driver.log identifies Mission35, Deactivating bombs under trucks, using
Chapter7 Tickingclock traffic. User crashed shifting into a car during it.

Confirmed fault: native004943BA reads through an invalid free-list index in
the separate85000-entry ID-registration table at00FEE178. It is not the
configured HashExtraEntries arena. Native insertion has no exhaustion check;
an exhausted head can produce the same corruption path, but this small dump
does not contain the table count/arrays. EBX85000 is the hash divisor, not
measured occupancy. Do not call capacity exhaustion proven yet.

The [R11 audit and build](analysis/USERCAP_R11_UID_AUDIT_AND_TEST_2026-11-20.md)
extend this table and guard its free list. The successful R11 run makes the
exhaustion explanation stronger. The original R10 occupancy remains unknown.

The previously requested Chapter7 distribution in all single-player
chapters. The [prepared and installed AI](analysis/SP280_ALL_CHAPTERS_2026-11-19.md)
now covers 45 named SP settings / 51 active profiles through 125 probability
tables (106 changed, 19 already matching). Native preload lists/routes and
online weights are preserved. The installed maximum effective request is 280,
fitting the unchanged SS Test Headroom320 full INI. Original backup and hash
records are under analysis/sp280_all_chapters_2026-11-19/.

The R10 portion covered 44 native READY phases and 22 traffic setting and
frequency combinations through Chapter 5, including Chapter 4 frequencies 1
and 2. The R11 continuation supplies the later campaign coverage. The asset
edit and full game logs remain local.

The previous workspace cleanup is published in commit
`a57187652a53e6a730bc50f484df2f92755c7185`. Its original-path/hash archive and
publication index distinguish published records from local-only evidence.

The cleanup verifier is pinned to the R10 snapshot. See
[cleanup results](analysis/WORKSPACE_CLEANUP_2026-11-18.md).

## Useful future work, when requested

- Review a newly supplied log or reproducible symptom before proposing a patch.
- For actual 500+ models, install valid matching assets, populate the AI
  setting's weights and select sufficient INI capacities. Follow the
  [worked example](CONFIGURATION.md#setting-up-a-larger-roster-a-worked-500-model-example);
  then test driving/audio, activities and Replay at that actual demand.
- Traffic frequency indices beyond the tested campaign path retain their
  separate coverage scope.
- Investigate the local 16-event audio gate only if a reproducible audible
  symptom or stronger diagnostic evidence warrants it. It is not the model
  registry/global audio-list capacity.
- Prepare a GitHub Release only if requested; repository candidate files are
  already available. No new release tag is implied by the cleanup.

## Working boundaries

Use the existing Release/Win32 project only. Keep exactly one enabled traffic
ASI in the game folder. Preserve ED/EF sidecars and the user's selected
capacities; do not replace their 280-model AI's INI with the 150 baseline.

Do not build, launch the game/debugger, install dependencies, browse, benchmark,
deploy or change capacities without an applicable user request. Historical
verifiers remain pinned to their own revisions. Some need the supported local
Driver.exe and retained logs/fixtures; the archive is not another active checkout.
Use `scripts/workspace_paths.py` for historical path resolution.
