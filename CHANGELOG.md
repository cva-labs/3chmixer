# Changelog

## 1.1.0 - 2026-08-29

### Added

- Independent input-source selection for each mixer channel.
- A dedicated `MIDI Input` source for hardware and virtual MIDI keyboards.

### Changed

- `Player` now routes the loaded audio file or MIDI file only to channels that explicitly select it.
- Hardware and virtual-keyboard MIDI no longer pass automatically to every channel.
- Channel input selections are stored in presets while remaining compatible with existing presets.

## 1.0.0

- Initial public release of CVA Labs 3ch VST mixer.
