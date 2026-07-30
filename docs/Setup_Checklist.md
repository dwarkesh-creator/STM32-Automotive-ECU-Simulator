# ECU Simulator Setup Checklist

Quick reference for first-time setup and troubleshooting.

---

## Pre-Assembly Checklist

### Parts Inventory

- [ ] **STM32F103C8T6** development board (Blue Pill or equivalent)
- [ ] **TJA1050** CAN transceiver module
- [ ] **LM7805** voltage regulator (if using 12V input)
- [ ] **16x2 LCD** with I2C backpack (PCF8574)
- [ ] **Rotary encoder** with push button
- [ ] **6× 10kΩ potentiometers** (linear taper)
- [ ] **120Ω resistor** (CAN termination)
- [ ] **LEDs + resistors** (470Ω for status indicators)
- [ ] **ST-Link V2** programmer
- [ ] **Power supply** (12V DC or 5V USB)
- [ ] **Breadboard or PCB** for assembly
- [ ] **Jumper wires** (male-male, male-female)

### Tools Required

- [ ] Soldering iron + solder (if using headers)
- [ ] Wire strippers
- [ ] Multimeter (voltage, continuity, resistance)
- [ ] Computer with STM32CubeIDE or ST-Link Utility
- [ ] OBD-II scan tool or CAN analyzer (for testing)

---

## Hardware Assembly Checklist

### Step 1: Power Supply

- [ ] Solder headers to STM32 board (if not pre-soldered)
- [ ] Connect **12V input** to LM7805 VIN
- [ ] Connect **LM7805 GND** to common ground
- [ ] Connect **LM7805 VOUT (5V)** to STM32 5V pin
- [ ] Connect **STM32 GND** to common ground
- [ ] **Test**: Measure 5V at LM7805 output and 3.3V at STM32 VDD

### Step 2: Sensor Potentiometers

For each of the 6 potentiometers:
- [ ] **Pot 1** (Coolant Temp): Wiper → **PA4**, Left → GND, Right → 3.3V
- [ ] **Pot 2** (Engine RPM): Wiper → **PA5**, Left → GND, Right → 3.3V
- [ ] **Pot 3** (Vehicle Speed): Wiper → **PA6**, Left → GND, Right → 3.3V
- [ ] **Pot 4** (MAF): Wiper → **PA7**, Left → GND, Right → 3.3V
- [ ] **Pot 5** (Throttle): Wiper → **PB0**, Left → GND, Right → 3.3V
- [ ] **Pot 6** (O2 Voltage): Wiper → **PB1**, Left → GND, Right → 3.3V

**⚠️ WARNING**: Use 3.3V, NOT 5V! STM32F103 ADC is NOT 5V tolerant!

- [ ] **Test**: Measure 0-3.3V at each wiper when rotating pot

### Step 3: CAN Bus Transceiver

- [ ] Connect **STM32 PA12** (CAN_TX) → TJA1050 Pin 1 (TXD)
- [ ] Connect **STM32 PA11** (CAN_RX) → TJA1050 Pin 4 (RXD)
- [ ] Connect **TJA1050 Pin 8** (VCC) → 5V
- [ ] Connect **TJA1050 Pin 2** (GND) → GND
- [ ] Connect **TJA1050 Pin 5** (Vio) → 5V
- [ ] Connect **120Ω resistor** between CANH (Pin 6) and CANL (Pin 7)
- [ ] Bring out **CANH** and **CANL** to terminal connector

- [ ] **Test**: Measure 5V at TJA1050 VCC, continuity on TX/RX lines

### Step 4: LCD Display (I2C)

- [ ] Connect **LCD VCC** → 5V
- [ ] Connect **LCD GND** → GND
- [ ] Connect **LCD SDA** → **PB7** (I2C1_SDA)
- [ ] Connect **LCD SCL** → **PB6** (I2C1_SCL)

- [ ] **Test**: Power on → LCD backlight should illuminate

### Step 5: Rotary Encoder

- [ ] Connect **Encoder CLK** (Phase A) → **PA0**
- [ ] Connect **Encoder DT** (Phase B) → **PA1**
- [ ] Connect **Encoder GND** → GND
- [ ] Connect **Encoder VCC** → 3.3V or 5V (check encoder spec)
- [ ] Connect **Encoder SW** (button) → **PB10**
- [ ] Add **pull-up resistor** (4.7kΩ) from PB10 to 3.3V if needed

- [ ] **Test**: Rotate encoder → Measure changing voltage on PA0/PA1

### Step 6: Status LEDs (Optional)

- [ ] **LED 1** (CAN activity): Anode → PC13, Cathode → GND (built-in on Blue Pill)
- [ ] **LED 2** (DTC indicator): Anode → PA3, Cathode → 470Ω → GND
- [ ] **LED 3** (Power): Anode → 5V, Cathode → 470Ω → GND

- [ ] **Test**: Power on → Power LED should light up

---

## Software Setup Checklist

### Step 1: Install Software

- [ ] Download and install **STM32CubeIDE** from [st.com](https://www.st.com/en/development-tools/stm32cubeide.html)
- [ ] Install **ST-Link drivers** (included with CubeIDE)
- [ ] (Optional) Install **Git** for version control

### Step 2: Get Firmware

- [ ] Clone or download ECU-Simulator repository
- [ ] Extract to known location (e.g., `Documents/STM32/`)

### Step 3: Import Project

- [ ] Launch STM32CubeIDE
- [ ] **File → Open Projects from File System**
- [ ] Select `ECU-Simulator-main` folder
- [ ] Click **Finish**

### Step 4: Configure (Optional)

- [ ] Open `Core/Inc/ecu_config.h`
- [ ] Review and adjust:
  - [ ] `CAN_BAUDRATE` (default: 500000)
  - [ ] `LCD_I2C_ADDRESS` (try 0x27 or 0x3F)
  - [ ] `FEATURE_USB_DEBUG` (enable for serial output)
  - [ ] Sensor ranges if needed

### Step 5: Build Firmware

- [ ] **Project → Build All** (Ctrl+B)
- [ ] Wait for compilation (~30-60 seconds)
- [ ] Check console: **"Build Finished. 0 errors"**

---

## Flashing Checklist

### Step 1: Connect ST-Link

- [ ] Connect **ST-Link SWDIO** → **PA13**
- [ ] Connect **ST-Link SWCLK** → **PA14**
- [ ] Connect **ST-Link GND** → **GND**
- [ ] Connect **ST-Link 3.3V** → **3.3V** (optional, for power)
- [ ] Plug ST-Link USB into computer

### Step 2: Flash Firmware

- [ ] In STM32CubeIDE: **Run → Debug (F11)** or **Run → Run (Ctrl+F11)**
- [ ] First time: Select **"STM32 Cortex-M C/C++ Application"**
- [ ] Wait for flashing (~10 seconds)
- [ ] Firmware uploads and starts automatically

### Step 3: Verify Programming

- [ ] Disconnect ST-Link
- [ ] Power cycle the board (unplug/replug power)
- [ ] Firmware should start automatically

---

## First Power-On Checklist

### Visual Inspection

- [ ] **Power LED** illuminates
- [ ] **LCD backlight** turns on
- [ ] **LCD displays startup message**:
  ```
  Capstone Project
   ECU Simulator
  ```
- [ ] After 2 seconds, **main menu** appears:
  ```
  >PIDs SUPPORT
   SHOW CUR DATA
  ```

### Basic Functionality Test

- [ ] **Rotate encoder clockwise** → Cursor moves down
- [ ] **Rotate encoder counter-clockwise** → Cursor moves up
- [ ] **Press encoder button** → Enters submenu
- [ ] Navigate to **"SHOW CUR DATA"** → Press button
- [ ] **Adjust potentiometer** → LCD value changes

### CAN Bus Test

- [ ] Connect **CAN analyzer** or **OBD-II scan tool**
- [ ] Set tool to **500 kbps** baud rate
- [ ] Send request: `7DF#0201050000000000` (coolant temp)
- [ ] **Expected response**: `7E8#03410500000000` (value varies)
- [ ] **PC13 LED** toggles on CAN activity

---

## Troubleshooting Checklist

### LCD Shows Nothing

- [ ] Check 5V power to LCD VCC
- [ ] Verify I2C wiring (SDA to PB7, SCL to PB6)
- [ ] Try alternate I2C address (change in `ecu_config.h`):
  - [ ] `#define LCD_I2C_ADDRESS 0x3F` (instead of 0x27)
- [ ] Adjust contrast pot on LCD module

### LCD Shows Garbled Text

- [ ] Loose I2C connection → Re-seat wires
- [ ] Wrong I2C speed → Verify I2C1 configured for 100 kHz
- [ ] Power supply noise → Add 100µF capacitor across LCD VCC/GND

### Encoder Not Responding

- [ ] Check Phase A/B wiring (PA0, PA1)
- [ ] Verify encoder powered (some need VCC, some are passive)
- [ ] Add pull-up resistors (4.7kΩ) to PA0 and PA1
- [ ] Test encoder with multimeter in resistance mode

### No CAN Response

- [ ] Verify TJA1050 powered (5V on pins 3 and 8)
- [ ] Check TX/RX wiring (not swapped)
- [ ] Confirm 120Ω termination resistor installed
- [ ] Test with CAN loopback mode first (modify CAN_Init)
- [ ] Use oscilloscope to check CANH/CANL signals

### ADC Values Incorrect

- [ ] Verify pots wired with 3.3V reference (not 5V!)
- [ ] Check wiper connected to correct ADC pin
- [ ] Measure actual pot voltage with multimeter
- [ ] Ensure ADC reference is 3.3V (VDDA)

### Firmware Won't Flash

- [ ] Check ST-Link USB connection
- [ ] Verify SWDIO/SWCLK wiring
- [ ] Try pressing RESET button on STM32 during flash
- [ ] Check BOOT0 jumper (should be LOW for normal operation)
- [ ] Install ST-Link drivers if not detected

---

## Final Verification Checklist

### Hardware Tests

- [ ] All potentiometers affect LCD readings
- [ ] Encoder navigates all menu items
- [ ] Button enters/exits submenus
- [ ] CAN responds to all 6 PIDs (0x05, 0x0C, 0x0D, 0x10, 0x11, 0x14)
- [ ] Mode 03 shows DTCs when `ecuDTC = 1`
- [ ] Mode 04 clears DTCs successfully

### Performance Tests

- [ ] Main loop runs at ~20 Hz (50 ms period)
- [ ] CAN response time < 50 ms
- [ ] LCD updates at ~10 Hz
- [ ] No freezes or crashes after 5 minutes of operation

### Documentation Review

- [ ] Read **README.md** for project overview
- [ ] Review **CAN_Protocol_Spec.md** for protocol details
- [ ] Check **Testing_Guide.md** for validation procedures
- [ ] Keep **Troubleshooting** section handy

---

## Ready for Use! ✅

Your ECU Simulator is now fully operational and ready for:
- **Learning**: Explore OBD-II protocols hands-on
- **Development**: Test scan tools and diagnostic software
- **Education**: Demonstrate automotive systems
- **Prototyping**: Build custom dashboards and loggers

**Next Steps**:
- Connect your OBD-II scan tool
- Try adjusting sensor values via potentiometers
- Experiment with custom CAN requests
- Explore the code and documentation

---

## Reference

- **Main Documentation**: See [README.md](../README.md)
- **Pinout Diagram**: Table in README.md
- **Test Procedures**: [Testing_Guide.md](Testing_Guide.md)
- **Build Instructions**: [Build_and_Flash_Guide.md](Build_and_Flash_Guide.md)

**Support**: Open an issue on GitHub or consult the project forum

---

**Document Version**: 1.0  
**Last Updated**: 2024
