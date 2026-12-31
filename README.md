# Kerosene v0.15.6-alpha

<p align="center">
  <img src="https://github.com/user-attachments/assets/eb4a60bf-39e7-4843-a749-6da4acd803c0" alt="Kerosene.gg" width="55%">
</p>

<p align="center">
  <img src="https://github.com/user-attachments/assets/aadce566-5bf6-4934-87b0-90f92bcfca14" alt="Kerosene menu: Main Menu, Search All, Favorites, Give Weapons and Item Spawner" width="100%">
</p>

<p align="center">
  <a href="https://www.youtube.com/watch?v=_8GTZNQ_laI"><b>▶ Watch the showcase</b></a>
</p>

<p align="center">A free, open-source story-mode menu for <b>GTA VI</b>, built on <b>ViceHook</b>.</p>

<p align="center">
  <b><a href="https://kerosene.gg/download/">Download</a></b> · <a href="https://kerosene.gg">kerosene.gg</a> · <a href="https://kerosene.gg/docs/">Docs</a> · <b>Source:</b> <a href="https://github.com/ACDevkit/Kerosene">GitHub</a> (mirror: <a href="https://git.kerosene.gg/ACDevKit/Kerosene">git.kerosene.gg</a>)
</p>

<p align="center">
  <b>Community:</b> <a href="https://discord.gg/sDN7XhsYy7">Discord</a> · <a href="https://fluxer.gg/FzUNNmdM">Fluxer</a> · <a href="https://www.youtube.com/@GetKerosene">YouTube</a> · <a href="https://x.com/KEROSENEGG">X</a>
</p>

## Which download

Kerosene runs on GTA VI 1.0.2.1 (the Xbox Series build). Pick the zip for the emulator you play on:

| You play on | Download |
|---|---|
| **larp** and its forks (GIMZZY's build, larp-amd, larp-more-better, Nerr, MiniXS, LarpCity, bandaid), **Vodka**, **Vodka Continued**, **Tequila**, **vodka-rdna**, **SHADDER** | `Kerosene-<version>-larp.zip` from [kerosene.gg/download](https://kerosene.gg/download/) |
| **VIctory**, **foxhound**, **Ocean Drive**, **darner** | [`Kerosene-<version>-victory-darner.zip`](https://kerosene.gg/download/victory-darner) |
| **DarlingLucia**, **VIctory Bogdy**, **Coroq**, **Suspect**, **Leila**, **clancy-larp**, **Mandy**, **vcrr**, **Kestrel Next**, **ReVIve** | Either one |

Not sure? Download either one and run `install.bat`: it finds your game and tells you if it's the wrong zip.

## New in 0.15.6

- **Mod Shop Anywhere opens on Tequila 1.0**, by [vulcan-raven](https://github.com/vulcan-raven) ([#646](https://github.com/ACDevkit/Kerosene/pull/646); [#638](https://github.com/ACDevkit/Kerosene/issues/638), reported by [jonaaa20](https://github.com/jonaaa20))
- **No more "Kerosene was just reloaded" every time** you open an Anywhere menu ([#637](https://github.com/ACDevkit/Kerosene/issues/637), reported by [tw1st31337](https://github.com/tw1st31337))
- **No more big FPS drop** when Mod Shop Anywhere opens: it loads at your frame rate now, in about 2 seconds. Barber, Nails, Tattoo and Clothes Anywhere do the same
- **The weather you pick stays:** it no longer changes back by itself on Coroq, Vodka Continued and other launchers with a weather fix of their own, and Keep This Weather puts a changed one back at once ([#644](https://github.com/ACDevkit/Kerosene/issues/644), reported by [IAmZT90](https://github.com/IAmZT90))
- **Training locks** no longer wear out your health and stamina ([#617](https://github.com/ACDevkit/Kerosene/issues/617), found by [RadicalInquisitor](https://github.com/RadicalInquisitor))
- **KERO Radio with VISE** should no longer crash the game, by [Ruslik31](https://github.com/Ruslik31) ([#616](https://github.com/ACDevkit/Kerosene/pull/616); [#614](https://github.com/ACDevkit/Kerosene/issues/614))
- **Make It My Personal Vehicle** no longer makes the car disappear, by [fraustiz](https://github.com/fraustiz) ([#419](https://github.com/ACDevkit/Kerosene/pull/419))
- **Searches** find every Turkish i and accented capitals, by [3150214587](https://github.com/3150214587) ([#610](https://github.com/ACDevkit/Kerosene/pull/610); [#542](https://github.com/ACDevkit/Kerosene/issues/542), reported by [bugycugy](https://github.com/bugycugy))
- **No more false virus alarm** over `install.bat`: VirusTotal finds nothing in it or in `update.bat` (0 of 62)
- **ViceHook 0.38.1** in both zips, with [one crash fix](https://github.com/0x000NULL/vicehook/releases/tag/v0.38.1): the game could close when you loaded a save after a failed spawn

Older versions: the [changelog](CHANGELOG.md), or [kerosene.gg/changelog](https://kerosene.gg/changelog/).

## Install and update

**New: the [Kerosene Installer](https://github.com/ACDevkit/Kerosene-Installer/releases/latest)**, an app that installs and updates Kerosene for you.
LARP More Better 0.9, Coroq, Suspect, Leila, SHADDER Native, clancy-larp, Mandy, vcrr, Kestrel Next and ReVIve need its version 2.0.0 or newer. With the zip:

1. Download the zip for your emulator (above) and extract it anywhere, such as Downloads.
2. Double-click **`install.bat`**. Press **1** to let it find your game, or **2** and drag in your emulator's `.exe`
   (`vodka.exe`, `larp.exe`, `victory.exe`, `darner.exe`, `Shadder.exe`...). It backs up anything it replaces and
   needs no admin rights.
3. Start the game and press the menu key:

| Emulator | Menu key |
|---|---|
| larp and its forks, Vodka, Vodka Continued, Tequila, vodka-rdna, SHADDER | **F4** |
| Nerr | **F11** on Nerr 7, **F5** on older ones |
| darner | **F6** |
| VIctory, foxhound, Ocean Drive, Coroq | **F7** |
| Suspect | **F6** with Suspect Native, **F4** with Suspect Classic |
| Leila | **F3** |
| clancy-larp, vcrr, Kestrel Next, ReVIve | **F4** (clancy-larp's native version: **F6**) |
| Mandy | **F2** |
| DarlingLucia | **F9** |
| Any emulator, on a pad | **RB + d-pad left** (R1 + left) |

**To update:** close the game and double-click **`update.bat`** in your `Kerosene` folder. Your settings, saved
outfits, vehicles and weapons are kept.

**On Linux** (Wine, Proton, Steam Deck): use the same zips and run **`bash install.sh`**, and later
**`bash update.sh`**.

Installing by hand, which `.exe` to drag in, and troubleshooting: the [install docs](https://kerosene.gg/docs/#install),
or `INSTALL.txt` in the zip ([release/INSTALL.txt](release/INSTALL.txt); larp and its forks:
[release/INSTALL-larp.txt](release/INSTALL-larp.txt)). Keep only **one** copy of Kerosene in your mods folder.

## Features

- **Player:** God Mode, health regeneration, armour, consumables, Never Hungry, No Ragdoll, No Vehicle Ejection, Run Speed up to 5x,
  Sprint Indoors, Super Jump with Explosive Landing, Unlimited Focus, Clean Up, invisibility, wanted level (up to 6 stars, with a
  lock), Heat, Criminal Profile, Training Levels, Relationship, Swap Character, Noclip, First Person, cash and BuckMe
- **Model Changer:** become any of 2,540 peds, 304 animals among them (with controls to attack, jump, call and fly);
  Wear Their Look, Play as or Copy the Nearest NPC, Saved NPCs, Saved Character Looks, Restore Character
- **Wardrobe:** the game's whole 6,311-piece catalog for Jason, Lucia and any ped, plus 10,001 NPC pieces (police, SWAT
  and military gear, novelty masks, animal costumes); outfits saved 1:1, changes kept in your save, Add All to
  Wardrobe, Character Looks, Take Off Everything, Body Layers, Body Shape (EXP) with Body Presets, Clothes Only outfits, Always Shoeless, and the game's own
  Wardrobe, Clothes, Barber, Nails and Tattoo menus anywhere (EXP)
- **Weapons:** all 130 weapons and their 130 unique variants, with pictures; Customize Weapons (every part, finish,
  colour and camo, with stats and the game's own builds); Saved Weapons and Loadouts (200 each, saved 1:1); No Spread
  and No Recoil, infinite ammo, Aim Assist, explosive and incendiary rounds, one-hit kills
- **Vehicles:** all 327 models by their real names, each with its picture from the game, every version and preset
  (police, taxi, lifeguard...); a Mod Shop with every slot, part and rim style; Wheels & Tires, Saved Vehicles (up to
  200), Brake Power, repair and performance, Always Clean, custom paint, nitrous, Police Siren, KERO Radio, Auto Drive, Handling Tuner, your own license plate, Surface Grip, Vehicle Jump, fuel
  and keys, Mod Shop Anywhere (EXP) and Make It My Personal Vehicle (EXP). **Drivetrain & Sound:** manual gearbox and clutch, launch control, traction and stability control, exhaust
  pops and burble, and a tachometer
- **Spawner:** vehicles, peds and bodyguards who follow and fight for you, and Heal Bodyguards; Spawn by Hash for anything the game has, by
  hash or name; the Item Spawner's 1,627 items (STAKS cards, treasures, magazines, books, valuables, story items)
- **Teleport:** to the waypoint or 1,414 named places, saved spots, coordinates, and undo; always lands on the ground
- **World:** time and every weather, Match PC Clock, Faster Clock and Random Weather (EXP), falling snow (EXP), Fix Game Weather, No Restricted Areas (EXP), Clear Area, Reveal
  Map, Open Nearest Vault, traffic and ped density, riots, gravity
- **Mission:** Auto-Skip When You Fail, Skip Cutscenes, Pause Mission Timers (EXP), Force Mission Fail (EXP)
- **Director tools:** screenshots, freecam, Ghost Observer, Clean Recording Mode, slow motion, speedometer, ESP and minimap blips,
  1,424 animations, NPC Inspector
- **Spooner:** place, drag, rotate, freeze and attach objects, vehicles and peds from a free camera, with a searchable
  browser of about 4,800 objects and every vehicle and ped; works on a controller too
- **Sandbox:** 24 toys, from Tornado, Black Hole and Vehicle Gun to Super Punch, Telekinesis, Meteor Shower and Zombie
  Mode
- **Menu:** Search All (type to find anything in the menu), Favorites, Remember Options, Key Bindings, hotkeys on
  keyboard or pad, 11 languages, themes, addons, the Workshop, Export Diagnostic Log, and Reset Kerosene

Every feature and its status: [docs/FEATURES.md](docs/FEATURES.md) and [kerosene.gg](https://kerosene.gg/#status).
No badge means checked in game; **EXP** means built on game functions not yet confirmed in game (Settings >
Experimental Options can lock them); **N/A** means the game has no function for it yet in 1.0.2.1. *Settings > Advanced
> Diagnostics* checks them live.

## Languages

English, 简体中文, 한국어, Français, Deutsch, Italiano, Polski, Español (Latinoamérica), Português (Brasil), Русский and
Türkçe. Choose one in **Settings > Language**, then reload the plugins. Newer texts still show in English: about 200 in Chinese, Korean and Turkish, about 1,250 in the others.
Item, weapon, vehicle and clothing names are the game's own in each language where Kerosene has them; people's and
places' names stay in English. To translate or fix a translation: [docs/TRANSLATING.md](docs/TRANSLATING.md).

## Controls

| | Keyboard | Pad (Xbox / PlayStation) |
|---|---|---|
| Open / close | your emulator's key (see Install)* | RB + d-pad left (R1 + left)* |
| Move / change a value | Arrows (or Num 8 2 4 6) | d-pad |
| Select / back | Enter (Num 5) / Backspace or - (Num 0) | A / B (cross / circle) |
| Search All / Favorites | / on any page / = on any row (Shift+= for the page) | Main Menu > Search All / Favorites |
| Noclip and freecam | WASD; Space or E up, Ctrl or Q down; Shift fast, Alt slow; in Noclip . is faster and , slower | sticks and triggers |
| Take Screenshot | none until you pick one in Settings > Hotkeys | the same |
| Hotkeys and Key Bindings | keys you choose* | one or two buttons you choose* |

\* Change them in **Settings > Hotkeys** (addons' own: **Settings > Hotkeys > Addon Hotkeys**). The default keys avoid
your emulator's own. The full list, and the Spooner's controls: the [hotkey docs](https://kerosene.gg/docs/#hotkeys).
Xbox, PlayStation and Switch Pro pads work over USB or Bluetooth with nothing extra to install, and WASD still drives
while the menu is open.

## Workshop, themes and addons

- **Workshop:** Main Menu > Workshop installs and updates themes and addons from
  [kerosene.gg/workshop](https://kerosene.gg/workshop/). Every file is checked against a list kerosene.gg signs, and
  your addon settings survive updates. To publish something there: [docs/WORKSHOP.md](docs/WORKSHOP.md).
- **Themes:** pick one in Settings > Appearance > Theme, make your own in the Theme Studio, or write a `.ini` by hand
  (the [themes guide](https://kerosene.gg/docs/themes/), also `Kerosene\themes\README.txt`).
- **Addons:** plugins that add pages, spawn things, draw on screen and have hotkeys. Put the addon's `.asi` next to
  `Kerosene.asi`, or install it from the Workshop; only install addons you trust. Making one takes one C header and two
  functions. **Addons > Addon Details** shows what each one is changing. Since 0.15.0 what an addon changed
  through Kerosene goes back when it stops; what it spawned, and plates it set, stay. For makers: the [addons guide](https://kerosene.gg/docs/addons/), [docs/ADDONS.md](docs/ADDONS.md) and `examples\`, where **[Street Race](examples/street-race/README.md)** is a whole game made with addon API 1.4
  (addon API by [NaVAWU](https://github.com/NaVAWU), #30; spawning by [Kyuhl](https://github.com/Kyuhl), #102).

## Building from source

Install Visual Studio 2022 or newer (or the Build Tools) with **Desktop development with C++**, then double-click
`build.bat`: it writes `build\Kerosene.asi` (the ViceHook SDK is in `sdk\vicehook`). `release.bat` makes the two zips
and their SHA-256 list in `dist\`. On Linux or macOS, `make` builds the same `Kerosene.asi` with clang-cl and
[xwin](https://github.com/Jake-Shadle/xwin) (saucecode's #118). The first build downloads the pinned SafetyHook 0.7.0
source zip that Drivetrain & Sound uses (hash-checked; put it in `build\` to build offline). The code layout and research
notes: [docs/DEVELOPING.md](docs/DEVELOPING.md).

## Credits

- [ViceHook](https://github.com/0x000NULL/vicehook) (MIT): the script hook Kerosene runs on (the zips include it).
- ScriptHook VI's GTA VI NativeDB (CC BY 4.0): native names. ViceViewerVI / OpenVI-CE name list (MIT): model names.
  [vicerpf](https://github.com/0x000NULL/vicerpf) by Ethan Aldrich (MIT): the archive tool behind the data scripts.
- [bcpack-rs](https://github.com/Ahmet-Dedeler/bcpack-rs) by Ahmet Dedeler (MIT OR Apache-2.0): the reader of the
  game's picture store behind Vehicle Pictures (`src/ttpf.cpp` is a C++ port), with Microsoft's
  [silicon-rans](https://github.com/microsoft/silicon-rans) (MIT) rANS tables.
- [GTA VI Landmarks Data](https://map.gtadb.org) (CC BY 4.0) by gtadb.org and contributors: the positions in
  `locations.txt` (reformatted, with regions and categories added).
- [SafetyHook](https://github.com/cursey/safetyhook) by cursey (BSL-1.0), with
  [Zydis](https://github.com/zyantific/zydis) and [Zycore](https://github.com/zyantific/zycore-c) (MIT): Drivetrain &
  Sound's game callbacks.
- [VIper Manual Transmission](https://github.com/viper-mods/mod-manual-transmission) by viper-community
  (GPL-3.0-or-later): the research Drivetrain & Sound's gearbox, clutch, truck equipment and exhaust build on (none of
  its code is in Kerosene); it credits bobinson for the request, tuning and playtesting.
- Everyone who sent code, research, translations and reports: **[docs/CREDITS.md](docs/CREDITS.md)**. Thank you.

`release\THIRD-PARTY.txt` has the details and licences. Kerosene is not affiliated with Rockstar Games or Take-Two. It
is for story mode only and never touches online play. This repository contains no game archives
or executables. The names and IDs of items, weapons, vehicles, people and clothing were read from the game; the scripts
in `tools/` read your own copy.

## Licence

Kerosene is MIT-licensed (`LICENSE`), copyright (c) 2026 ACDevkit and the Kerosene contributors. The official source is
[github.com/ACDevkit/Kerosene](https://github.com/ACDevkit/Kerosene) (mirrored at
[git.kerosene.gg/ACDevKit/Kerosene](https://git.kerosene.gg/ACDevKit/Kerosene)), and the official site is
[kerosene.gg](https://kerosene.gg). Forks and rebuilds are welcome under the MIT terms: keep the copyright and
permission notice in `LICENSE`, and keep the third-party credits above and in `release\THIRD-PARTY.txt`, which carry
their own terms (the NativeDB and the landmarks data need attribution under CC BY 4.0). Third-party parts keep their own
licences.
