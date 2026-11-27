# R10 playthrough41664: Shift crash in an unextended native ID table

The dump, R10 log and subsequently supplied Driver.log describe the same
crash. The user reached Chapter 5 and crashed while shifting into another car
during a mission. Driver.log identifies that mission as **Deactivating bombs
under trucks** (Mission 35). It deliberately selects `Chapter 7 Tickingclock`;
that traffic-setting name does not mean progression had reached Chapter 7.

The confirmed failure is an invalid free-list index in a separate native
64-bit-ID registration table. Static code fixes its capacity at **85000**.
It is not the hash-node arena controlled by `HashExtraEntries`, and it is not
covered by the current configurable extensions. Exhaustion is a strong
candidate, but occupancy and the preceding corrupting operation are absent
from this small dump. Do not report a proven full-table count or enlarge an
unrelated existing INI value.

This is read-only dump/log/executable analysis plus workspace evidence/handoff
writes. No production source, ASI, INI, AI asset, save or game installation was
changed. No build, game/debugger execution, dependency install, commit or push.
The installed Microsoft disassembler inspected the executable on disk only.

## Inputs and correlation

Exact input sizes/hashes are in
`usercap_r10_playthrough41664_2026-11-20/inputs.json`:

- `config/DSFV29s_usercap_r10_41664.log`: 2132643 bytes.
- `config/Driver_20261120_122512.dmp`: 607850 bytes; process ID **41664**.
- `config/Driver.log`: 1003000 bytes. Its final fatal address and registers
  match the exception context in the dump, rather than a different session.

The SS Test Driver.exe is 12773688 bytes with supported SHA256
`c79987b0548f7130337c3f295c8fe269e120ceddad55c1159e6f5cbc6aa26616`.
The exception instruction bytes captured by the dump match the original file.
Loaded plugins include R10, DriverNGHook and dsfforza. The presence of those
modules does not identify any one plugin as the cause.

The last traffic event is hash `19D51C62`, frequency 0, at tick5283688ms;
Driver.log shows the corresponding mission traffic request. Last R10 record
is tick5356656ms: approximately **89m16.7s** after ASI logging started. Lua's
mission save timestamp uses a different clock, so it is not subtracted directly
from ASI elapsed time. The setting request precedes the last log record by
about73 seconds; the small gap between the final record and the fatal is not
timed independently.

## Confirmed native fault

Exception: `C0000005`, read, EIP **004943BA**, effective address **B5804128**.

Relevant context:

| Value | Meaning |
| --- | --- |
| ECX=`00FEE178` | Global native ID-table base. |
| EAX=`2D1DBFDC` | Value loaded from its free-list head; invalid as a slot index. |
| ESI=`2D1DBFDC`, EDI=`AF1712E0` | The two DWORD halves of the ID being registered. They are not proven heap pointers. |
| EBX=`00014C08` | **85000**, set by the function as its hash divisor; this is not measured occupancy. |

The fault is `mov ebx,[ecx+eax*4+0xA6040]`.
`(0xFEE178 + 4*0x2D1DBFDC + 0xA6040) mod 2^32 = 0xB5804128`, matching
the exception's read address. Valid indices are0..84999, with FFFFFFFF as the
list terminator. The incoming value is neither.

The return address at stack+0x0C is `008749EE`, immediately after the real call
to `00494390` at `008749E9`. The caller registers two ID values per iteration
and stores returned indices in its object. Another compatible return address
is `00878C95` following a call into the enclosing initialization routine.
The EBP chain is unavailable (EBP=8); additional stack code-looking values are
not presented as a fully unwound stack.

## Static table layout and exhaustion mechanism

Initialization is `00494300`, reached from static-init thunk `00D29A70`.
Registration/deduplication is `00494390`; removal is `00494450`. The adjacent
type-tag getter returns ASCII `UIDL`. "Native UID/ID-registration table" is a
working descriptive label, not a recovered source-code symbol.

With N=85000, the object contains:

| Offset | Storage |
| --- | --- |
|0|N eight-byte ID values. |
|`0xA6040 = 8N`|N four-byte links used by free lists and hash chains. |
|`0xF9060 = 12N`|N four-byte bucket heads. |
|`0x14C080 = 16N`|N four-byte auxiliary slots, accessed directly by consumers. Later audit identifies resource-binding pointers, not reference counts. |
|`0x19F0A0 = 20N`|Free-list head. |
|`0x19F0A4`|Entry count. |

Initialization chains all85000 free slots and terminates the last link with
FFFFFFFF. Both insertion branches read the free head and index its link array
**without checking for exhaustion or an out-of-range index**.

If the free head becomes FFFFFFFF, the next allocation's link read aliases
the high DWORD of the last ID: `links[-1] == values[N-1].high`. Native code
then places that ID word into the free head and writes outside the value array.
A later insert can fail exactly as observed with the invalid ID word used as
an index. `table_arithmetic.json` records this deterministic arithmetic match;
it is a synthetic mechanism illustration, not a native/game test or proof of
this dump's occupancy.

The dump omits the actual global free-head/count fields, last slot and its
link/refcount arrays. EAX proves the head value at the failing instruction,
but it cannot identify when or why it became corrupt. Earlier corruption,
retention/lifetime behavior and genuine capacity demand must be distinguished
before claiming a complete cause/fix.

The scoped static reference search found57 direct registration calls,62 base
address references (including initialization) and22 direct references to the
auxiliary/reference array. Removal is used by a resource cleanup path. This
is a shared engine table, not one entry per vehicle. A proper extension must
cover initialization, all arrays, bucket geometry, returned indices and direct
consumers; changing one comparison/constant is insufficient.

Existing `HashExtraEntries` instead extends the45000-node arena hooked at
`00BAEDB6`, with24-byte nodes. It has a different layout/allocator. The current
run issues56260 extra nodes against180000 configured; raising that key cannot
resize the UID table identified here.

## What the long playthrough validates

The log has **44 accepted phases, all280 IDs, all with native READY observed**.
It records22 named setting/frequency combinations across exposition,
Chapters1-5 and mission variants, including Chapter4 frequencies0,1,2. The
last named setting is reused by Mission35. This adds real earlier-chapter and
nonzero-frequency evidence, without claiming later chapters or completion of
the crashing mission. Visual/audio/FPS observations beyond the user's crash
description were not independently supplied for this session.

Recorded widened-system counters show:

- No manager-key, streaming-handler, pending-map, callback, cleanup, registration
  map or reader guard/capacity failures. Manager-key peak280/1098 and scheduler
  peak312/1098. Replay playback is not exercised (reader constructs0); normal
  gameplay snapshot captures are not playback validation.
- Audio model registry peak286/448, full0, misses0, guards0. There are11280
  setup attempts,7962 successful and3318 false returns. All3318 are explicitly
  `previewSuppressed`, with all other reason counters0 and detailDropped0.
  Global audio ceilingHits0, local full16=0; sampled shared-pool use remains
  below its playback threshold. This does not point to a new audio-pool fix.
- The old bounded audio-reason diagnostic event directory reports89880 failed
  bookkeeping lookups after filling its512 keys. This is **probe saturation**,
  not a game event-list refusal; ownerOverflow/invalid0. Per-event attribution
  from that older probe is incomplete. The separate R9/R10 setup-reason ring
  reports no dropped details.
- The2.03MiB summary log covers approximately89 minutes, not a return to full
  trace output. The generic analyzer is48/50: strict `audio_setup` is false
  because of the preview returns, and `logging_full_trace` is intentionally
  false at level1. It is not a clean-session certification: the dump proves
  a native crash even though no ASI FATAL record was emitted.

## Next step

Audit the85000-entry table's remaining direct consumers and index/lifetime
rules, then prepare a dedicated test with correct widened backing and current/
peak/free-head diagnostics plus pre-write integrity checks. Avoid increasing
unrelated existing limits or attempting to repair an already-corrupt head.
The present dump is sufficient to locate the failing subsystem and demonstrate
the unchecked path, but a guarded runtime test is needed to measure occupancy
and distinguish legitimate pressure from earlier corruption/lifetime errors.

That initial analysis built/installed no ASI. The subsequent authorized
[R11 audit/test](USERCAP_R11_UID_AUDIT_AND_TEST_2026-11-20.md) corrects the
auxiliary-array interpretation and stages an instrumented capacity experiment.
Detailed JSON, static disassembly and
the reference list are under `usercap_r10_playthrough41664_2026-11-20/`.
