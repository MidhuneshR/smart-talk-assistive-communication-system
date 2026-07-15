# Changelog

All notable changes to the **Smart Talk** project will be documented in this file.

## [1.0.0] - 2026-07-15

Initial release of the ECE Mini-Project prototype.

### Added
- **Hardware Integration**: Fully integrated APDS9960 gesture sensor, HC-SR04 ultrasonic sensor, 16x2 I2C LCD, and DFPlayer Mini MP3 module.
- **Embedded Logic**: Completed Arduino firmware (`SmartTalk.ino`) featuring:
  - Ultrasonic proximity screening (3-8 cm) to eliminate false triggers.
  - Multi-gesture state machine mapping (Right, Left, and Random gestures).
  - Multi-modal outputs (LCD message, LED color codes, buzzer audio notifications, DFPlayer speech synthesis).
  - Bluetooth Classic broadcast interface using the native ESP32 BLE/BT stack.
- **Power Management**: Schematic support for a regulated 3-cell Li-ion power supply with buck converter.
- **Documentation**: Extensive project report, wiring guides, software instructions, and design diagrams.
