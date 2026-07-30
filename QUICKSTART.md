# Quick Start Guide

**Get your ECU Simulator running in 30 minutes!**

This is the fastest path from zero to working simulator. For detailed information, see the full documentation in the `docs/` folder.

---

## What You Need

### Must Have
- ✅ STM32F103C8T6 board (Blue Pill - ~$3)
- ✅ ST-Link V2 programmer (~$3)
- ✅ TJA1050 CAN module (~$2)
- ✅ 16x2 LCD with I2C backpack (~$4)
- ✅ 6× 10kΩ potentiometers (~$5)
- ✅ Rotary encoder with button (~$2)
- ✅ Breadboard + jumper wires (~$5)
- ✅ 5V power supply (USB or wall adapter)

**Total Cost**: ~$24

### Optional but Useful
- OBD-II scan tool or ELM327 adapter (for testing)
- Oscilloscope (for debugging CAN bus)
- Multimeter (for voltage checks)

---

## Step 1: Wire It Up (20 minutes)

### Power (1 minute)
```
5V Power → STM32 5V pin
GND      → STM32 GND pin
```

### Sensors (5 minutes)
**All 6 potentiometers wired the same way**:
```
Left pin  → GND
Wiper     → STM32 ADC pin (see table below)
Right pin → 3.3V (NOT 5V!)
```

| Pot # | Sensor | Wiper → STM32 Pin |
|-------|--------|-------------------|
| 1 | Coolant Temp | PA4 |
| 2 | Engine RPM | PA5 |
| 3 | Vehicle Speed | PA6 |
| 4 | MAF | PA7 |
| 5 | Throttle | PB0 |
| 6 | O2 Voltage | PB1 |

### LCD Display (2 minutes)
```
LCD VCC → 5V
LCD GND → GND
LCD SDA → PB7
LCD SCL → PB6
```

### Rotary Encoder (2 minutes)
```
CLK (Phase A) → PA0
DT (Phase B)  → PA1
SW (Button)   → PB10
GND           → GND
VCC           → 3.3V or 5V (check encoder spec)
```

### CAN Bus (5 minutes)
```
STM32 PA12 → TJA1050 TXD (pin 1)
STM32 PA11 → TJA1050 RXD (pin 4)
5V         → TJA1050 VCC (pins 3, 5, 8)
GND        → TJA1050 GND (pin 2)

CANH (pin 6) ──┬── To CAN bus
               │
              120Ω resistor
               │
CANL (pin 7) ──┘
```

### ST-Link for Programming (2 minutes)
```
ST-Link SWDIO → PA13
ST-Link SWCLK → PA14
ST-Link GND   → GND
ST-Link 3.3V  → 3.3V (optional)
```

---

## Step 2: Install Software (5 minutes)

1. **Download STM32CubeIDE** from [st.com](https://www.st.com/en/development-tools/stm32cubeide.html)
2. **Install** (follow installer prompts, includes ST-Link drivers)
3. **Download this project** (ZIP or Git clone)

---

## Step 3: Flash Firmware (5 minutes)

### Using STM32CubeIDE

1. **Launch STM32CubeIDE**
2. **File → Open Projects from File System**
3. **Browse** to `ECU-Simulator-main` folder
4. **Click Finish**
5. **Project → Build All** (Ctrl+B)
6. **Plug in ST-Link** to computer
7. **Run → Debug** (F11)
8. **Wait** for flashing (~10 seconds)

### Alternative: Using ST-Link Utility (Windows)

1. **Open STM32 ST-LINK Utility**
2. **Target → Connect**
3. **File → Open File** → Select `Debug/ECU-Simulator.bin`
4. **Target → Program & Verify**
5. **Start Address**: `0x08000000`
6. **Click Start**

---

## Step 4: Test It! (5 minutes)

### Power On Test

**Plug in 5V power**

**Expected**:
```
LCD displays:
┌────────────────┐
│Capstone Project│
│ ECU Simulator  │
└────────────────┘
```

After 2 seconds:
```
┌────────────────┐
│>PIDs SUPPORT   │
│ SHOW CUR DATA  │
└────────────────┘
```

✅ **Success!** If you see this, hardware and firmware are working!

### Encoder Test

- **Rotate encoder CW**: Cursor moves down
- **Rotate encoder CCW**: Cursor moves up
- **Press button**: Enters submenu

### Sensor Test

1. **Navigate** to "SHOW CUR DATA"
2. **Press button** to enter
3. **Rotate encoder** to select sensor (e.g., "Engine Speed")
4. **Adjust potentiometer #2** → RPM value changes on LCD

✅ **Success!** Sensors are working!

### CAN Bus Test (Optional)

**If you have an OBD-II scan tool**:

1. **Connect** CANH and CANL to scan tool
2. **Set tool** to 500 kbps baud rate
3. **Read** PID 0x05 (Coolant Temperature)
4. **Adjust pot #1** → Value changes in scan tool

✅ **Success!** CAN communication working!

---

## Troubleshooting

### LCD is Blank

**Try this**:
1. Check 5V power to LCD
2. Adjust contrast pot on back of LCD (tiny potentiometer)
3. Change I2C address in `Core/Inc/ecu_config.h`:
   ```c
   #define LCD_I2C_ADDRESS 0x3F  // Try 0x3F instead of 0x27
   ```
4. Rebuild and reflash

### Encoder Does Nothing

**Check**:
- Wiring: CLK→PA0, DT→PA1, GND→GND
- Add 4.7kΩ pull-up resistors from PA0 and PA1 to 3.3V
- Try a different encoder (some are faulty)

### No CAN Response

**Check**:
- 5V power on TJA1050
- TX/RX not swapped (PA12→TXD, PA11→RXD)
- 120Ω termination resistor installed
- Scan tool set to 500 kbps

### ST-Link Not Detected

**Try**:
- Different USB port
- Reinstall ST-Link drivers
- Check SWDIO/SWCLK wiring
- Try on different computer

---

## Next Steps

### Learn More

📖 **Full Documentation** in `docs/` folder:
- [README.md](README.md) - Complete hardware and software guide
- [CAN_Protocol_Spec.md](docs/CAN_Protocol_Spec.md) - OBD-II frame details
- [Testing_Guide.md](docs/Testing_Guide.md) - Validation procedures

### Customize

🔧 **Edit Configuration** in `Core/Inc/ecu_config.h`:
- Change CAN baud rate
- Adjust sensor ranges
- Enable debug features
- Modify timing parameters

### Experiment

🚀 **Try These**:
- Connect real OBD-II scan tool (Torque app, ScanXL, etc.)
- Add more sensors (ADC channels available)
- Log data to SD card (SPI interface free)
- Build PC dashboard app to display data

---

## Support

**Need Help?**

1. Check [Setup_Checklist.md](docs/Setup_Checklist.md) for detailed troubleshooting
2. Review [Testing_Guide.md](docs/Testing_Guide.md) for validation procedures
3. Open GitHub Issue with:
   - Photos of your setup
   - Description of problem
   - What you've tried

**Want to Contribute?**

See [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

---

## Summary

✅ **You now have a working ECU simulator!**

**It can**:
- Simulate 6 automotive sensors
- Communicate via OBD-II/CAN bus
- Display real-time data on LCD
- Respond to scan tools like a real car

**Use it for**:
- Learning automotive protocols
- Testing OBD-II software
- Building custom dashboards
- Education and demonstration

---

**Enjoy your ECU Simulator!** 🚗⚡

For questions or feedback, open an issue or discussion on GitHub.
