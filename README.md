# Command & Conquer 3 native conversion (experimental)

Tools that translate a copy of Command & Conquer 3: Tiberium Wars, or of its expansion Kane's Wrath, that you own from 32-bit x86 to ARM64 code, on your own computer. The goal is to run both games on macOS, iOS and Android without an x86 emulator. The method is the one of the Red Alert 3 conversion this project was copied from: static recompilation of the game program, a runtime that provides the Windows and Direct3D 9 functions it calls, and a launcher that builds and installs the result.

**Both games play skirmish matches on a Mac. Kane's Wrath also reaches a skirmish on an iPad and in an Android emulator.** Long matches, most missions and real Android phones are untested. See the status table.

## Rules

- You must supply your own legally purchased copy. Nothing here downloads the game.
- This repository contains no game code, art, sound or text. Do not submit any.
- Translated output is derived from your game files. Keep it to yourself; never share or upload it.
- Cracked copies are not supported, and this project does not remove copy protection.

This is an unofficial project, not affiliated with or endorsed by Electronic Arts.

## Versions

Only these programs from the Steam versions are supported:

| Game | Program | Why this patch |
|---|---|---|
| Tiberium Wars | `RetailExe/1.9/cnc3game.dat` | Older patches carry SecuROM; 1.10 checks ownership through Steam |
| Kane's Wrath | `RetailExe/1.2/cnc3ep1.dat` | Older patches carry SecuROM; 1.3 checks ownership through Steam |

Neither check is implemented or bypassed: the supported patches simply do not have them. Both games also need `d3dx9_29.dll`, a Microsoft library from the DirectX files that Steam installs (`Feb2006_d3dx9_29_x86.cab`).

## Status

Tested on an Apple silicon Mac, an iPad mini (6th generation) and the Android 14 emulator.

| Stage | State |
|---|---|
| Translate the games | Kane's Wrath: 49,252 functions; Tiberium Wars: 50,915; 99.99% fully translated |
| Play on macOS | Both games: first start and profile, menus, skirmish at Low and UltraHigh detail at the game's 30 frames per second, building, saving and loading (Tiberium Wars), the score screen. Kane's Wrath: Global Conquest map, films, briefing and the start of the first campaign mission |
| Graphics | Direct3D 9 on Metal (Mac, iOS) and OpenGL ES 3 (Android), shader models 1.1 to 3.0 |
| Sound | Plays through Core Audio; checked by recording on the Mac only |
| Touch | Pan, zoom and turn the camera; enlarged battle panels on phones; the keyboard opens and closes with the game's text boxes |
| Play on iOS | Kane's Wrath on an iPad mini: menus, a new profile, the skirmish lobby and a match at 30 frames per second, with buildings and units drawn. Tiberium Wars is installed there but not yet started |
| Play on Android | Kane's Wrath in the emulator: profile, menus, a skirmish with everything drawn, selecting and building by touch. Not tried on a real phone. Tiberium Wars builds but has not run |
| Network | Offline only |
| Command and Conquer 3 Launcher | Its script built, signed and installed Kane's Wrath for an iPad and both games for an iPhone, with the game files and iCloud saves, and installed Kane's Wrath on a Mac. The app builds and opens and its tests pass; its window has not been clicked through |

## Command and Conquer 3 Launcher

A Mac app that builds either game, or both, from your own copy and installs it on an iPhone, iPad, Android device or this Mac.

    scripts/build-launcher.sh <output folder>

Choose Tiberium Wars, Kane's Wrath or both, then your game folder (a Steam library or the drive it is on is enough) and a target. Each game is an app of its own. Everything the launcher does is in `scripts/cnc3.sh`, which also works from a terminal; run it without arguments for help. `scripts/cnc3.sh list` prints the game files a device needs: the archives named by the patch's list (`CNC3_english_1.9.SkuDef` or `CNC3EP1_english_1.2.SkuDef`) and the lists it refers to. Set `CNC3_FILMS=0` to leave the films out.

**Saved games** can sync between iPhone, iPad and Mac through iCloud, as in the Red Alert 3 conversion: it needs a paid Apple developer account, and each game keeps its saves in a folder of its own in the container. A skirmish saved on a Mac reached an iPad within a minute, for a profile with the same name on both.

## Build and run on a Mac by hand

    scripts/build-mac.sh <your program> <your d3dx9_29.dll> <work folder outside this repository>
    scripts/run-mac.sh <work folder> <your program> <your game folder> <your d3dx9_29.dll>

Your game folder is only read. Saves go to `~/Library/Application Support`, or to `CNC3_SAVE_DIR` if you set it. Other settings: `CNC3_SCREEN=full`, `window` or a size such as `1664x768`; `CNC3_ARGS` for the game's own options; `SOUND_MUTE=1`; `SOUND_DUMP=file`; `TRACE=1` lists the Windows calls the game makes; `CONTROL=file` carries out test commands appended to a file (see `recomp/runtime/control.c`).

## Build for iPhone and iPad by hand

Run `scripts/translate.sh` first, then:

    scripts/build-ios.sh <work folder>
    CNC3_TITLE=tiberium|kane BUNDLE_ID=<app identifier> IDENTITY=<signing certificate> PROFILE=<.mobileprovision file> scripts/link-ios.sh <work folder>

`scripts/cnc3.sh copy ios <device>` copies the game files. The game starts at a size with the screen's shape, 768 lines high; its options offer larger sizes of the same shape, up to the screen's own pixels. The Mac offers the same when it plays full screen; Android has the one size. The touch controls are those of the Red Alert 3 conversion. On a phone the battle panels are enlarged: the radar map stays in the top left corner, the build grid and the selected unit's panel fill the right side, and the bar of orders stays in the bottom left. On a tablet the panels stay where the game puts them.

The camera, panel and text-box code uses addresses inside each game program, listed in `recomp/runtime/game.c`.

## Build for Android by hand

    scripts/translate.sh <your program> <your d3dx9_29.dll> <work folder>
    scripts/build-android.sh <work folder>
    CNC3_TITLE=tiberium|kane scripts/link-android.sh <work folder>

Set `ANDROID_HOME`, `ANDROID_NDK_HOME` and `JAVA_HOME`. The app needs Android 10 and a 64-bit ARM device. Text is drawn by Android's own text engine (`recomp/android/Fonts.java`), with the game's RussellSquare font.

**Save an .ipa.** **More > Build and Save IPA…** builds the app and saves it as an `.ipa` file in a folder you choose, with no device connected. It is signed
for the devices registered with your Apple team and does not hold your game files, so copy those to the device as well.
Keep it to yourself: it holds code made from your copy of the game.

**Keep it from expiring.** An app you build yourself stops opening when its signing profile or certificate runs out, after a year with a
paid Apple developer account. Install [Renewal](https://github.com/Sausagerolls/renewal), a free tool for the Mac, and leave
**Keep it from expiring with Renewal** on. It gets a copy of the app and installs it again in time.
If its library is on a server, it also keeps your game files there, and can install both again.

## Related projects

- [Generals Launcher](https://github.com/Sausagerolls/generals-launcher): Command & Conquer Generals and Zero Hour on iPhone, iPad, Android and Mac
- [Red Alert 3 Native](https://github.com/Sausagerolls/red-alert-3-native): Red Alert 3 and Uprising on iPhone, iPad, Android and Mac
- [Dawn of War Native](https://github.com/Sausagerolls/dawn-of-war-native): Dawn of War, Winter Assault, Dark Crusade and Soulstorm on iPhone, iPad and Mac
- [BFME2 Mobile](https://github.com/Sausagerolls/bfme2-mobile): The Battle for Middle-earth II and The Rise of the Witch-king on phones and tablets
- [Renewal](https://github.com/Sausagerolls/renewal): keeps the iPhone and iPad apps you built yourself from expiring

## Known gaps

- In an earlier iPad test, objects were missing and the app stopped after a few minutes. The cause was not found and the problem did not come back; the log now reports memory left and textures that could not be made.
- Starting takes 30 to 45 seconds on a Mac, with one core busy.
- x87 values are held as 64-bit doubles, not 80-bit. This can change results and desynchronise multiplayer or replays.
- Many indirect jumps are resolved while the game runs. A target the mapper missed stops the program with its address.

## Licence

GPL v3, see [LICENSE](LICENSE). It covers this project's own code, not the games or anything made from them.
