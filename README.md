![](header.png?raw=true)

# Sonic 1 Forever for iPhone and the web

A WebAssembly build of [Team Forever](https://github.com/TeamForeverDev/Sonic1Forever)'s
**Sonic 1 Forever 1.5.2** engine. Add it to your iPhone's home screen and it runs fullscreen like an app, and keeps working offline after
the first launch. It also runs in any modern desktop browser.

**Play: https://noahnininger.github.io/s1f-web/**

Looking for Sonic 2? **Sonic 2 Absolute** has its own repo and site:
[NoahNininger/s2a-web](https://github.com/NoahNininger/s2a-web), playable at https://noahnininger.github.io/s2a-web/.

> **You need your own game files.** This repository and the website contain only the engine and a
> launcher page. No SEGA or Team Forever game data is included or hosted. You load a copy you own
> once, and it stays in your device's local storage.

## Install on iPhone

Requires iOS 16.4 or newer.

1. **Get the game files onto your phone.** Use the `Data` and `Scripts` folders and `settings.ini` from
   a Sonic 1 Forever 1.5.2 install. A `Data.rsdk` file from Sonic 1 (2013) also works. In the Files app,
   long-press the folder and choose **Compress** to make a `.zip`. Extra files such as `.exe`, `.apk` and
   `.AppImage` are skipped automatically.
2. In **Safari**, open https://noahnininger.github.io/s1f-web/.
3. Tap **Share → Add to Home Screen**, then open the game from the new icon. Use the icon rather than
   the Safari tab: it runs fullscreen and its storage is kept.
4. Tap **Choose files…**, pick the `.zip`, then tap **Start**. Play in landscape.

Saves are kept on the device. To start over or swap files, use **Manage game files** on the start screen.

## Controls

- **iPhone/iPad:** the game's own on-screen D-pad and buttons.
- **Desktop:** keyboard (arrow keys, A/S/D, Enter) or a game controller.

## What's different from the PC release

The 1.5.x engine is not open source, so this port is built on the public
[TeamForever-v4-1.3](https://github.com/ElspethThePict/TeamForever-v4-1.3) engine. It adds the script features
that 1.5.2 needs, reconstructed from how the 1.5.2 scripts use them (see
[`RSDKv4/ScriptForever.cpp`](RSDKv4/ScriptForever.cpp)). Behaviour may differ from the official release in places.

Known gaps:
- Videos are skipped.
- 2P VS networking is unavailable.
- Discord status does nothing.
- Only one input player is supported.

## Building

The build runs on Linux or macOS with [Emscripten](https://emscripten.org). No Mac or Xcode is needed for the iPhone version.

```bash
git clone https://github.com/emscripten-core/emsdk.git ~/emsdk && ~/emsdk/emsdk install latest && ~/emsdk/emsdk activate latest
git submodule update --init dependencies/all/stb-image dependencies/all/tinyxml2 dependencies/all/theoraplay
web/build.sh      # builds the site into web/dist/
web/deploy.sh     # publishes web/dist/ to the gh-pages branch (GitHub Pages)
```

`web/tools/scriptcheck.sh <game folder>` compiles every stage's scripts and lists any the engine can't
handle. See [`web/README.md`](web/README.md) for how the web build works.

For the original build instructions (Windows, Linux, Mac, Android, Switch), see
[README-decompilation.md](README-decompilation.md).

## Credits

- **Original Retro Engine (RSDK):** Christian "Taxman" Whitehead
- **RSDKv4 decompilation:** Rubberduckycooly and RMGRich ([RSDKModding/RSDKv4-Decompilation](https://github.com/RSDKModding/RSDKv4-Decompilation))
- **Sonic 1 Forever and its engine edits:** Team Forever ([TeamForeverDev](https://github.com/TeamForeverDev)), from [ElspethThePict/TeamForever-v4-1.3](https://github.com/ElspethThePict/TeamForever-v4-1.3)
- **Sonic the Hedgehog:** SEGA. Please support the official releases.

The web/iPhone port and Forever 1.5.2 compatibility layer are by Noah Nininger.

## License

Distributed under the [RSDKv3/v4 Decompilation Source Code License](LICENSE.md):
- **No commercial use.**
- **Keep the credits above.**
- **No game assets may be distributed.**

This project is unofficial and not affiliated with SEGA or Team Forever.
