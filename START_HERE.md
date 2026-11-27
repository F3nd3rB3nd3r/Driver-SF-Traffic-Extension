# Start here: DriverSF Unlimiter R11

The current repository candidate is **USERCAP_R11**.
Read [NEXT_ACTION.md](NEXT_ACTION.md) for remaining work and task boundaries.

The player reported finishing the campaign with R11 after the Chapter 5
handoff. [Run 26716](analysis/USERCAP_R11_RUN26716_CAMPAIGN_2026-11-27.md)
logged 68 minutes with the [280-model AI](analysis/SP280_ALL_CHAPTERS_2026-11-19.md).
The shared ID table reached 89,090 live entries against the original
85,000-entry limit, with zero UID failures or damaged guards. All 24 traffic
requests reached READY for all 280 models.
See the [R11 audit](analysis/USERCAP_R11_UID_AUDIT_AND_TEST_2026-11-20.md) for
the implementation and offline checks.

[Replay run 12408](analysis/USERCAP_R11_RUN12408_REPLAY_2026-11-27.md) adds
smooth playback, six matching 280-model roster restores and reader cleanup.
R11's planned campaign and Replay checks are complete for this configuration.

## Active files

- Solution: `DriverSF_V29s_NATIVE_TRACE.slnx`.
- Project: `DriverSF_V29s_ARENA_REUSE.vcxproj` (the name is historical).
- Build configuration: Release / Win32 only.
- Build output: `build/v29s_usercap_r11/`.
- Current package: [dist/USERCAP_R11](dist/USERCAP_R11/README.md), ASI and INIs.
- Previous candidate: [dist/USERCAP_R10](dist/USERCAP_R10/README.md).
- Configuration: [CONFIGURATION.md](CONFIGURATION.md) and
  [config/DriverSF_Unlimiter.ini](config/DriverSF_Unlimiter.ini).
- Machine-readable state: [CURRENT_BASELINE.json](CURRENT_BASELINE.json).

The R11 ASI is 340,992 bytes, SHA256
`f57e6641f6acdee097e128dd8d05179e8a32d05e4316433dc8531d5ebaa02389`.
Enable exactly one traffic-extension ASI. Existing asset weights and installed
vehicle assets supply the roster; there is no active hardcoded car/chapter list.
The default INI provides 150-capacity backing. Capacities are configurable:
do not impose that baseline on the user's existing 280/320 setup.

## What is established

R8 fixed the Getaway activity manager-key overflow. R9 retained those fixes
and added audio failure classification. R10 retained the capacity/native
decisions and added output levels: 0 minimal, 1 summaries (default), 2 full.
All safety hooks/counters remain active. No FPS improvement is claimed.

- [R9 combined test](analysis/USERCAP_R9_RUN26476_RESULTS_2026-11-18.md):
  49m35s, activities, Lua traffic changes, Story/menu/Replay and normal Quit;
  280-model workload. All 132 audio setup failures were native preview suppression.
- [R9 Headroom320](analysis/USERCAP_R9_RUN7044_RESULTS_2026-11-18.md):
  320 capacity with 280 actual models; request phases READY, 4 MiB reader exercised.
- [R10 Story](analysis/USERCAP_R10_RUN20268_RESULTS_2026-11-18.md) and
  [R10 Replay](analysis/USERCAP_R10_RUN23108_REPLAY_2026-11-18.md):
  positive user reports, 280 models with 320-capacity backing, roughly
  129-135 KB logs over five minutes each. Replay import/restore hashes match;
  reader/guard faults absent. These are summary-mode smoke tests.

READY alone does not certify simultaneous drawable residency. Summary logs
deliberately cannot certify every full-trace check. No log independently
proves the exact final quit/teardown sequence.

## Open scope

Actual 500/700/1000-model gameplay and unexercised traffic-frequency
combinations remain open. The 280-model campaign coverage
spans the R10 run through Chapter 5 and the R11 continuation. The worked
500-model INI is experimental.

Run 23108 recorded one local native 16-event audio refusal without an audible
symptom. Run 26716 recorded none. The R10 Chapter 5 dump captured an invalid
free-list head, while the R11 run confirmed live demand above stock ID capacity.

## Organization

The 2026-11-18 cleanup consolidates the accumulated handoffs and archives
superseded reports/closed evidence. See [the archive](archive/retired_2026-11-18/README.md)
and [analysis index](analysis/README.md). Original paths, bytes and SHA256 hashes
are preserved. Older files still needed by tooling remain in place as
prerequisites. Do not treat their dated next-step instructions as current.
