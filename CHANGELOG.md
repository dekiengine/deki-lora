# Changelog

Notable changes to `deki-lora`. Engine and editor changes are in the
[engine changelog](https://github.com/dekiengine/deki-engine/blob/master/CHANGELOG.md).

A package's `minEngine` names the engine version it needs. Before 1.0 a
breaking change bumps the minor across the editor, the engine and every
package together, so a package with no changes of its own is still released
alongside one that has them.

## Unreleased

### Changed
- Code moved off C idioms, with no change in behaviour: `()` in place of
  `(void)` in parameter lists.

## 0.50.0

### Added
- **The radio on Tactility.** Tactility LoRa (deki-tactility-integration)
  gives a Tactility app Tactility's LoRa radio through the same API, sharing
  it with Tactility's mesh (Meshtastic or MeshCore): while the mesh is on,
  the game has none.
- `DekiLoRa::GetStatus()` (`NoRadio`, `Ready`, `Busy`) and `GetBusyOwner()`
  say why `GetCurrent()` is `nullptr`.
- `LoRaAirtime.h`: the time on air and the duty cycle, which every radio
  counts the same way.

### Changed
- `minEngine` 0.50.0: uses what is new in engine 0.50.0, so an older editor keeps
  this package's previous version.
- **SX1262 LoRa does nothing in a Tactility app** and logs a warning. It
  drove the chip under Tactility's own driver, which broke Tactility's mesh.

## 0.40.0

### Changed
- `minEngine` 0.40.0: built against engine 0.40.0. A build of this package
  from before does not load and is rebuilt.

## 0.22.0

### Changed
- Translations are keyed by the editor's names with their acronyms ("I2C Port",
  "SPI Host" rather than "I 2c Port", "Spi Host"), which the 0.22 editor shows.
- `minEngine` 0.22.0: built against engine 0.22.0. A build of this package
  from before does not load and is rebuilt.

## 0.20.0

### Fixed
- The component display names the translation check had missed are translated into Japanese, Simplified Chinese and Korean.

## 0.19.0

### Changed
- `minEngine` 0.19.0: built against engine 0.19.0, whose component metadata records the package each class is in. A build of this package from before does not load and is rebuilt.

### Added
- Japanese, Simplified Chinese and Korean: `editor/lang/ja.json`, `zh.json`
  and `ko.json` translate the names, tooltips and enum values this
  package's components show in the Inspector.

## 0.18.2

### Added
- The package: a Semtech SX1262 LoRa driver (`SX1262LoRaComponent` for the
  boot scene, `DekiLoRa::GetCurrent()` for game code). Sends and receives
  packets with RSSI and SNR, listens whenever it is not sending, and enforces
  a duty cycle (1% by default, Europe's 868 MHz rule). Joins an SPI bus the
  display already uses, as on the LilyGO T-Deck. ESP-IDF only.
- `dio1Pin` (45, the T-Deck's): with the radio's interrupt line wired, the
  radio is asked over SPI only when DIO1 is raised, rather than every frame
  on a bus the display is sending frames on.
