# Changelog

All notable changes to the ECU Simulator project are documented here.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

---

## [1.0.0] - 2024-XX-XX - Enhanced Documentation Release

### Added

#### Documentation
- **README.md**: Comprehensive project overview with hardware specs, pinout diagrams, build instructions
- **docs/CAN_Protocol_Spec.md**: Detailed OBD-II protocol specification with frame formats, timing, examples
- **docs/Architecture.md**: Software architecture documentation with module descriptions, data flow, performance analysis
- **docs/Build_and_Flash_Guide.md**: Step-by-step compilation and deployment instructions
- **docs/Testing_Guide.md**: Hardware and software validation procedures with acceptance criteria
- **docs/Project_Summary.md**: High-level project overview and use cases
- **CHANGELOG.md**: Version history and change tracking

#### Firmware
- **Core/Inc/ecu_config.h**: Centralized configuration header for easy customization
  - Feature flags (USB debug, fault injection, calibration mode)
  - Timing parameters (loop period, refresh rates)
  - CAN bus settings (baud rate, ECU ID)
  - Sensor ranges and scaling factors
  - Debug configuration
  - Calibration data structures

#### Features
- Configuration-driven sensor ranges (easily adjustable in one file)
- Feature flags for optional functionality (debug, logging, calibration)
- Structured calibration data format (ready for EEPROM implementation)
- Comprehensive macro definitions for ADC conversion and mapping

### Changed
- Updated `Core/Inc/obd.h` to include `ecu_config.h` reference
- Enhanced inline documentation in all header files
- Improved code comments for clarity and maintainability

### Documentation Improvements
- Added complete pinout tables for all STM32F103 pins
- Included CAN bus wiring diagrams
- Documented power supply circuit
- Added potentiometer connection details
- Created interrupt priority and timing tables
- Included memory map and resource usage
- Added performance benchmarks and optimization notes

---

## [0.9.0] - 2024-03-XX - Initial Implementation

### Features
- Initial firmware implementation
- OBD-II Mode 01 (Current Data) support for 6 PIDs:
  - 0x05: Engine Coolant Temperature
  - 0x0C: Engine RPM
  - 0x0D: Vehicle Speed
  - 0x10: Mass Air Flow
  - 0x11: Throttle Position
  - 0x14: O2 Sensor Voltage
- OBD-II Mode 02 (Freeze Frame) basic implementation
- OBD-II Mode 03 (Show DTCs) with 2 simulated codes
- OBD-II Mode 04 (Clear DTCs)
- CAN bus communication at 500 kbps
- 6-channel ADC with DMA
- 16x2 LCD I2C display
- Rotary encoder menu navigation
- Push button menu selection
- Status LED indicators
- STM32CubeIDE project structure
- HAL-based peripheral drivers

### Hardware
- STM32F103C8T6 microcontroller (72 MHz)
- TJA1050 CAN transceiver
- 6 potentiometers for sensor simulation
- 16x2 LCD with PCF8574 I2C backpack
- Rotary encoder with push button
- LM7805 voltage regulator (12V to 5V)
- Status LEDs on PC13, PA2, PA3

---

## Planned for [1.1.0] - Future Release

### Planned Features
- [ ] USB serial debug output (USART1)
- [ ] Data logging to SD card via SPI
- [ ] EEPROM-based calibration storage (flash emulation)
- [ ] Fault injection mode for sensor failure simulation
- [ ] Extended PID support (Mode 01: 0x20-0x40)
- [ ] CAN diagnostics (error counters, bus-off detection)
- [ ] Heartbeat LED with configurable period
- [ ] Watchdog timer for fault recovery
- [ ] FreeRTOS integration for improved task management

### Planned Enhancements
- [ ] PC dashboard application (Python/Qt)
- [ ] Mobile app for parameter tuning (Bluetooth)
- [ ] Web-based configuration interface
- [ ] J1939 protocol support for heavy-duty vehicles
- [ ] UDS (ISO 14229) diagnostic protocol
- [ ] Real-time graphing on TFT display

---

## Version History Summary

| Version | Date | Description |
|---------|------|-------------|
| **1.0.0** | 2024 | Enhanced documentation, configuration system, testing guides |
| 0.9.0 | 2024-03 | Initial firmware implementation |

---

## How to Contribute

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/new-feature`)
3. Make your changes with clear commit messages
4. Test thoroughly on hardware
5. Update CHANGELOG.md under "Unreleased" section
6. Submit a pull request with description

---

## Upgrade Notes

### Migrating from 0.9.0 to 1.0.0

**Configuration Changes**:
- New file `Core/Inc/ecu_config.h` added
- All configurable parameters now centralized
- **Action**: Review `ecu_config.h` and adjust settings as needed

**No Breaking Changes**:
- Existing code fully compatible
- HAL peripheral configurations unchanged
- CAN protocol implementation identical
- Pin assignments remain the same

**Optional Enhancements**:
- Enable debug features in `ecu_config.h`
- Customize sensor ranges per application
- Adjust timing parameters for different requirements

---

**Maintained by**: Firmware Team  
**Last Updated**: 2024
