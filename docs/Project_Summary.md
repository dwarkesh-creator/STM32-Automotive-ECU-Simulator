# ECU Simulator Project Summary

**Comprehensive Automotive Control Unit Simulator**  
**Platform**: STM32F103C8T6 (ARM Cortex-M3)  
**Protocol**: OBD-II over CAN Bus (ISO 15765-4)

---

## What is This Project?

This is a fully functional **automotive ECU (Electronic Control Unit) simulator** that emulates real vehicle sensors and communicates using standard OBD-II protocols over CAN bus. It's designed for:

- **Learning embedded systems** and automotive electronics
- **Developing OBD-II diagnostic tools** without a real vehicle
- **Training and education** in automotive technology
- **Prototyping dashboard applications** and data loggers

---

## Key Features

### Hardware Capabilities

✅ **6 Simulated Sensors** via analog potentiometers:
- Engine Coolant Temperature (-40°C to 215°C)
- Engine RPM (0 to 8000 RPM)
- Vehicle Speed (0 to 255 km/h)
- Mass Air Flow (0 to 655 g/s)
- Throttle Position (0 to 100%)
- O2 Sensor Voltage (0 to 1.275V)

✅ **CAN Bus Communication**:
- TJA1050 high-speed transceiver (500 kbps)
- Standard OBD-II connector pinout
- ISO 15765-4 compliant protocol

✅ **Interactive Display**:
- 16x2 LCD with I2C interface
- Rotary encoder for menu navigation
- Real-time sensor value display

✅ **Professional Quality**:
- Regulated 12V→5V→3.3V power supply
- Status LEDs for activity indication
- Diagnostic trouble code (DTC) simulation

### Software Features

✅ **OBD-II Protocol Support**:
- Mode 01: Show current sensor data
- Mode 02: Freeze frame data
- Mode 03: Retrieve diagnostic codes
- Mode 04: Clear codes and MIL

✅ **Modular Firmware Architecture**:
- HAL-based peripheral drivers
- Interrupt-driven CAN and ADC
- State machine menu system
- Configurable parameters via header file

✅ **Development-Friendly**:
- STM32CubeIDE project included
- Makefile for command-line builds
- Comprehensive documentation
- Example test procedures

---

## What's Included

### Documentation (📁 docs/)

| Document | Description |
|----------|-------------|
| **README.md** | Complete project overview, pinout, getting started |
| **CAN_Protocol_Spec.md** | Detailed OBD-II frame format and PID definitions |
| **Architecture.md** | Software design, data flow, performance analysis |
| **Build_and_Flash_Guide.md** | Step-by-step compilation and deployment |
| **Testing_Guide.md** | Hardware/software test procedures |
| **Project_Summary.md** | This file - high-level overview |

### Firmware (📁 Core/)

| Component | Files | Purpose |
|-----------|-------|---------|
| **Main Application** | `main.c/h` | Entry point, initialization, main loop |
| **OBD-II Handler** | `obd.c/h` | Protocol parsing, response generation |
| **CAN Driver** | `can.c/h` | Bus interface, Tx/Rx callbacks |
| **ADC Driver** | `adc.c/h` | Sensor sampling via DMA |
| **LCD Menu** | `lcd_i2c.c/h` | Display driver, navigation logic |
| **Encoder** | `tim.c/h` | Rotary encoder reading |
| **Configuration** | `ecu_config.h` | Centralized settings |

### Hardware Design

- Schematic (reference pinout in README.md)
- Bill of Materials (BOM) implicit in documentation
- PCB layout (optional - breadboard-friendly)

---

## Quick Start

### For Users (Testing the Simulator)

1. **Hardware**: Assemble STM32 + sensors + CAN + LCD per README pinout
2. **Flash**: Use STM32CubeIDE or ST-Link Utility to program firmware
3. **Connect**: Attach OBD-II scan tool to CAN bus
4. **Test**: Send requests (e.g., `7DF#0201050000000000` for coolant temp)
5. **Observe**: Response `7E8#03410500000000` + sensor values on LCD

### For Developers (Customizing Firmware)

1. **Import**: Open project in STM32CubeIDE
2. **Configure**: Edit `Core/Inc/ecu_config.h` for custom ranges
3. **Build**: Ctrl+B to compile
4. **Flash**: F11 to debug or Ctrl+F11 to run
5. **Test**: Follow procedures in `docs/Testing_Guide.md`

---

## Technical Specifications

### MCU
- **Chip**: STM32F103C8T6
- **Core**: ARM Cortex-M3 @ 72 MHz
- **Flash**: 64 KB
- **RAM**: 20 KB
- **Peripherals**: CAN, ADC (12-bit), I2C, Timers, DMA

### Performance
- **Main loop rate**: 20 Hz (50 ms period)
- **ADC sampling**: 6 channels @ 20 Hz
- **CAN response time**: < 5 ms typical (< 50 ms max per ISO 15765-4)
- **LCD refresh**: 10 Hz
- **Power consumption**: ~120 mA @ 5V

### Protocol Compliance
- **CAN**: ISO 11898-1 (CAN 2.0A standard frames)
- **OBD-II**: ISO 15765-4 (Diagnostic communication over CAN)
- **SAE J1979**: E/E Diagnostic Test Modes

---

## Use Cases

### 1. Educational Projects
- **University courses**: Embedded systems, automotive engineering
- **Training labs**: Learn OBD-II without expensive vehicles
- **Student projects**: Capstone designs, thesis work

### 2. Product Development
- **OBD-II tool testing**: Validate scan tools, apps, or dongles
- **Dashboard prototyping**: Develop digital instrument clusters
- **Data logger development**: Test CAN data acquisition systems

### 3. Research
- **Protocol analysis**: Study OBD-II timing and behavior
- **Fault simulation**: Test diagnostic software with injected faults
- **Performance benchmarking**: Measure tool response times

### 4. Hobbyist Projects
- **Custom dashboards**: Build Arduino/Raspberry Pi displays
- **Racing simulators**: Integrate with gaming setups
- **Automotive learning**: Understand how modern cars work

---

## Future Enhancement Ideas

### Software Extensions
- [ ] **Data Logging**: Store sensor history to SD card or flash
- [ ] **USB Debug Console**: Real-time monitoring via serial terminal
- [ ] **Calibration Mode**: Save custom sensor ranges to EEPROM
- [ ] **Fault Injection**: Simulate sensor failures for testing
- [ ] **Extended PIDs**: Support Mode 01 PIDs 0x20-0x40
- [ ] **J1939 Protocol**: Heavy-duty vehicle support

### Hardware Additions
- [ ] **WiFi/Bluetooth**: Wireless OBD-II adapter mode (ELM327 emulation)
- [ ] **OLED Display**: Higher-resolution graphics
- [ ] **GPS Module**: Vehicle position tracking
- [ ] **Accelerometer**: Simulate G-forces and tilt
- [ ] **SD Card**: Long-term data logging
- [ ] **Touch Screen**: Advanced menu interface

### Application Software
- [ ] **PC Dashboard**: Real-time graphing via USB/CAN
- [ ] **Mobile App**: Bluetooth companion app for Android/iOS
- [ ] **Web Interface**: Browser-based control panel
- [ ] **MATLAB/Python Tools**: Data analysis scripts

---

## Skills Demonstrated

This project showcases expertise in:

- ✅ **Embedded C Programming**: Modular, maintainable firmware
- ✅ **Automotive Protocols**: OBD-II, CAN bus implementation
- ✅ **Hardware Interface**: ADC, I2C, timers, interrupts
- ✅ **Real-Time Systems**: Interrupt-driven design, timing analysis
- ✅ **Documentation**: Professional-grade specs and guides
- ✅ **Testing**: Comprehensive validation procedures
- ✅ **Version Control**: Git-friendly project structure

---

## License & Usage

**Open-Source**: Educational and non-commercial use encouraged  
**Attribution**: Credit original authors when sharing  
**Disclaimer**: Not for safety-critical or production vehicle use

---

## Support & Contact

- **Issues**: Open GitHub issue for bugs or questions
- **Contributions**: Pull requests welcome (see CONTRIBUTING.md)
- **Discussions**: Project forum or community channels

---

## Credits

**Project Creator**: Dwarkesh  
**Year**: 2024  
**Purpose**: Educational embedded systems project for automotive diagnostics  
**Special Thanks**: STMicroelectronics for HAL libraries, open-source community

---

## Quick Reference Links

- [Main README](../README.md) - Project overview and pinout
- [CAN Protocol Spec](CAN_Protocol_Spec.md) - Frame format details
- [Architecture](Architecture.md) - Software design deep-dive
- [Build Guide](Build_and_Flash_Guide.md) - Compilation steps
- [Testing Guide](Testing_Guide.md) - Validation procedures

---

**Project Status**: ✅ Complete and Functional  
**Documentation Version**: 1.0  
**Last Updated**: 2024

**Ready to build, flash, and test!** 🚗⚡
