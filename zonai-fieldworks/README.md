# Zonai Fieldworks v0.9.17

## Changes in v0.9.17

- New **TKMM downloads**, one for emulators and one for the Switch. Install them in TKMM like any
  other mod and let TKMM merge Fieldworks' game files with your other mods. They are the regular
  downloads without the `romfs/Fieldworks/Merge` folder.
- Fixed: installed through TKMM, Fieldworks' own merge of shared game files never worked. TKMM
  removes the game version from the names of files a mod adds itself, so Fieldworks could not find
  its merge data, and each shared file was loaded twice at start-up. Fieldworks now checks that all
  of its merge data is there before it starts, and leaves the game's file loads alone when any of it
  is missing. TKMM's own merge of Fieldworks' files was not affected.
- Switch download: the start-up log also records whether the Switch is docked and how much memory
  is in use while the game loads its files.
- The members are the same versions as in v0.9.16.
- Played on Citron at 1.2.1: the emulator TKMM download merged in TKMM with The Second Quest. The
  game starts, the Fieldworks page works and The Second Quest's title is on the main menu.
- Played on Citron at 1.2.1 and 1.4.3: the regular emulator download next to The Second Quest.
  Fieldworks' own merge ran, the game starts, the Fieldworks page works and The Second Quest's
  title is on the main menu.

## Changes in v0.9.16

- Fixed: with some cheats or merged patches enabled, the Fieldworks page never appeared on the
  ability wheel and every member stayed off. Fieldworks identifies the game version from six places
  in the game's code, and it required all six to be unchanged. A cheat that rewrites one of them
  (the "Jump Higher" / "Jump Boost" cheats do) made it treat the game as an unknown version. It now
  accepts up to two changed places, as long as only one game version fits.
- When a cheat or another mod has changed game code a member needs, Fieldworks shows two lines of
  yellow text at the top of the screen for about a minute after the game starts. The first line
  names the members affected and, when the changed place is one a known cheat rewrites, the likely
  cause. The second line says what was turned off. Only that part is turned off; a member that
  cannot start at all is gray on the Fieldworks page. The text is English only for now.
- The start-up log lists every changed place (`GAME_CODE_CHANGED` and `CODE_CONFLICT` lines).
- The members are the same versions as in v0.9.15.
- Played on Citron at 1.2.1 with a "Jump Higher" cheat enabled: the page appears, the notice shows
  and the cheat keeps working. Played without cheats at 1.2.1 and 1.4.3: no notice, the page
  appears and Zonai Hookshot works. Not played on a Switch. No cheat that turns off a whole member
  has been tried.

## Changes in v0.9.15

- Emulator and Switch downloads.
- Text follows the game's language. BotW Abilities' item names and captions, the Cryonis aim
  labels, the captions on the Fieldworks page, the Arrowbound emblem, Material Columns' sort-mode
  name, Bivouac's camp shop and Zonai Survey's notice now appear in the language the game shows its
  own text in. Before, BotW Abilities' items showed `MsgNotFound` in other languages and the rest
  was English. Member names on the Fieldworks page stay in English.
- Material Columns picks the game's text language, not the console's. The two differ when the game
  has no text in the console's language.
- The Cryonis aim labels now show inside Fieldworks, on 1.2.1 and 1.4.3.
- The Champion ability icons no longer show on the game-over screen. They come back after Continue.
- New member versions: Zonai Hookshot v0.12.7 (Arrowbound v0.2.7), Material Columns v0.1.7, BotW
  Abilities v0.4.9, Bivouac v0.27.1 and Zonai Survey v0.4.3. Their standalone releases have not
  been updated yet.
- Played on Citron at 1.2.1 and 1.4.3 in English, German, Japanese, Korean, Spanish and Brazilian
  Portuguese; the game-over change at 1.4.3. The v0.9.15 Switch download has not been played.

## Changes in v0.9.9

- **Switch download only.** The emulator download stays at v0.9.8.
- The Switch download now works with **The Second Quest** as well. When the copy of a shared game
  file the game loads is not Fieldworks' own, Fieldworks adds its content to it as it loads, as the
  emulator download has done since v0.9.8.
- When another mod's `main.npdm` is the one in effect and reserves more than Fieldworks' 8 MiB (The
  Second Quest's reserves 24 MiB), Fieldworks gives the game's memory pool the difference at start-up.
  Before, a larger `main.npdm` left the game short of memory on a Switch and it did not start.
- Fieldworks writes the first 64 KiB of its log to `ZonaiFieldworks/startup-log.txt` on the SD card each
  time the game starts. Attach it to a bug report.
- Played on a Switch at 1.2.1 and 1.4.3 with The Second Quest copied over it (its `main.npdm` in
  effect): starting, loading a save, the Fieldworks page and members, and fast travel.

## Changes in v0.9.8

- **Emulator download only.** The Switch download stays at v0.9.4.
- Works next to **The Second Quest**. Both mods replace the same nine game files whole (four actor
  tables, the save-flag list, the tag table, the English text archive, the interface sound bank and
  the resource-size table), and an emulator loads one copy of each. With both enabled the game
  stopped at a black loading screen. When the copy the game loads is not Fieldworks' own, Fieldworks
  now adds its rows, flags, tags, names, sounds and memory budgets to it as it loads. No patch and
  no load-order change is needed, and the other mod's files are not touched.
- Self Recall keeps its four large buffers at the end of the game's main memory pool, not in the
  module. The module is about 10 MiB, down from about 120 MiB. At 120 MiB a code mod in a later
  slot sat too far from the game for its hooks to work.
- When another mod's `main.npdm` is the one in effect and reserves more than Fieldworks' 8 MiB,
  Fieldworks takes the difference from memory the game leaves free, so the game's own pool keeps
  its usual size.
- Played on Citron at 1.2.1 and 1.4.3 with The Second Quest enabled, and at 1.2.1 without it.

## Changes in v0.9.4

- New **Switch** download. It holds the same eight members; Self Recall uses the storage setup of
  its own Switch release (the newest 10 seconds of history in memory, the rest on the SD card).
- Fixed: on a Switch at 1.4.3, eating or selecting an item from the pouch closed the game. BotW
  Abilities' Champion items read the 1.4.x item-select call with the wrong arguments.
- Fixed: Fleet Sync now ends the link when the driven vehicle unloads or is destroyed. Before, a
  long Self Recall away from linked vehicles could close the game on a Switch.
- Fixed (Switch download): Self Recall no longer stops right after it starts when a fused material
  has a part the game is not drawing at that moment (seen with a Silver Lynel Saber Horn).
- New member versions: BotW Abilities v0.4.4, Fleet Sync v0.3.2 and Self Recall v1.1.4.
- Played on a Switch at 1.2.1 and 1.4.3 with this release's test builds, and on Ryujinx 1.3.3 at
  1.2.1. See Known issues for what the final Switch build has not been played with.

## Changes in v0.9.3

- Runs on Tears of the Kingdom **1.4.3** as well as 1.2.1, wheel page included. Every member
  supports both versions now.
- New member versions: Zonai Hookshot v0.12.5, Fleet Sync v0.3.1, BotW Abilities v0.4.3 and
  Bivouac v0.27.0. Their own READMEs list what changed.
- A few extras are still off on 1.4.3: the Cryonis aim labels, the faster Champion recharge in
  Hyrule Castle, and Bivouac's backup trigger from the pouch. Everything else works the same on
  both versions.

Eight of my Tears of the Kingdom mods in one package, for emulators and the Switch. Each of them
normally needs its own executable slot, so running all eight leaves almost no room for other code
mods. Fieldworks puts them in a single slot (`subsdk6`) and adds a page to the ability wheel where
you switch each one on or off while you play.

The standalone releases are still the right choice if you only want one or two of them.

## What is in it

| Member | Version | What it does | Its own README |
|---|---|---|---|
| Phantom Foothold | v1.2.2 | Climb every surface with collision, ceilings included. | `../phantom-foothold/` |
| Zonai Hookshot (with Arrowbound) | v0.12.7 | Chain to any climbable wall, zip along it and land in the climb. | `../zonai-hookshot/` |
| Fleet Sync | v0.3.2 | Fly up to four identical vehicles from one Steering Stick. | `../fleet-sync/` |
| Material Columns | v0.1.7 | A materials quick-menu mode that groups materials into families. | `../material-columns/` |
| BotW Abilities | v0.4.9 | Stasis, Remote Bombs, Cryonis, Wolf Link and the four Champions' Blessings. | `../botw-abilities/` |
| Bivouac | v0.27.1 | Eat an ingredient while climbing to build a camp you can travel back to. | `../bivouac/` |
| Self Recall | v1.1.4 | Recall Link through his own movement history. | `../self-recall/` |
| Zonai Survey | v0.4.3 | Scan the landscape for collectibles with names and icons. | `../zonai-survey/` |

Every member keeps the controls and behaviour of its standalone release. Read its README for how
to use it. Zonai Hookshot, Material Columns, BotW Abilities, Bivouac and Zonai Survey are newer
here than their own folders; the differences are the v0.9.15 changes above. _(v0.9.16: the members
also report failed code checks to Fieldworks; their standalone folders do not have that yet.)_

Ultimate Ascend and Drive-by are patch-file mods. They are not part of Fieldworks and can be
installed next to it.

## Requirements

- Tears of the Kingdom **1.2.1** or **1.4.3**.
- Emulator download (v0.9.17): played on Citron (see Known issues).
- Switch download (v0.9.17): for a Switch running Atmosphere, and for Ryujinx/Ryubing. v0.9.16 with
  test logging was played on a Switch at 1.2.1, docked and handheld, with two other mods merged by
  TKMM; v0.9.9 was played on a Switch at 1.2.1 and 1.4.3 with The Second Quest.
- TKMM downloads (v0.9.17): for TKMM (Tears of the Kingdom Mod Manager). Pick the emulator or the
  Switch one to match where you play.
- Other game versions are untested. Material Columns, Self Recall and Zonai Survey support other
  versions on their own, but the Fieldworks wheel page is only available on 1.2.1 and 1.4.3.

## Install

**TKMM:** install the TKMM download that matches where you play (emulator or Switch) in TKMM, the
same way as any other mod, then merge. Disable the standalone copy of every member in TKMM (TKMM
gives each code mod its own slot, so slot conflicts do not apply there). Do not also install the
regular download by hand.

**Emulator (Citron and similar), without TKMM:**

1. Extract `Zonai Fieldworks/` into the emulator's mod folder for the game
   (`load/0100F2C0115B6000/`).
2. Disable the standalone copy of every member. Fieldworks contains them already, and two copies
   of one mod do not work together.
3. Disable any other mod that uses `subsdk6`.
4. The Second Quest can stay enabled. Nothing else needs to be installed for the two to work
   together.

**Switch:** copy the archive's `0100F2C0115B6000/` folder into `atmosphere/contents/` on the SD
card. Remove the standalone members and any other `subsdk6` mod from that title folder first. To
use The Second Quest as well, copy it over Fieldworks afterwards and let it replace files, its
`exefs/main.npdm` included. Its copies of the shared files have to be the ones on the card, and
Fieldworks makes up its larger memory reservation.

**Ryujinx/Ryubing:** put the contents of the Switch archive's `0100F2C0115B6000/` folder (`exefs/`
and `romfs/`) into a new folder under `mods/contents/0100f2c0115b6000/`, for example
`Zonai Fieldworks/`. Turn off the standalone members and any other `subsdk6` mod in Manage Mods.

The package carries its own resource-size tables (`ResourceSizeTable.Product.121.rsizetable.zs` for
1.2.1 and `ResourceSizeTable.Product.143.Nin_NX_NVN.rsizetable.zs` for 1.4.3). If another mod also
ships the table for your game version, only one of the two is loaded. Fieldworks adds its own
budgets when the other mod's table is the one loaded. When Fieldworks' table
is the one loaded, the other mod's budgets are lost; merge the tables with a mod manager or expect
missing items from that mod. The same holds for the other eight files listed under v0.9.8 and,
since v0.9.15, the text archive of every language.

## Switching members

- Every member starts **off**.
- Hold L to open the ability wheel and tap R to change page until you reach the Fieldworks page.
  Release on a member's icon to switch it. The caption shows the saved choice.
- Seven of the eight switch at once. A member that is switched off ends what it is doing and
  removes what it put in the world: a Stasis target is let go, Remote Bombs and Cryonis pillars are
  removed, Wolf Link leaves, and Bivouac's camps and their map markers disappear until Bivouac is
  switched on again.
- A member that is in the middle of something it cannot cut short (riding a linked Steering Stick,
  warping to a camp) switches off when that ends. The caption says so.
- Phantom Foothold changes terrain as the terrain loads, so its switch only applies to areas
  loaded afterwards: fast travel, enter a shrine or travel far enough. Its caption ends with
  "(newly loaded areas)".
- The choices are saved in `ZonaiFieldworks/settings.txt` on the SD card (the emulated SD card on
  an emulator), one `member-id=1` or `member-id=0` line per member. All save files share them.

## Known issues

- Cheats and patch-file mods that rewrite game code a member uses turn that part of the member
  off (see v0.9.16). If the Fieldworks page is missing, or the yellow notice appears, disable
  cheats one at a time to find the one responsible, and please report it with the start-up log.
  With three or more of the six version-check places changed, Fieldworks still cannot identify the
  game and stays off; the log then says `unknown game build`.
- The notice cannot be shown when Zonai Survey's text drawing cannot start, and a few checks that
  run after start-up (two, on 1.4.3) are only written to the log.
- After switching Zonai Hookshot off, the paraglider was invisible once during testing. It did not
  happen again and the cause is not known.
- Phantom Foothold cannot be switched for terrain that is already loaded (see above).
- On 1.4.3 the faster Champion recharge in Hyrule Castle and Bivouac's backup trigger from the
  pouch are off.
- Only 1.2.1 and 1.4.3 have been played.
- With The Second Quest, long sessions have not been tried, and fast travel only on a Switch.
- The Second Quest is the only other mod the shared-file change was tried with. If your emulator or
  mod manager loads Fieldworks' copy of a shared file and not the other mod's, the other mod still
  loses its changes to that file. Citron loads the copy from the folder whose name sorts first.
- In testing, the resource-size table loaded was the test setup's or The Second Quest's, and
  Fieldworks added its budgets to it; the tables in the download have not been the ones loaded.
- Fieldworks now adds its text to every language's text archive, not only English. Languages other
  than English have not been played with The Second Quest.
- The Switch download (v0.9.17) has not been played. v0.9.16 with test logging was played on a
  Switch at 1.2.1 with Magic of the Kingdom and Weapons of Legend Redux, and v0.9.9 with The Second
  Quest; neither on Ryujinx/Ryubing. Fleet Sync and Cryonis have not been checked on a Switch at 1.2.1.
- The TKMM downloads were tried with The Second Quest only, and only the emulator one, on Citron at
  1.2.1. When two mods change the same entry in a shared file, TKMM decides which change wins.
- With The Second Quest on Ryujinx/Ryubing, which copy of a shared file is loaded has not been checked.
- Ryujinx closed once during a shield surf with Daruk's Protection up. It did not happen again and
  the cause is not known.

## Building from source

This folder contains only Fieldworks' own code: the wheel page, the switches, the settings file,
the shared-file merge and the scripts that compose the game files. It is **not** a complete project and comes with no
guarantee that it builds or works as-is.

- Fieldworks compiles every member from that member's source. The member folders in this
  repository are the standalone releases. Zonai Survey's folder (v0.4.2) predates the switch
  callbacks that Fieldworks calls (the entry points added to members for live switching), so this
  folder does not build against it as published.
- The build option `FIELDWORKS_TARGET` is `emulator` (default) or `switch`. `switch` builds Self
  Recall with its `switch-compressed` storage profile and 10 seconds of SD-card history; the other
  members are the same in both downloads. `emulator` also sets Self Recall's
  `SELF_RECALL_ARENA_TAIL` option (its buffers at the end of the game's memory pool); `switch` sets
  `SELF_RECALL_POOL_GROWTH` (the buffers stay in the module and only the larger reservation is made
  up) and writes the start-up log (`src/fieldworks/StartupReport.cpp`). That Self Recall code is
  newer than the published Self Recall folder (v1.1.4).
- `src/fieldworks/SharedFiles.cpp` and `src/pure/merge/` add Fieldworks' content to a shared game
  file as the game loads it. `scripts/merge_deltas.py` writes the additions (the archive's
  `romfs/Fieldworks/Merge/`) from the composed files and a clean game dump. `scripts/merge_check.py`
  checks the merge on real files with `tests/merge_tool.cpp`.
- Toolchain: devkitPro devkitA64.
- Framework: [exlaunch](https://github.com/shadowninja108/exlaunch) (GPL-2.0, not included).
  Use exlaunch's own `source/program/{setting,loggers,version,offsets}.hpp`. In `setting.hpp` set
  `EXL_MODULE_NAME "zonai-fieldworks"`, keep `EXL_USE_FAKEHEAP`, and use `HeapSize 0x80000`,
  `JitSize 0x20000`, `InlinePoolSize 0x4000`, `LogBufferSize 1024`.
- Program ID `0100F2C0115B6000`, module `subsdk6`.
- `src/pure/FieldworksText.hpp` holds the Fieldworks page's captions in every game language. It is
  generated from the mod's text table; the language rule it uses is `totk/text/Language.hpp` in
  `../runtime-support/`.
- `src/fieldworks/generated/ClimbPatches.hpp` is Phantom Foothold's climbing patch as a table,
  written by `scripts/climb_patches.py`.
- `scripts/compose_romfs.py` builds the package's game files from the members' release packages
  and merges the four files that both Bivouac and BotW Abilities replace. It depends on private
  build tooling and on a clean game dump, and is published for reference.
- The `romfs/` files are edited game data and are not part of this source folder. They are only
  in the release archive.

## Tests

`tests/run_host_tests.ps1` builds and runs the host tests for the settings file, the wheel
captions and the shared-file merge. It needs CMake, Ninja and a C++23 compiler (`g++` by default, or set `CXX`) on `PATH`.
Each member has its own host tests in its own folder.

## A note on the code

Is this partially vibe coded? Yes. It's a mod so I don't hold myself to the same standards as I do
with my professional work. If that bothers you, I apologize sincerely. But note that the license is
highly permissive (MIT) and I hope this adds to the community.

## Credits

- exlaunch by shadowninja108 and contributors.
- devkitPro.
- See each member's README for its own credits.

## License

MIT - see `LICENSE` at the repository root. `NOTICE.txt` describes the exlaunch dependency and
the game files in the release archive.
