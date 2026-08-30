# Changelog

## 1.2.0 - 2026-08-30

### Added

- Displayed the application version beside the `3ch VST mixer` title.

### Fixed

- Fixed host freezes when clearing VST3 plug-ins with native editors.
- Removed plug-ins from the real-time audio chain before running their shutdown sequence.
- Avoided destroying plug-ins while holding the audio processing lock.
- Prevented quarantined VST3 editors from blocking final process termination after Clear Insert.
- Applied safe plug-in/editor lifetime handling to Clear, replacement, preset loading and insert swapping.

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
