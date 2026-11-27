# Current R11 UID test and retained fixtures

`UidTableTest.cpp` executes copied native UID methods and actual direct value/
binding access instructions above85000 slots. It covers full-table/corrupt-state
guards, cold/signature/root refusal and the seven bridges. See
[R11 audit/test](../analysis/USERCAP_R11_UID_AUDIT_AND_TEST_2026-11-20.md).

## Retained R10 fixtures

- `LoggingPolicyTest.cpp`: production parser/output policy, capacities unchanged
  across log levels, essential failure retention, summary timing/roster/READY
  selection and real CapacityWrite output/metadata.
- `AudioSetupTraceTest.cpp`: retained audio failure classification and twenty
  bridge ABI invocations.
- `WideLimitsTest.cpp`: configured storage/native helpers and copied-image
  startup with the documented 150/280/320 profiles.

Run through the applicable scripts in [scripts/README.md](../scripts/README.md)
only when authorized. Native fixtures execute isolated routine slices, not
the game's entry point or loop. Successful numeric 500/700/1000 fixtures do
not establish gameplay at those actual roster sizes.

## Retained regression inputs

The other C++/generated include files support earlier resource/lifetime,
streaming-handler, manager-key, mission-capacity, parked, Replay and audio
fixes. Their historical names do not make them disposable. Production source
and fixture bytes were not changed by organization.

Old verification scripts may require the supported executable and historical
local evidence. Do not retarget their pinned packages/manifests casually.
The former expanded test index is preserved in
[the 2026-11-18 archive](../archive/retired_2026-11-18/README.md).
