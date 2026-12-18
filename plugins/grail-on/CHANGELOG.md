# Changelog

## Fork 1.0.1

- Keep other plugins' custom-page items out of Grail cleanup and storage.
- Verify the owned page before translating hosted coordinates or moving items.
- Refuse foreign item handles and remove the legacy cleanup outside the leased area.
- Add portable CMake Release builds, complete source exports and ownership regression coverage.


## Fork 1.0.0

- Loader 1.4.1 / ABI 5 compatibility, preview and shutdown fixes.
- Saved-item restoration and format-6 parsing repairs.
- Read-only live recipe/collection service for Runeword Tooltip.
- Original creator Wild Healer credited in plugin metadata.

See CHANGES.md for the full implementation summary.

Upstream history below predates the fork; current compatibility and installation are in README.md.

## Upstream 1.2.3

### New

* The loot filter's Hide found option is now called Hide stored.

### Fixed

* Unique and set items on another tier of their base (Exalted Items) stay on their tile and in the loot filter.

## Upstream 1.2.2

### New

* Filter graphic variants: an RP Breaking setting, off by default. With Graphic variants on, a ring, amulet, jewel or charm on the ground is hidden by its own picture's tile.
* Items reworked for the current ladder season only take copies with their new stats. Older copies cannot be stored, and stored ones go to Lost items.

### Fixed

* Stored runewords' tooltips were missing their runes and the runes' stats.
* With Graphic variants on, the loot filter only hid a ring or amulet when every one of its pictures' tiles was hidden.

## Upstream 1.2.1

### New

* Opening the grail while the stash is open no longer closes the stash, as with the cube. The grail closes with the stash.
* Items with more than 500 variants are not split into variant tiles. The variant lists show them in grey with their box disabled.
* A runeword base only goes in when it is dropped on the empty runeword tile it is meant for. Ctrl+click no longer places bases.

### Fixed

* Large mods with many variant items (D2R Reimagined) no longer freeze the game while the grail loads: only items whose variants are turned on get variant tiles.
* Runeword bases could not be dropped into their tile.
* A runeword could be taken for a base: Death went to the Call to Arms tile on Ctrl+click and could not be stored on its own page.
* Some stored runewords, like Kingslayer, showed their base's picture. They are repaired when the grail loads.
* Runes in 4 and 5 socket items are shown in the game's socket order.
* Stash Tab Dropdown's arrow showed in front of the grail.

## Upstream 1.2.0

### New

* Filter unidentified stats: a setting, off by default. With Hide perfect, an item whose grail copy is not perfect only shows when it is an upgrade: every varying stat the same or better, and at least one better (single player and games you host).
* Excluded items: lists of items the loot filter never hides, in the Loot settings. Each list can be switched on, renamed, moved, edited or deleted. Two presets come with it, Very valuable items and Most interesting items, and new lists start empty or from a preset. The editor finds items by name or base and groups set items by set. With Filter ambiguous bases off, a base shows when any of its items is excluded.
* Variants: a new section in the Grail settings. Affix variants gives a tile to each choice of an item with a choice roll (Ormus' Robes' skill, Wraithstep's skill tab, Opalvein's element...). Graphic variants gives a tile to each picture of an item that picks its picture (rings, amulets, charms). Both are off by default, found from the game's files (mods included), and each has a list to pick which items are split. Copies already stored go to their tile on their own. An item with several choice rolls (renewed sunders) gets a tile for each mix. Turned off, extra copies stay safe in the grail file, hidden. The lists show how many variants each item has.
* Lost items: a menu between Objectives and Config, with a red ring, shown only while some items are lost. Stored items that no tile can show anymore (the item was removed or changed by a mod, or a second copy of an item that has one tile) wait there and can be taken out like any stored item.
* Renewed sunder charms and the Uber Ancients' colossal jewels now have tiles: uniques the game marks not spawnable are in the grail when a treasure class or a cube recipe gives them.
* The Rainbow Facets are named by what tells them apart, like Rainbow Facet (Fire, Die), and jewel picture variants by their colour, like Rainbow Facet (Fire, Die, Red).
* Tile labels show the item name only; what tells variants apart (and the Rainbow Facets' element) is in the label's tooltip.
* The item lists' search boxes have a clear button.
* RP Breaking Settings: Filter unidentified stats and Filter ambiguous bases now have their own section in the Loot settings.

### Fixed

* Picture variants did not open their page on a middle click or when stored from another page, and lost their comparison after a swap.
* A Hellfire Torch could not be stored in the game it dropped in (item level 110, saved as 99): it went back to the inventory when the grail closed, and one stored that way could not be taken out.
* Searching in the variant lists stopped as soon as it started.
* Stored Annihilus, Hellfire Torch and other charms, rings or amulets with their own picture showed a plain charm or jewelry picture.

## Upstream 1.1.5

### New

* Only unidentified items: a Loot setting, on by default, so the loot filter only hides unidentified items.

### Fixed

* The game no longer crashes when grail buttons, slots or the scroll bar are clicked quickly: quick clicks make one view, and each view waits for the last one to finish loading.
* The grail keeps at most 8 closed views ready instead of 40, so it holds far fewer of the game's widgets.
* The plugin no longer writes copies of the game's art into the logs folder.
* Jewels show their own picture instead of a perfect diamond, and stored jewels and charms show the picture they have.
* Items with Enhanced Damage or Enhanced Defense rolls are counted as perfect as soon as they go in, and ones already stored are checked again, so the loot filter hides their copies.

## Upstream 1.1.4

### Fixed

* Some browsers and antivirus scanners flagged the download as a virus: the stash art is now built into the plugin's code instead of being unpacked with Windows' image tools, and the plugin no longer reads memory the way they distrust.

## Upstream 1.1.3

### New

* I Hate TOMLs lists Grail On! with an Open button that opens the grail on its settings.

### Fixed

* The game no longer crashes when the grail's scroll bar is dragged quickly.
* A ring or amulet just put in the grail shows its own picture at once instead of only after changing tabs.
* Stored items that no grail tile holds any more (a mod removed their entry, or an older version named it otherwise) come back to the inventory, else the personal stash, when the character comes in.

## Upstream 1.1.2

### Fixed

* An item that shares its identity with a stored item (a copy made with an item editor, such as an ethereal copy of a normal one) is no longer destroyed: it goes to the inventory and cannot be stored.
* Items taken out of the grail just before the game closed unexpectedly come back into the grail instead of being lost.

## Upstream 1.1.1

### Fixed

* Stored rings and amulets show their own picture in their tile again instead of the base's generic one.

## Upstream 1.1.0

### New

* The grail speaks every game language, using the game's own texts first so mods that add translations fit in.
* language setting: the same as the game, or any of the game's languages.
* button_x and button_y settings: move the grail button in the inventory, 1 step per click, 10 with Shift and 100 with Ctrl.
* Misc tracking settings: each misc item type can be off, Checkbox (a click ticks its tiles) or Items (its items are stored), with a category each in a new Misc menu.
* Misc has its own stats page and counts in the overview.
* The misc tracking settings show some of each type's items on hover.
* Misc types the grail already tracks (amulets, rings, charms, jewels) and items nobody collects (potions, quivers, keys, scrolls, tomes, quest items, body parts) are not offered.
* Custom objectives: add your own in the settings, then tick them in a new Objectives menu; each has an icon picked from a list, can be switched off and moved up or down.
* Objectives have their own stats page and count in the overview.
* objectives setting: hides the Objectives menu and keeps the list; the menu only shows when there is an objective.
* Two objectives are there to start with: Find the easter egg in Grail On! and Find a 3/20/20 small charm.
* A search bar under the window finds items by name; items that do not match are dimmed, and Enter or the arrows on the line under it go to the next match.
* search_screen_x, search_screen_y and search_length settings: place the search bar on the screen (compact mode does not move it) and change its length.
* Middle click an item to show it in Grail On!, even with the grail closed; with the grail closed its tooltip says so.
* middle_click setting: gives middle clicks back to the game.
* Joined TCP/IP games: items go in and out of the grail through the hosting player's Player Page Host (1.0.2 or later); there is no comparison with stored items that are not on screen.
* Runeword categories a mod adds to the game's tables get their own category.
* The settings are split into General, Display, Loot, Misc tracking and Custom objectives pages, picked with icons in the category column.
* Perfect frame, Menu direction, Layout and Scrolling choices replace the old check boxes.
* The grail takes only 3x5 cells of the custom page; every tile shows its stored copy as a picture.

### Fixed

* The game no longer crashes after scrolling the grail for a while.
* Mod item names with colour codes no longer show stray characters.
* Characters with non-Latin names (such as Chinese) now use their own grail, hardcore included.
* Game texts with gendered or plural forms no longer show their [ms] and [fp] tags.
* Misc categories are named after their items in every language, such as gems.
* Gems, runes and other simple items stay in their tile instead of going back to the inventory.
* A player who joined a TCP/IP game now sees their stored items in the grail.

## Upstream 1.0.4

### Fixed

* Runewords are found again with mods that give runewords their own keys in the Runes table, such as D2R Reimagined.
* A mod's own runewords show their name in the game's language.
* Two runewords a mod gives the same key each get their own tile.

## Upstream 1.0.3

### New

* swap_columns setting: the category icons go in the left column and the menu icons in the right one.

### Fixed

* With compact on, the menu icons are in the left column and the category icons in the right one, as with compact off.

## Upstream 1.0.2

### New

* Runewords for gloves, belts and boots, from mods that allow them, get their own categories in the Runewords menu. Runewords on any other item type go to an Other category.
* compact setting: the grail window sits against the screen's left edge, with its menus on its right.

### Fixed

* Runewords are still found when a mod changes the game's first runewords or their runes.
* Runewords a mod turns off are no longer listed.

## Upstream 1.0.1

### New

* Open/close the grail keybind in the game's Controls menu, unbound by default.

### Fixed

* The grail window no longer moves off screen with mods that move the game's left panel anchor.

## Upstream 1.0.0

### New

* A grail page inside the game, opened with the grail button on the inventory's left edge: every unique, set item and runeword has its own tile.
* Drop or Ctrl+click a grail item on the page and it goes straight to its tile. Only one copy of each item may be stored.
* Uniques sorted by item type, set items by set with class sets under their class, runewords by socket count. Ethereal uniques get their own tile.
* Stats pages: an overview and one page per kind, with what is found, stored and perfect.
* Perfect copies get a gold frame around their tile.
* compare setting: hovering a grail item while the grail is open shows its stored copy as the game's comparison, always or with Shift.
* Loot settings: hide uniques, ethereal uniques and set items on the ground once the grail has them, or has them perfect.
* Spoiler settings: unfound entries show their base item's name and picture until found.
* Goal settings: choose which kinds count, and whether finding or perfect is the goal.
* Lists, names and pictures come from the running game, so modded items are there.
* Shares the custom page with other plugins through Player Page Host.
* grailon forget console command: entries found but no longer stored go back to never found.
