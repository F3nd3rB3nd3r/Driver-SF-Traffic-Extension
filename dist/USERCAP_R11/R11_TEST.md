# R11: native UID capacity and integrity test

These are the original test instructions for the Chapter 5 Shift crash in
run 41664. See the [package guide](README.md) for the live results and the
current installation choices.
It extends the separate shared native ID table from85000 to340000 entries,
retains native hashing/deduplication/removal, and adds occupancy/guard records.
The prior dump locates corruption in this table but does not prove exhaustion.

## Install for the test

1. Close the game. Keep a copy of your working R10 ASI and current INI.
2. Disable/move the R10 traffic ASI out of plugins. Enable **exactly one**
   traffic-extension ASI: `DriverSF_Unlimiter_USERCAP_R11.asi`.
3. Copy this folder's `DriverSF_Unlimiter.ini` beside it in plugins. It retains
   your Headroom320 values and adds `UidEntries=340000` under Limits.
   It keeps LogLevel=1. R10 rejects the new key, so use this INI with R11 only.
4. Keep the current Forza assets, all-SP280 AI and save. No executable/AI/save
   replacement is part of this test. Launch the game normally.

To revert, restore the R10 ASI **and your original INI without UidEntries**.
Do not substitute the default150 INI while using a280-model AI request.

## Test without restarting the playthrough

- Resume your Chapter5 save and enter **Deactivating bombs under trucks**.
- Repeat shifting into several traffic cars, including the previous failing
  action if possible. Note any crash, missing bodies/audio or unusual slowdown.
- If it succeeds, continue some missions/activities and shifts in the same
  process. A fresh session may use fewer IDs than the prior89-minute run;
  one successful mission alone does not establish long-session headroom.
- Return the matching `%TEMP%/DSFV29s_usercap_r11_<PID>.log`, plus the mission/
  action and how you ended the session. Keep the matching Driver.log/dump if
  something fails. Normal menu/quit is useful if the test completes.

Do not enable full logging merely for this test. Summary output retains:

- `UID_START`: configured capacity, cold-state/source count/root, relocated
  backing and installation status.
- `UID_STATUS`: native current count, projected peak, free head and operations,
  plus integrity failures. Healthy summaries follow the existing output policy.
- `UID_BOUNDARY`: first projected allocation beyond85000, retained even at
  minimal logging. A later current count above85000 confirms that larger live
  occupancy was actually reached; the boundary alone is pre-write evidence.
- `UID_FATAL`: the precise reason/count/head before a detected unsafe access.

Cold preflight refuses a live/nonempty native table or an existing game root,
so it cannot leave old cached binding pointers behind. Corruption is never
reset or silently ignored. If startup is refused or the process exits, keep
the new log; `UID_START`/`UID_FATAL` identifies that guard path. This is not an
unlogged fallback or a claim that every early exit is capacity exhaustion.

## Offline checks completed

Release/Win32 build and compiled PE32/contracts/ABI checks pass.26 isolated
processes cover copied native table/consumer instructions past85000, full-table
guards at85000 and340000, duplicate/recycle behavior, invalid state and live/
signature/root refusal, inherited logging/audio ABI/storage and cold startup
with150/280/320 profiles. No fixture runs the game's entry point or loop.
These offline checks were completed before the live tests.
