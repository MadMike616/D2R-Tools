# Hook Inventory — Grail On!

## Plugin metadata

| Field | Value |
|---|---|
| Plugin name | Grail On! (MadMike fork; original creator Wild Healer) |
| Plugin ID | grail-on |
| Release version | 1.0.1 |
| Inventory updated | 2026-12-18 |
| Source revision | v1.0.1 release source; exact commit recorded in release-manifest.json |
| D2R build(s) audited | D2R 3.4.95032 / Loader-Core 1.4.1 read-only code; user-run round-trip/exit checks passed |
| D2RLoader SDK / Plugin ABI | SDK 0.5.0 at 8d6bf3633554800f0f870d9ae84fc1935ce223a3 / ABI 5 |
| Audit status | Partial |

## Scope and method

Inspected installation/restoration sites in src/plugin.cpp and the added
contract, bridge, saved-bit, worker and service headers. Nineteen native/OS
sites remain from the private 1.3.0-local build: the retained upstream sites,
the scoped game item-creation hook and the preview action guard. The merge of
upstream 1.2.3, author/version metadata and public test/build documentation adds
no interception site. Ordinary SDK callbacks are excluded. The service uses
loader communication only; it installs no native hook.

## Hook sites

| Site ID | Type | Target | Address / identifier | Operation | Guard / validation | Source reference | Notes |
|---|---|---|---|---|---|---|---|
| H-01 | shared slot | Item requirement display | RVA 0x3E2AF20 | Chain requirement result during grail draw | Thunk bytes, named export prefix, exact slot target, atomic swap | src/plugin.cpp InstallRequirementHooks | Existing upstream site |
| H-02 | CALL | Item Quality Backgrounds cannot-equip check | RVA 0xAD04 in d2rl-item-quality-backgrounds.dll | Redirect through nearby stub | CALL bytes and target prologue | src/plugin.cpp InstallRequirementHooks | Optional integration |
| H-03 | vtable | InventoryGrid draw | RVA 0x1CF3818 | Chain slot3 | Unwrapped witness slots25/33 | src/plugin.cpp WrapGridVtable | Shared native grid vtable |
| H-04 | vtable | InventoryGrid cell at point | RVA 0x1CF3898 | Chain slot19 | Unwrapped witness slots25/33 | src/plugin.cpp WrapGridVtable | Shared native grid vtable |
| H-05 | vtable | InventoryGrid cell rectangle | RVA 0x1CF38F8 | Chain slot31 | Unwrapped witness slots25/33 | src/plugin.cpp WrapGridVtable | Shared native grid vtable |
| H-06 | Inline | Item sound playback | RVA 0x1A0780 | Install sound-muting trampoline | Known bytes, existing entry-jump handling | src/plugin.cpp InstallSoundMute | Stub retained for in-flight calls |
| H-07 | Inline | Game item creation entry | RVA 0x43CD50 | Loader-managed trampoline; a thread-local, single-use decode scope substitutes only Grail On restore/probe creation; other and recursive calls forward unchanged | Complete 20-byte prologue; full named SerializeItem/ReadItemHeader export bodies; existing game load/unit/socket witnesses and scoped-decoder success check | src/plugin.cpp LocateStore / Materialize / LearnGame; src/store_create_bridge.hpp | Replaces the old direct D2RCore slot write; no core memory is modified. |
| H-08 | Inline | InventoryGrid item tooltip | RVA 0x2C3C30 | Chain comparison and hover tracking | Full19-byte prologue | src/plugin.cpp InstallComparison | Existing upstream site |
| H-09 | shared slot | Comparison tooltip builder | RVA 0x3E2B958 | Chain equipped comparison text | Qualified thunk, named export prefix, exact slot target and guarded swap | src/plugin.cpp InstallComparison | Shared tooltip channel |
| H-10 | shared slot | Localization key resolver | RVA 0x3E2B798 | Chain comparison header lookup | Qualified thunk, named export prefix, exact slot target and guarded swap | src/plugin.cpp InstallComparison | Existing upstream site |
| H-11 | CALL | Loot visibility | RVA 0x1517169 | Redirect visibility call | CALL instruction and resolved target | src/plugin.cpp InstallLoot | Existing upstream site |
| H-12 | CALL | Loot visibility | RVA 0x15176F9 | Redirect visibility call | CALL instruction and resolved target | src/plugin.cpp InstallLoot | Existing upstream site |
| H-13 | CALL | Loot visibility | RVA 0x1519539 | Redirect visibility call | CALL instruction and resolved target | src/plugin.cpp InstallLoot | Existing upstream site |
| H-14 | CALL | Loot visibility | RVA 0x15196F5 | Redirect visibility call | CALL instruction and resolved target | src/plugin.cpp InstallLoot | Existing upstream site |
| H-15 | shared slot | Slot placement drawing | RVA 0x3E2AED0 | Chain placement drawing | Qualified thunk, named export prefix, exact slot target and pointer swap | src/plugin.cpp InstallPlacement | Existing upstream site |
| H-16 | Inline | Cell background drawing | RVA 0x2C3AD0 | Chain background drawing | Original background prologue | src/plugin.cpp InstallPlacement | Existing upstream site |
| H-17 | Win32 input-message | WH_KEYBOARD_LL | N/A | Objective editor keyboard hook | Editor lifecycle | src/plugin.cpp ObjStartThread | Existing upstream site |
| H-18 | Win32 input-message | Game window WNDPROC | N/A | Subclass wheel and scrollbar input | Actual window discovery, owned-procedure restoration | src/plugin.cpp HookWheel, UnhookWheel | Existing upstream site |
| H-20 | Inline | InventoryGrid native action tooltip builder | RVA 0x2C4E00 | Return empty native inventory actions during stored picture-preview display; otherwise chain original | Complete16-byte entry; complete caller instruction sequence at RVA0x2C3E36; existing UI-thread PeekCellOn scope | src/plugin.cpp InstallPreviewActionGuard, HookInventoryActionText | User retest passed; runtime guard marker confirmed; SDK owns inline restoration |

## Known collision overlaps

| Other plugin | Shared target | Relationship | Evidence / notes |
|---|---|---|---|
| Perfect Frame | RVA 0x3E2B958 | Same slot, chained | Active source installs a comparison wrapper |
| Runeword-Free Rings | RVA 0x3E2B958 | Same slot, chained | Plugin-local inventory and source |
| Inventory Slots | InventoryGrid vtable slots19/31 | Possible shared slots, chained by Grail On | Explicit integration comment in WrapGridVtable; active installation not established |

## Audit notes

The complete original native guards and cross-plugin interactions have not
been revalidated for this fork; audit status remains Partial. H-19 was temporary
investigation instrumentation and is absent. H-20 retains its stable identifier.
The user confirmed stored-preview hover/scroll, deposit/withdrawal, leave/rejoin
with item verification, ordinary exit, and live tooltip collection colors for
the merged fork. This does not complete the cross-plugin native audit.

The creation bridge forwards ordinary and recursive native calls, permits only
one override in each thread-local restore/probe scope, and refuses withdrawal
if the decoder is not reached. D2RCore memory is not modified. Saved-item bytes
and GRL1 storage encoding remain unchanged.

The added service rejects non-UI/stale-player requests and snapshots under the
Grail lock, then releases it before calling consumers. The input, tooltip and
storage hooks belong to Grail On, independently of Runeword Tooltip's WH_MOUSE.
Drop Logger variants that require unmodified CreateItem entry bytes may reject
the entry after H-07 is installed; this is a byte-admission dependency.

Automated bridge, saved-bit and service tests accompany this source. Bundled
parser fixtures are synthetic. Private 150-record and compiled catalog checks
were performed separately; no user saves or table dumps are included.

Version 1.0.1 compares native installation/guard code with 1.0.0: the nineteen sites and native byte guards are unchanged. The new page-scope filter and owned-handle disposable key probe use SDK services only. Other custom pages are excluded from collection, direct lookup, moves and destruction; no cleanup outside the hosted Grail area remains. The user verified Market escrow save/reload and sold-item collection, recovery through Grail withdrawal, and payment/item persistence after another reload. Native audit stays Partial; these checks do not establish compatibility with every page plugin or host setup.

2026-12-18 release review: native interception sites, byte guards and data formats are unchanged from this plugin’s maintained baseline. Build/package changes introduce no additional hooks. Release-specific automated checks and game-test limits are recorded in the release manifest.
