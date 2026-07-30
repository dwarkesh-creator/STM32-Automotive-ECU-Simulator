# Automotive ECU Simulator

A comprehensive automotive Electronic Control Unit (ECU) simulator built on STM32F103C8T6 microcontroller. This project emulates real-world automotive sensor data and communicates via CAN bus using standard OBD-II protocols, making it ideal for automotive diagnostics tool development, learning embedded systems, and prototyping dashboard applications.

## Project Overview

This ECU simulator provides:
- **Real-time sensor emulation** via analog potentiometers
- **OBD-II compliant CAN bus communication** (ISO 15765-4)
- **Interactive LCD menu system** for live data visualization
- **Rotary encoder navigation** for menu control
- **Diagnostic trouble code (DTC) simulation** for fault testing
- **Configurable sensor ranges** and calibration

## Hardware Specifications

### Core Components

| Component | Part Number | Description |
|-----------|------------|-------------|
| **Microcontroller** | STM32F103C8T6 | ARM Cortex-M3, 72MHz, 64KB Flash, 20KB RAM |
| **CAN Transceiver** | TJA1050 | High-speed CAN transceiver (up to 1Mbps) |
| **Voltage Regulator** | LM7805 | 12V to 5V linear regulator |
| **Display** | 16x2 LCD (I2C) | HD44780 compatible with PCF8574 I2C adapter |
| **User Interface** | Rotary Encoder + Push Button | Menu navigation and selection |

### Sensor Simulation Bank

Six 10kΩ potentiometers simulate the following automotive sensors:

| Channel | Sensor | ADC Pin | Range | OBD-II PID |
|---------|--------|---------|-------|------------|
| 0 | Engine Coolant Temperature | PA4 (ADC1_IN4) | -40°C to 215°C | 0x05 |
| 1 | Engine Speed (RPM) | PA5 (ADC1_IN5) | 0 - 16,383 RPM | 0x0C |
| 2 | Vehicle Speed | PA6 (ADC1_IN6) | 0 - 255 km/h | 0x0D |
| 3 | Mass Air Flow (MAF) | PA7 (ADC1_IN7) | 0 - 655.35 g/s | 0x10 |
| 4 | Throttle Position | PB0 (ADC1_IN8) | 0 - 100% | 0x11 |
| 5 | O2 Sensor Voltage | PB1 (ADC1_IN9) | 0 - 1.275V | 0x14 |

## Complete Pinout

### STM32F103C8T6 Pin Assignments

#### Power
- **VDD/VDDA**: 3.3V from onboard regulator
- **VSS/VSSA**: Ground
- **VBAT**: 3.3V (battery backup for RTC, optional)

#### ADC Inputs (Analog Sensors)
- **PA4**: Coolant Temperature Sensor (ADC1_CH4)
- **PA5**: Engine Speed Sensor (ADC1_CH5)
- **PA6**: Vehicle Speed Sensor (ADC1_CH6)
- **PA7**: MAF Sensor (ADC1_CH7)
- **PB0**: Throttle Position Sensor (ADC1_CH8)
- **PB1**: O2 Voltage Sensor (ADC1_CH9)

#### CAN Bus
- **PA11**: CAN_RX (TJA1050 RXD)
- **PA12**: CAN_TX (TJA1050 TXD)

#### I2C (LCD Display)
- **PB6**: I2C1_SCL (LCD Clock)
- **PB7**: I2C1_SDA (LCD Data)

#### Rotary Encoder
- **PA0**: Encoder Phase A (TIM2_CH1)
- **PA1**: Encoder Phase B (TIM2_CH2)
- **PB10**: Encoder Push Button (GPIO Input, Pull-up)

#### Status & Debug
- **PC13**: Onboard LED (CAN activity indicator)
- **PA2**: External LED (DTC/Fault indicator, optional)
- **PA3**: Status LED output (optional)
- **PA9**: USART1_TX (USB Serial Debug, optional)
- **PA10**: USART1_RX (USB Serial Debug, optional)

#### Programming Interface
- **SWDIO**: Serial Wire Debug Data
- **SWCLK**: Serial Wire Debug Clock
- **NRST**: Reset (active low)

## Getting Started

### Prerequisites

**Software:**
- STM32CubeIDE (v1.13.0 or later) - [Download](https://www.st.com/en/development-tools/stm32cubeide.html)
- Or: ARM GCC Toolchain + OpenOCD for command-line builds
- ST-Link drivers (included with STM32CubeIDE)

**Hardware:**
- STM32F103C8T6 development board (Blue Pill or similar)
- ST-Link V2 programmer
- CAN analyzer or OBD-II diagnostic tool for testing
- USB to TTL serial adapter (optional, for debug logging)

### Building the Firmware

#### Using STM32CubeIDE:

1. **Import the project:**
   ```
   File → Open Projects from File System → Select this directory
   ```

2. **Build:**
   ```
   Project → Build All (Ctrl+B)
   ```

3. **Flash:**
   ```
   Run → Debug (F11) or Run (Ctrl+F11)
   ```

#### Using Command Line (ARM GCC):

```bash
# Build
make clean
make all

# Flash using OpenOCD
openocd -f interface/stlink.cfg -f target/stm32f1x.cfg \
        -c "program build/ECU-Simulator.elf verify reset exit"
```

### First Time Setup

1. **Power up the board** with 12V supply (or 5V directly to the STM32 board)
2. **LCD should display:** 
   ```
   ECU Simulator
   By Dwarkesh 2024
   ```
   Then transition to the main menu

3. **Test potentiometers:** Adjust each pot and verify readings change in the menu

4. **Test CAN bus:** Connect a CAN analyzer and send OBD-II request:
   ```
   ID: 0x7DF
   Data: [02 01 05 00 00 00 00 00]  // Request coolant temp
   
   Expected response:
   ID: 0x7E8
   Data: [03 41 05 XX 00 00 00 00]  // XX = temperature value
   ```

## Documentation

Comprehensive documentation is available in the `docs/` directory:

- **[CAN Protocol Specification](docs/CAN_Protocol_Spec.md)** - Detailed OBD-II implementation
- **[Software Architecture](docs/Architecture.md)** - Design and data flow
- **[Build & Flash Guide](docs/Build_and_Flash_Guide.md)** - Compilation instructions
- **[Testing Guide](docs/Testing_Guide.md)** - Hardware and software validation
- **[Setup Checklist](docs/Setup_Checklist.md)** - Assembly and troubleshooting
- **[Quick Start](QUICKSTART.md)** - 30-minute setup guide

## Configuration

All settings can be customized in `Core/Inc/ecu_config.h`:

- CAN bus baud rate (100k, 125k, 250k, 500k, 1000k)
- Sensor ranges and scaling factors
- Feature flags (debug output, fault injection, calibration)
- Timing parameters (loop period, refresh rates)
- LCD I2C address

## Features

### Implemented
✅ **OBD-II Mode 01** (Current Data) - 6 PIDs  
✅ **OBD-II Mode 02** (Freeze Frame)  
✅ **OBD-II Mode 03** (Show DTCs)  
✅ **OBD-II Mode 04** (Clear DTCs)  
✅ **Interactive LCD Menu System**  
✅ **Rotary Encoder Navigation**  
✅ **Real-time Sensor Simulation**  
✅ **CAN Bus @ 500 kbps**  

### Planned
- [ ] Data logging to SD card
- [ ] USB serial debug console
- [ ] EEPROM-based calibration storage
- [ ] Fault injection mode
- [ ] PC dashboard application
- [ ] Extended PID support
- [ ] J1939 protocol

## Troubleshooting

**LCD not displaying:**
- Check I2C address (try 0x27 or 0x3F in `ecu_config.h`)
- Verify wiring: SDA→PB7, SCL→PB6
- Adjust contrast pot on LCD module

**CAN bus not responding:**
- Check TJA1050 power (5V on pins 3, 8)
- Verify 120Ω termination resistor
- Confirm baud rate matches (default: 500 kbps)

**ADC values incorrect:**
- Verify pots use 3.3V reference (NOT 5V!)
- Check wiper connections to ADC pins
- Ensure VDDA = 3.3V

See **[Testing Guide](docs/Testing_Guide.md)** for comprehensive validation procedures.

## Contributing

Contributions are welcome! Please see [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

## License

This project is open-source for educational and non-commercial purposes.

**Disclaimer:** This simulator is for educational and development purposes only. It is not intended for use in actual vehicles or safety-critical applications.

## References

- **OBD-II PIDs**: [Wikipedia](https://en.wikipedia.org/wiki/OBD-II_PIDs)
- **ISO 15765-4**: CAN bus diagnostic protocol standard
- **STM32F103 Reference Manual**: [RM0008](https://www.st.com/resource/en/reference_manual/cd00171190.pdf)
- **TJA1050 Datasheet**: [NXP/Philips](https://www.nxp.com/docs/en/data-sheet/TJA1050.pdf)

## Author

**Project Creator:** Dwarkesh  
**Purpose:** Educational embedded systems project for automotive diagnostics  
**Year:** 2024

---

**Hardware Version:** 1.0  
**Firmware Version:** 1.0  
**Last Updated:** 2024

For questions or support, please open an issue on the project repository.
