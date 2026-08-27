# 3ch VST mixer

3ch VST mixer is a standalone three-channel audio and MIDI mixer for Windows and macOS, developed by CVA Labs with JUCE.

## Features

- Three independent input channels and a stereo master bus
- Four serial VST3 effect or instrument inserts per channel and on the master bus
- WAV, MP3, AAC, M4A, MP4, MID and MIDI playback with drag and drop
- Live audio input through ASIO on Windows and CoreAudio on macOS
- Hardware MIDI input and an on-screen MIDI keyboard
- Input selection, gain, three-band EQ, channel volume and mute controls
- Master stereo metering, overload indication and mono monitoring
- VST3 scanning, manufacturer grouping and instrument highlighting
- Presets that retain mixer, plug-in, media and MIDI state
- Resizable interface

## Build for Windows

Requirements: Windows 10 or later, Visual Studio 2022 or newer with Desktop development with C++, Git and CMake 3.22 or newer.

```powershell
.\build-windows.ps1
```

Output: `build/ThreeChannelVSTMixer_artefacts/Release/3ch VST Mixer.exe`

## Build for macOS Universal

Requirements: macOS 11 or later, Xcode Command Line Tools, Git and CMake 3.22 or newer.

```bash
chmod +x build-macos.sh
./build-macos.sh
```

The macOS build is ad-hoc signed but not notarized.

## Licence

Copyright (C) 2026 CVA Labs.

3ch VST mixer is free software licensed under the GNU Affero General Public License v3.0. See [LICENSE](LICENSE).

The project uses JUCE 8 under AGPLv3 and the Steinberg ASIO SDK under GPLv3. Distributions of the executable must be accompanied by access to the complete corresponding source code and build scripts.
