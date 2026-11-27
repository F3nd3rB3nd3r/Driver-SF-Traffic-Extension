# R11: audited native UID table extension and occupancy test

The user authorized continuing the audit and preparing the instrumented test
after run41664's Chapter5 Shift crash. The active Release/Win32 project now
targets a separate R11 output; R10's tested/published bytes remain unchanged.
The R11 test is staged in `dist/USERCAP_R11`, not installed. No game/debugger
launch, asset/INI/save deployment, commit or push occurred.

## Completed static audit

Supported SS Test Driver.exe remains SHA256
`c79987b0548f7130337c3f295c8fe269e120ceddad55c1159e6f5cbc6aa26616`.
The table methods are native00494300..004944FA, global00FEE178. The full-method
contract is FNV1a218498EC. Instruction decoding and raw native bytes identify
128 coupled operand patches:87 global-address operands plus41 native layout/
capacity operands. Global forms are62 base references,3 base+4 value reads,
and22 auxiliary-array references. The initializer's negative displacement,
last-link/bucket writes and both hash divisors are included.

The direct registration consumers retain DWORD indices. Their post-call
stores/lookups do not narrow EAX to a16-bit handle. The ushort comparisons in
the crashing caller are the loop's model-data ordinal, not the UID index.
The native helper allocator also has a stored function address, so it and its
free helper receive integrity hooks rather than being dismissed as unused.

**Correction to the first crash report's tentative layout label:** the fourth
array stores resource-binding pointers, not reference counts. Direct readers
load pointers, binders store/reset them, and native removal clears the slot.
006C141B caches the array address into an instance during setup and obtains
the global game root. R11 patches that address too and refuses installation
once that root exists, even with an empty UID table. This avoids hot migration
or leaving already-created instances pointing to old backing. Existing ID
values/links/buckets/bindings must be cold; no populated table is moved.

DriverNGHook and dsfforza on disk have no literal references to the audited
table/base+4/binding-array or insert/remove method addresses. This is a scoped
compatibility observation, not a proof about arbitrary third-party modules.

## Runtime change

- New independent `[Limits] UidEntries`, default340000 and minimum85000.
  Signed allocation/layout arithmetic is checked; it is not a vehicle count.
  Parser application is transactional. All other GenericLimits fields and
  defaults are retained; this key is R11-only.
- A process-lifetime guarded20*N+8-byte block contains values, links, bucket
  heads, resource bindings and head/count. At340000 this requests6800008 bytes
  plus64 guard bytes (about6.5MiB). The old static region remains in the EXE;
  this is additional backing, not a complete game-memory estimate.
- All128 operands are signature-checked before mutation. The native algorithm
  and its DWORD returned indices remain; buckets and arrays resize together.
  Install failure restores fields/hooks and checks the original method hash.
- Seven bridges preserve GP registers/flags and x87/SSE state. They guard
  initialization, insertion, both new-slot branches, removal and raw allocate/
  free. They reject invalid counts/indices/links/chains/guards before native
  accesses; no corrupt head is reset. Actual operation outcomes remain native.
- `UID_START`, sampled `UID_STATUS`, a once-only stock-boundary record and
  actionable `UID_FATAL` retain output levels0/1/2. No per-insert trace spam.
  Current count is a native counter; peak is explicitly projected before a
  write. Operation counters are hook/check counts, not successful removals.

The vehicle/audio/Replay settings in the paired test INI are the existing
Headroom320 full values; only UidEntries is added. The all-SP280 AI and installed
R10/INI are untouched. A larger table is a controlled experiment, not evidence
that run41664's missing occupancy was85000 or that there is no lifetime issue.

## Verification

`test_uid_table.py` passes26 isolated processes:

- Raw and already-initialized empty native states; populated/root/signature
  refusal before mutation; full parent cold-patch compatibility.
- Actual copied native insert/lookup/deduplicate/remove/recycle past85000,
  with native high-word and binding read/clear/cached-pointer instructions.
  Values above85000 address the new arrays rather than old metadata.
- Actual full-table refusal at85000 and340000; the captured invalid head
  2D1DBFDC, invalid next/bucket and storage guard fail before unsafe access.
- Both raw helper bridges execute; all seven hook paths are exercised.
-243 retained logging/parser/backend assertions,1084 audio assertions including
  twenty bridge ABI invocations, storage dimensions18/150/255/256/280/320/
  500/700/1000 and combined cold startup at150/280/320. These are fixtures,
  not gameplay or high-roster certification. Fake fixture roots are explicitly
  cleared before testing the real pre-root UID installation contract.

`verify_uid_table.py` passes fixture/source/executable hashes, compiled128
operand contracts and all87 decoded address operands, seven compiled bridge
preservation patterns, PE32/no-CRT imports (kernel32/psapi only), default340000,
UID parser failures and the thirteen inherited generic-log negative cases.
The supplied R10 log retains its exact two nonpassing checks (preview setup
returns/full-trace scope), and the packaged R10 ASI retains its SHA256.

R11 ASI:340992 bytes, SHA256
`f57e6641f6acdee097e128dd8d05179e8a32d05e4316433dc8531d5ebaa02389`.
Evidence: `uid_table_r11_2026-11-20/instruction_audit.json`, consumer windows,
patch plan, native disassembly, fixtures/manifest and build verification.

## Live follow-up

The [campaign continuation](USERCAP_R11_RUN26716_CAMPAIGN_2026-11-27.md)
confirmed 89,090 live IDs in R11. The [Replay run](USERCAP_R11_RUN12408_REPLAY_2026-11-27.md)
completed six 280-model restores and reader cleanup.
The [R11 package guide](../dist/USERCAP_R11/README.md) covers installation.
