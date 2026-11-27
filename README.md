# DriverSF Traffic Extension / Unlimiter

Extends Driver: San Francisco civilian-traffic resource capacities. Traffic
models and probabilities come from the installed AI data and vehicle assets;
the mod has no active hardcoded car/chapter roster.

Read [START_HERE.md](START_HERE.md), then [NEXT_ACTION.md](NEXT_ACTION.md) for
workspace state. Read [CONFIGURATION.md](CONFIGURATION.md) for every INI key,
automatic calculation, tested profile and logging level.
For a larger roster, start with the
[worked 500-model setup](CONFIGURATION.md#setting-up-a-larger-roster-a-worked-500-model-example).
It explains the individual budgets and includes an explicitly untested example
INI; the current gameplay evidence still covers actual rosters up to 280 models.

**USERCAP_R11** is the current repository candidate. It expands the shared
resource ID table to 340,000 entries by default and logs usage. The tested
configuration uses 280 models with the Headroom320 INI. The package also
includes the 150-capacity starting profile.
[Download and installation instructions](dist/USERCAP_R11/README.md)

The player completed the campaign after switching to R11 in Chapter 5. The
ID table reached 89,090 live entries, above the original 85,000-entry limit.
The Replay test restored all 280 models and closed the reader cleanly.
[Campaign results](analysis/USERCAP_R11_RUN26716_CAMPAIGN_2026-11-27.md) ·
[Replay results](analysis/USERCAP_R11_RUN12408_REPLAY_2026-11-27.md)

R9 completed the [49-minute combined test](analysis/USERCAP_R9_RUN26476_RESULTS_2026-11-18.md)
and the [Headroom320 test](analysis/USERCAP_R9_RUN7044_RESULTS_2026-11-18.md).
All recorded traffic phases reached native READY, and the user reported normal
visual/audio behavior. Classified audio setup rejections were native preview
suppression. These results cover the observed280-model workloads, not every
chapter mission or arbitrary larger roster. READY alone does not certify
simultaneous drawable residency.

[Default INI](config/DriverSF_Unlimiter.ini) retains the150-capacity baseline.
[Expanded280](config/profiles/Expanded280.ini) and
[Headroom320](config/profiles/Headroom320.ini) retain the values exercised in R9.
R10 adds `[Diagnostics] LogLevel=0/1/2`;1 is summary output by default and2
restores full tracing. Safety checks and native limits/decisions are unchanged.
These new INIs require the updated build; R9 rejects the Diagnostics section.

Enable one traffic-extension ASI and put `DriverSF_Unlimiter.ini` beside it.
Restart after changes. Missing assets, incorrect IDs or probabilities are not
fixed by increasing memory budgets. There is no universal MiB-per-car formula.

For development, the active Release/Win32 target writes R11 to
`build/v29s_usercap_r11/`. `scripts/test_uid_table.py` exercises native UID
routine fixtures, cold startup, audio and logging. It never starts the game.
`scripts/analyze_generic_limits_log.py` checks supplied logs;
reduced logging is explicitly insufficient for a full-trace certification.
Earlier verifiers remain pinned to their original revisions and prerequisites;
see [scripts/README.md](scripts/README.md) and [tests/README.md](tests/README.md).

Full session logs/dumps, generated fixtures and retired artifacts remain local.
Do not run old experiments as active build entry points. The dated archive
preserves earlier paths/bytes and is not a second active build tree.

The [2026-11-18 cleanup](analysis/WORKSPACE_CLEANUP_2026-11-18.md) replaces
accumulated handoffs and baseline guidance with the R10 state at the time.
Superseded documents and closed evidence are preserved in a verified archive;
retained historical prerequisites are explicitly separate from current tasks.
