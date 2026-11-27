# DriverSF Unlimiter R11

R11 expands the shared resource ID table from 85,000 to 340,000 entries by
default. It logs usage and reports invalid allocation states. The campaign
test reached 89,090 live IDs. The Replay test restored the 280-model roster
six times and unloaded cleanly.

1. Close the game and back up your current ASI and INI. Use an ASI loader
   and enable only [DriverSF_Unlimiter_USERCAP_R11.asi](DriverSF_Unlimiter_USERCAP_R11.asi)
   as the traffic extension.
2. Copy one profile beside the ASI in the game's plugins directory and name
   it `DriverSF_Unlimiter.ini`.
   - [Baseline150.ini](profiles/Baseline150.ini) is the starting profile for
     original traffic data. Earlier builds exercised this profile in
     gameplay. R11's live tests used Headroom320.
   - [Headroom320](DriverSF_Unlimiter.ini) is the tested profile for the
     280-model traffic setup. It uses 320 request slots, a 4 MiB Replay
     reader, and `UidEntries=340000`.
3. Start the game with your intended AI data and matching vehicle assets.
   Changes to the INI take effect at the next startup.

`UidEntries` sizes a shared engine table. It defaults to 340,000 when omitted,
and the minimum is 85,000. Use the [configuration guide](../../CONFIGURATION.md)
to choose the other budgets. To switch back to R10, restore your R10 INI
because it rejects the `UidEntries` key.

Summary logs go to `%TEMP%/DSFV29s_usercap_r11_<PID>.log` by default. The
[manifest](manifest.json) lists the package hashes, including the SHA-256
of the exact ASI used for both live tests.

- [280-model campaign continuation from Chapter 5](../../analysis/USERCAP_R11_RUN26716_CAMPAIGN_2026-11-27.md)
- [280-model Replay playback and cleanup](../../analysis/USERCAP_R11_RUN12408_REPLAY_2026-11-27.md)
- [UID implementation and offline checks](../../analysis/USERCAP_R11_UID_AUDIT_AND_TEST_2026-11-20.md)
