# Fork changes — 1.0.0

The fork retains upstream 1.2.3, including its cross-tier unique/set matching and
Hide stored wording. The changes below are the accumulated local modifications
originally developed against upstream 1.2.2, now merged onto 1.2.3.

- Guard stored picture previews from native inventory action checks that could
  allocate temporary grid 8 and conflict with Grail's custom page. The guard
  validates the complete entry and caller sequence; normal tooltips call through.
- Replace the global std::thread owner with ShutdownSafeWorker. Explicit unload
  stops/joins; process termination avoids a joinable-thread destructor and loader-
  lock waits. Check worker startup/cleanup failures.
- Migrate manifest/resources to SDK 0.5.0 / ABI 5 and target Loader 1.4.1.
- Qualify requirement display, placement drawing, item/comparison tooltips and
  localization thunk slots against named exports and expected bytes/targets.
- Accept Loader 1.4.1's qualified UseInventoryGridItemAtCell witness in grid
  vtable slot 33, retaining the existing draw/cell wrappers.
- Use validated SerializeItem and ReadItemHeader exports instead of old thunk RVAs.
- Replace temporary writes into D2RCore's creation slot with a loader-managed
  game CreateItem hook. The decoding scope is thread-local and single-use;
  recursive socket-child creations and ordinary calls follow the native path.
- Make decoder state thread-local and storage readiness atomic. If saved-item
  creation misses the decoder, remove the generated substitute, retain the saved
  record and disable further storage operations.
- Read fingerprints, graphic variants and runewords through SavedItemBits, which
  recognizes format 5 and both format-6 custom-page prefix forms without changing
  stored bytes. Add bounds checks and refuse unknown/truncated prefixes.
- Publish the read-only runeword-candidates-v1 service: exact sockets, inherited
  allowed/excluded types, one row per recipe with the same preferred category as
  RunewordEntry, localized ordered runes and physical completed storage status.
  Refuse non-UI calls and stale player/session data; visit copied snapshots after
  releasing the Grail lock. Bases, checkboxes, history, withdrawals and Lost items
  do not count as stored completed runewords.
- Adapt PNG embedding, return-address/noinline intrinsics, the Windows small macro
  and destination coordinate casts for MSVC. Original artwork bytes are retained.
- Embed I Hate TOMLs exclusion metadata without moving legacy settings/storage.
- Identify the original creator as Wild Healer in loader and Windows author/company
  metadata; credit MadMike as fork maintainer. Fork numbering starts at 1.0.0.
- Add portable MSVC Release build instructions, hook inventory, scoped MIT/third-
  party notices, synthetic parser fixtures and bridge/service regression tests.
  Private saved records and mod table fixtures are excluded. Existing upstream
  translations and icon credits are preserved. Temporary investigation hooks,
  observers and trace instrumentation are absent.

## Optimization review

The added service scans the catalog once and groups matches by recipe before
building copied results. No additional runtime optimization was found worth
changing its behavior for this publication. The build now generates PNG arrays
outside the source tree from retained upstream images, avoiding a duplicate
8 MB generated header in source. The generated-header build produced the same
DLL SHA-256 as the pre-generated-header build. Matcher/bridge/parser checks
pass. Native-hook coverage remains Partial as documented in HOOK_INVENTORY.md.
