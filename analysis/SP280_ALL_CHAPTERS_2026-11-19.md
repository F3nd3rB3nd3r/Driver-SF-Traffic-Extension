# All named single-player traffic settings: Chapter 7's 280-model distribution

The user requested all 280 installed models in every single-player-related
chapter, using Chapter 7 as the sample. The active SS Test asset was edited and
installed after a verified original backup. No ASI, INI, executable, vehicle
asset or save changed; no build/game/debugger was run and nothing was pushed.

## Installed file and recovery

Target: `E:/Games/Driver San Francisco SS Test/media/san_franciscoAI.fchunk`.

| File | Bytes | SHA256 |
| --- | ---: | --- |
| Original / backup |4741120|`ef0d582f8523942462312f55650d129e155689e5e7911c40bfb00b96a07ab514`|
| Prepared / installed |4853760|`d94ddd8328f579a4983a817a8a559376178141118359e5793960e5c5c0af37a5`|

The local `sp280_all_chapters_2026-11-19/` directory holds the original
`san_franciscoAI.before.fchunk` backup and prepared
`san_franciscoAI.all_sp280.fchunk` copy.
Restore the backup to the target path to undo the asset edit. Restart the game
after installing/restoring an asset. Original target hash, backup and prepared
hashes were checked before replacement; installed bytes were read back after it.

## Selection and change

Names are matched by hash, using the retained traffic-name reference, and all
54 resolved names were checked with the game's CRC seed. Old reference roster
counts were not used. Current arrays/routing were decoded from the actual input.

- Chapter 7's 16 routed probability tables have an identical 325-row ID/weight
  map: 280 IDs at weight 1, the remaining 45 rows at zero.
- The same map is now used by all 125 tables routed by the 45 named SP settings
  across their 51 active frequency profiles. Nineteen tables already matched;
  106 tables were extended/updated.
- Coverage includes Chapters 1-8, chapter mission variants, exposition variants,
  Epilogue, Free Drive, cut-scene traffic, chases and challenges. Only the
  existing active frequency groups are used; empty native groups stay empty.
- The 17 online tables are disjoint from the SP tables. Their weights remain
  identical and all 20 named online profiles are unchanged in the roster audit.
- Two unresolved setting hashes share SP tables: `9CB17769` (one profile) and
  `CC9F35B5` (three profiles). They consequently use the same 280 models.
  Exclusive unresolved/online tables are preserved; unidentified settings are
  not arbitrarily classified as SP.

This changes traffic model availability/probability weights, not the population
of vehicle instances. Native preload lists, setting hashes/records, routes,
zone data and scripted vehicle IDs are not rewritten. R10 AssetWeights derives
the expanded effective request from the active probability tables.

## Static verification

The CHNK/AIRT/NONR nesting was rebuilt using the inspected TrafficEditor's
container layout/alignment rules. AIEX's existing tail weight array was resized,
table row offsets/counts/totals updated, and parent sizes/sibling offsets fixed.
The separate AIRF payload is byte-identical. AIEX bytes before the weight tail
are unchanged except the weight-array header and table metadata. Unselected
table row data/totals are identical. Both old and new containers parse.

The separate existing `audit_generic_traffic_asset.py` decoder checks the
prepared and installed files. Every named SP profile has 280 positive models
and a 280-ID native/weighted union, with valid IDs. Native lists/order match
before/after for all 80 active profiles. The maximum effective request is 280.

The existing SS Test Headroom320 full INI is unchanged (320 request entries,
330 model slots, 448 audio-model entries, 768 Replay references, AssetWeights,
summary logging). It still matches the workspace profile byte-for-byte.

Evidence and the reproducible workspace-only preparation script are in
`sp280_all_chapters_2026-11-19/`: input/routing, before/after/installed audits,
`verification.json` and `prepare.py`. The preparation script refuses a source
hash other than the audited original; installation was a separate guarded copy.

The later live tests used this distribution. See
[R10 through Chapter 5](USERCAP_R10_PLAYTHROUGH41664_CRASH_2026-11-20.md)
and the [R11 campaign continuation](USERCAP_R11_RUN26716_CAMPAIGN_2026-11-27.md).
