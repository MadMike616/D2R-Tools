# Grail On! — MadMike fork

Original creator and plugin author: **Wild Healer**. Fork maintainer: **MadMike**.
Fork version **1.0.0**, based on upstream Grail On 1.2.3 with the retained local
preview/shutdown fixes, Loader 1.4.1 repairs and optional runeword status service.
The original creator has granted permission for this fork, as reported by its
maintainer. Original upstream rights and artwork credits remain in effect;
MIT applies only to MadMike's original additions and modifications.

## Fork changes and requirements

- Targets **D2RLoader 1.4.1**, **SDK 0.5.0 / Plugin ABI 5** on Windows x64.
- Fixes stored preview action checks that could allocate a temporary inventory
  grid conflicting with the custom page, and avoids a joinable-thread destructor
  during process exit.
- Requalifies loader exports, thunk targets and inventory vtable witnesses;
  restores saved items through a scoped loader-managed game hook, without
  modifying D2RCore memory. Failed decoder interception preserves the record.
- Reads format-5/6 saved-item fingerprints, picture variants and runewords through
  a logical view; the existing Grail file format and saved bytes are retained.
- Publishes `grail-on/runeword-candidates-v1` for the separate
  [Runeword Tooltip](https://github.com/MadMike616/d2rl-runeword-tooltip) plugin.
  This read-only service supplies matching recipes, ordered localized runes and
  whether the active player's completed runeword is physically stored. The
  tooltip uses green/red names with this service, and gold names with its
  standalone TXT fallback. Install both DLLs for live collection colors.

See [CHANGES.md](CHANGES.md) for all changes and [HOOK_INVENTORY.md](HOOK_INVENTORY.md)
for the partial native-hook audit and known overlaps. The compatibility checks
are tied to the audited native layouts; unsupported layouts leave the relevant
feature disabled. No additional explicit game-version gate is introduced.

## Build this fork

Use MSVC x64 and C++20 with PluginSDK 0.5.0, pinned revision
`8d6bf3633554800f0f870d9ae84fc1935ce223a3` from
[D2RLoader/PluginSDK](https://github.com/D2RLoader/PluginSDK).
Run `tools/build.ps1` with `-BuildDirectory`, `-SdkDirectory` and `-VsDevCmd`.
Build output must be outside this source folder. The script builds Release,
checks version/author metadata and runs the restoration, synthetic saved-bit
and read-only service tests. Optional `-CompiledTablesDirectory` accepts the
plugin's four table dumps for additional catalog-matcher checks. No table
extraction is performed by the script.

The included saved-bit fixtures are synthetic streams, not character saves or
real stored items. Private saved-record fixtures and game table dumps are not
shipped. The previous MinGW build entry point is retained only as an explanatory
stub; use the tested PowerShell/MSVC build for this fork.

## Verification

The preview and shutdown fixes have prior user-run evidence. Restoration,
format-5/6 parsing and service behavior have automated regression coverage.
The latest fork build still needs a fresh game round-trip check: launch through
D2RLoader, open Grail, hover/scroll stored previews, deposit and withdraw an item,
leave/rejoin, confirm the returned item, and exit normally. With Runeword Tooltip,
check green/red names on an empty socketed base and changes after withdrawal.
Do not treat automated checks as verification of every mod or hook combination.

## Upstream features and usage

D2RLoader plugin that puts your holy grail inside the game: every unique, set item and runeword has its own tile on a grail page you open from the inventory, and the items you find go straight into it.

- **Your grail, in game**: open it with the grail button on the left edge of the inventory. Menus along the top and a category column on the left sort uniques by item type, set items by set (class sets with their class), and runewords by item type (gloves, belts and boots too when a mod gives them runewords, and the runeword categories a mod adds to the game's tables), then socket count. Uniques that can be ethereal get a second tile for their ethereal copy.
- **Drop it in**: drop a grail item on the page, or Ctrl+click it, and it goes straight to its own tile, wherever that tile is. Only one copy of each item may be stored: a twin of a stored copy stays out. Take a copy out by clicking it, or Ctrl+click it to send it to your inventory.
- **Misc items**: track misc item types (runes, gems, a mod's own items) on the settings page and each gets a category in the Misc menu, one tile per item: either the items themselves are stored, or a click ticks the tile off. Misc gets its own stats page and counts in the overview.
- **Custom objectives**: write your own goals on the settings page, each with an icon, and tick them off in the Objectives menu. They have their own stats page and count in the overview.
- **Search**: the search bar under the window finds items by name and dims the rest; Enter or the arrows go to the next match.
- **Middle click**: middle click a grail item anywhere to show its tile, even with the grail closed.
- **Season reworks**: items the current ladder season reworked only take copies made with their new stats; older copies go to Lost items.
- **Runeword bases**: a plain or superior base with the right socket count can wait in an empty runeword tile it can be made into: drop it on that tile.
- **Stats**: an overview and one page per kind (uniques, ethereal uniques, set items, runewords, misc, objectives) show what you have found, stored and have perfect, with ring charts and per category bars.
- **Perfect copies**: a stored copy whose variable rolls are all the best gets a gold frame around its tile. Items with nothing that rolls count as perfect.
- **Compare**: while the grail is open, hovering a grail item anywhere shows its stored copy as the game's comparison tooltip, always or only with Shift.
- **Loot filter**: hide uniques, ethereal uniques and set items on the ground once the grail has them, or has them perfect.
- **Spoilers**: unfound entries show their base item's name and picture until you find them, or their own if you choose.
- **Follows your mod**: the lists, names and pictures come from the running game's own tables and files, so modded uniques, sets and runewords are there.
- **Your language**: the grail speaks every language the game has. It uses the game's own texts where they exist, so a mod that adds or changes translations carries over, and its own translations for the rest. It follows the game's language unless you pick another on the settings page.

The grail needs only 3x5 cells of the custom page, a place items pass through on their way in or out: the grail file keeps every stored item and each tile shows its copy as a picture. Removing the plugin leaves no grail items on the page, so your characters load without it.

This fork checks the relevant native layouts before enabling its hooks. Use the Loader 1.4.1 / ABI 5 requirements above; upstream game-build testing is not a new verification claim for this fork.

## Player Page Host

D2RLoader 1.3.1 allows one custom page. With [Player Page Host](https://d2rloader.net/hub/plugins/aaa-player-page-host) installed, Grail On! takes a 3x5 area of the host's page, so other plugins that use the host can share it. Without it, Grail On! uses the custom page on its own, and another plugin that needs the custom page (such as Charm Inventory) cannot run beside it.

In a TCP/IP game you joined, only the hosting game can change items: Grail On! asks the hosting player's Player Page Host (1.0.2 or later) to store and give back items. Without it there, the grail can be browsed but items can't go in or out. Stored items that are not on screen can't be compared there.

## Install

Use this fork's [Grail On releases](https://github.com/MadMike616/D2R-Tools/releases). Copy `d2rl-grail-on.dll` to the active mod's `d2rloader/plugins/` folder, or `<game>/d2rloader/plugins/` for a global installation. Install one active copy, replacing the older Grail On DLL. Remove the DLL to uninstall. Keep backups of your Grail files when testing an update. Loader-owned `config/grail-on.toml` contains I Hate TOMLs metadata; Grail's own settings and storage retain the locations listed below. Default TOMLs are embedded and need not be copied from source.

## Files

- Settings: `Saved Games\Diablo II Resurrected\grail-storage\grail-on.toml`, written by the settings page. Kept outside the mod, so reinstalling keeps them.
- Grail: `grail-softcore.dat` and `grail-hardcore.dat` in the active mod's save folder (`Saved Games\Diablo II Resurrected\mods\<mod>\`). Softcore and hardcore characters each share one grail per mod.

## Settings

All of them are on the grail's settings page (the gear icon), on five pages (General, Display, Loot, Misc tracking and Custom objectives, chosen in the category column), and take effect at once.

| Key | Default | Meaning |
| --- | --- | --- |
| `unique_names`, `set_item_names`, `runeword_names` | `false` | Unfound entries show their own name. Off: their base item's name, or "Unknown runeword", until found. |
| `set_names` | `false` | Every set's name shows. Off: "Unknown set" until one of its items is found. |
| `unique_art`, `set_item_art` | `false` | Unfound entries show their own picture. Off: their base item's picture until found. |
| `runeword_runes` | `false` | Unfound runewords show their runes. Off: blank stones until found. |
| `goal_uniques`, `goal_ethereal`, `goal_sets`, `goal_runewords` | `find` | `none`, `find` or `perfect`: the kinds the overview counts, and what each stats page's centre shows. |
| `language` | `game` | The language of Grail On!'s texts and item names: `game` (the same as the game) or `enUS`, `deDE`, `esES`, `esMX`, `frFR`, `itIT`, `jaJP`, `koKR`, `plPL`, `ptBR`, `ruRU`, `zhCN`, `zhTW`. |
| `button_x`, `button_y` | `3`, `954` | The grail button's place in the inventory, in the inventory panel's units. The settings page moves it 1 at a time (10 with Shift, 100 with Ctrl), and Reset puts it back. |
| `search_screen_x`, `search_screen_y`, `search_length` | `-220`, `984`, `480` | The search bar's place, in the same units as the grail window's own position (compact mode does not move it), and its length. |
| `middle_click` | `true` | A middle click on a grail item shows its tile. Off: middle clicks go to the game. |
| `objectives` | `true` | The Objectives menu and its stats. Off: hidden, the list is kept. |
| `objective` | two examples | One line per custom objective, written by the settings page. |
| `misc_tracked` | empty | The misc item types (their itemtypes.txt codes, comma separated) whose items are stored in the Misc menu (Items on the Misc tracking page). |
| `misc_checkbox` | empty | The misc item types whose tiles are ticked by a click, nothing stored (Checkbox on the Misc tracking page). |
| `compare` | `always` | The grail copy beside a hovered grail item while the grail is open: `none`, `shift` or `always`. |
| `perfect_frames`, `frame_animations` | `true`, `true` | The Perfect frame choice: None (`perfect_frames` off), Static (`frame_animations` off) or Animated. |
| `scroll_animations` | `true` | The Scrolling choice: Animated, or Instant (a row at a time). |
| `affix_variants` | `false` | Affix variants: each choice of an item with a choice roll (a skill, a class, a skill tab, an element...) gets its own tile. |
| `graphic_variants` | `false` | Graphic variants: each picture of an item that picks its picture (rings, amulets, charms without art of their own) gets its own tile. |
| `affix_variant_off`, `graphic_variant_off` | none | One line per item left out of affix / graphic variants (grail entry id), from the Variants lists. |
| `compact` | `false` | The Layout choice: Compact puts the window against the screen's left edge, with its menus on its right. |
| `swap_columns` | `false` | The Menu direction choice: Right to left puts the category icons in the left column and the menu icons in the right one. |
| `loot_uniques`, `loot_ethereal`, `loot_sets` | `all` | `all`, `stored` or `perfect` (`found` still read): ground items hidden once the grail stores them, or has them perfect. |
| `loot_unid_only` | `true` | Only unidentified ground items are hidden; identified ones always show. |
| `loot_unid_stats` | `false` | With Hide perfect: an item whose grail copy is not perfect only shows when it is an upgrade (every varying stat the same or better, at least one better). Read in single player and games you host; hidden in games you join. |
| `loot_list` | the 2 presets | One line per exclusion list, in order: preset (`none`, `valuable` or `interesting`), `1` once a preset's list was changed, then its name. |
| `loot_exclude_active` | none | The active exclusion lists, by number from 0, comma separated. |
| `loot_exclude` | none | One line per item the loot filter never hides, chosen in the Loot settings: list number, then grail entry id (`|eth` for the ethereal tile). |
| `loot_ambiguous` | `false` | Unidentified ground items are hidden by what they really are. Off: only when every unique or set item of their base would be hidden. |
| `loot_graphic` | `false` | With Graphic variants on, ground rings, amulets, jewels and charms are hidden by their own picture's tile. Off: only when every picture's tile would hide them. |

## Keybind

"Open/close the grail" in the game's Controls menu, under Grail On!. Unbound by default.

## Console

- `grailon`: open or close the grail.
- `grailon forget`: entries found but no longer stored go back to never found.
- `grailon rolls`: each stored copy's rolls against the best.

## Credits

Icons by Lorc, Delapouite and contributors, [game-icons.net](https://game-icons.net), CC BY 3.0 (credits embedded in the DLL).

## Fork notices

Wild Healer retains authorship of Grail On. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)
and [LICENSE](LICENSE) for the scope of MadMike's MIT-licensed additions; the
original upstream source is not relicensed by that file.

If you redistribute this plugin or a modified version, credit to **MadMike** in your README or release description is appreciated. This credit is optional under the MIT License and is not an additional license condition. MIT's copyright and license notice requirements still apply.
