# R11 campaign validation for run 26716

The player reported finishing the campaign without issues after the R11
handoff from the Chapter 5 save. Run 26716 contains 1h 08m 18s of telemetry
from one R11 process using the 280-model traffic roster and the Headroom320
configuration with `UidEntries=340000` and `LogLevel=1`.

## Shared ID table

| Record | Elapsed | Result |
| --- | --- | --- |
| UID_START (line 23) | Startup | Cold relocation to 340,000 slots, with all 128 operands and 7 hooks installed |
| UID_BOUNDARY (line 3105) | 27:44.281 | 85,000 live entries, with the next insertion projected at 85,001 |
| UID_STATUS (line 3158) | 28:13.875 | 85,063 live entries, confirming use beyond the stock table |
| UID_STATUS (line 7536) | 1:06:29.656 | 89,090 live entries and a projected peak of 89,090 |
| Last UID_STATUS (line 7787) | 1:08:00.266 | 89,090 live entries, zero UID failures or guard damage |

80 of the 136 UID status samples exceeded the original 85,000-entry limit.
The observed maximum used 26.2% of the configured 340,000 slots and exceeded
stock capacity by 4,090. This confirms that this workload used the extension
during gameplay. Exhaustion is a stronger explanation for the earlier R10
crash, whose dump captured an invalid free-list head but lacked the table count.

## Traffic, audio and Replay

- All 24 accepted requests reported all 280 models READY. They used the same
  effective roster across 17 distinct traffic setting hashes at frequency 0.
  READY is a streaming checkpoint. The player's report supplies the gameplay
  result.
- No fatal record or UID, streaming-handler, manager-key, or other monitored
  capacity guard failure was recorded. Parked traffic selected up to 103
  distinct models, with zero invalid picks or guard damage.
- The audio model registry peaked at 287 of 448 entries, with zero full
  events or lookup misses. Shared pool samples stayed below the playback
  threshold, and the native 16-event gate recorded zero refusals. Of 1,896
  unsuccessful setup calls, 1,881 were preview suppression and 15 were mode
  initializer refusals paired with a snapshot flag on model 298. Those 15
  occurred over less than two seconds on one vehicle and had no reported
  audible symptom. The audio reason probe's 65,734 event overflows belong
  to its diagnostic tracking directory.
- The generic log analyzer passed 50 of 52 checks. Its `audio_setup` check
  requires zero setup refusals, and `logging_full_trace` requires level 2.
  The UID startup and status checks both passed.
- Replay recorded 764 saves. The reader recorded zero constructions, so R11
  playback remains outside this run's coverage. The last records are periodic
  samples. Campaign completion comes from the player's report.

The combined R10 and R11 sessions cover progression through the campaign,
with R11 tested after the Chapter 5 handoff. The result applies to this
280-model configuration. The run gives no reason to adjust the UID budget or
other limits.

Input: `dist/USERCAP_R11/DSFV29s_usercap_r11_26716.log`, 1,762,146 bytes,
SHA256 `90bb5e98852b9494e5ff6db18045eb3f7cb0c7640f629316d2e5d1f212fe3cc3`.
