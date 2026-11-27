# R11 Replay validation for run 12408

The player reported smooth Replay playback. The log covers 6 minutes and 4
seconds with the same Headroom320 settings as the R11 campaign continuation,
including the 280-model roster, 4 MiB Replay reader, and 340,000 UID slots.

- Replay imported and restored the 280-model roster six times. Every pair
  matched the roster hash `699365A7` and its retained-reference count. All
  six Replay requests reached READY for all 280 models. The initial named
  traffic request was accepted with the same list, and its READY checkpoint
  was absent from the summary log.
- The reader recorded five constructions, five destructions, and four
  reuses of its 4 MiB backing. There were zero reader faults, allocation
  failures, fallbacks, or unmanaged calls. The final sample had null replay
  and simulation pointers and zero active temporary slots, confirming the
  Replay context was unloaded. The log ends with a periodic sample.
- The client probe recorded nine busy intervals and nine clears, with zero
  open intervals or read failures at the final sample. The busy-start count
  stayed at three between the 2:32 and 5:33 samples, then reached nine in the
  last sample. Summary logging gives counts and omits individual interval
  durations. The player reported no playback issues.
- All 889 vehicle audio setups succeeded. The model registry peaked at 284
  of 448 entries without a full event or lookup miss. The UID table peaked
  at 54,643 sampled live entries with zero failures or guard damage.

The generic log analyzer passed 51 of 52 checks. The remaining
`logging_full_trace` check requires level 2, while this run used level 1.
Together with the [campaign continuation](USERCAP_R11_RUN26716_CAMPAIGN_2026-11-27.md),
this completes the planned R11 gameplay checks at 280 models. The campaign
run validates live use beyond the original 85,000-ID capacity, and run
12408 validates playback and Replay cleanup.

Input `dist/USERCAP_R11/DSFV29s_usercap_r11_12408.log` contains 638 records
and 164,811 bytes. SHA256
`b57357932779cc0be51f407745393323d86f664339b00107171de9cd847e8f97`.
