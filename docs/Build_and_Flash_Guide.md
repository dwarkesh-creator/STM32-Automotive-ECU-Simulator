# Build and Flash Guide

Quick reference for compiling and deploying the ECU Simulator firmware.

## Prerequisites

### Software
- **STM32CubeIDE** 1.13.0+ (recommended) - [Download](https://www.st.com/en/development-tools/stm32cubeide.html)
- **OR** ARM GCC Toolchain + Make + OpenOCD for command-line builds

### Hardware
- STM32F103C8T6 development board (Blue Pill or equivalent)
- ST-Link V2 programmer
- USB cable for ST-Link
- Assembled ECU simulator PCB or breadboard

---

## Method 1: STM32CubeIDE (GUI)

### Import Project

1. **Launch STM32CubeIDE**
2. **File → Open Projects from File System**
3. **Directory**: Browse to `ECU-Simulator-main` folder
4. **Finish**

### Build

1. **Project → Build All** (or press `Ctrl+B`)
2. Wait for compilation (30-60 seconds)
3. Check console for "Build Finished. 0 errors, 0 warnings"

**Output**: `Debug/ECU-Simulator.elf` and `.bin` files created

### Flash

1. **Connect ST-Link** to SWD pins:
   - SWDIO → PA13
   - SWCLK → PA14
   - GND → GND
   - 3.3V → 3.3V (optional, for power)

2. **Run → Debug** (F11) or **Run → Run** (Ctrl+F11)

3. **First time**: Select "STM32 Cortex-M C/C++ Application"

4. Firmware auto-flashes and starts

### Debugging

- **Set breakpoint**: Double-click line number gutter
- **Run to breakpoint**: F8
- **Step over**: F6
- **Step into**: F5
- **Resume**: F8

---

## Method 2: Command Line (ARM GCC + OpenOCD)

### Build

```bash
cd ECU-Simulator-main
make clean
make all -j4
```

**Output**: `build/ECU-Simulator.elf`

### Flash via OpenOCD

```bash
openocd -f interface/stlink.cfg -f target/stm32f1x.cfg \
        -c "program build/ECU-Simulator.elf verify reset exit"
```

### Flash via ST-Link Utility (Windows)

1. Open **STM32 ST-LINK Utility**
2. **Target → Connect**
3. **File → Open** → Select `build/ECU-Simulator.bin`
4. **Target → Program & Verify**
5. Start Address: `0x08000000`
6. **Start**

---

## Method 3: STM32CubeProgrammer

### Install

Download from [STM32CubeProgrammer](https://www.st.com/en/development-tools/stm32cubeprog.html)

### Flash

**GUI Mode**:
1. Launch **STM32CubeProgrammer**
2. **Connect**: Select ST-LINK, click "Connect"
3. **Open file**: Browse to `.elf` or `.bin`
4. **Download**: Click "Start Programming"

**CLI Mode**:
```bash
STM32_Programmer_CLI -c port=SWD -w build/ECU-Simulator.elf -v -rst
```

---

## Troubleshooting

### "No ST-Link detected"
- Check USB cable connection
- Install ST-Link drivers (included with CubeIDE)
- Try different USB port
- Check ST-Link LED (should be solid/blinking red)

### "Error: libusb not found" (Linux)
```bash
sudo apt install libusb-1.0-0-dev
```

### "Target not found" / "Cannot connect"
- Verify SWD wiring (SWDIO, SWCLK, GND)
- Check BOOT0 pin (should be LOW for normal operation)
- Press RESET button on STM32 board
- Try reducing SWD clock speed in debug config

### "Flash write error"
- Erase chip first: OpenOCD `stm32f1x mass_erase 0`
- Check read protection is disabled
- Verify 3.3V power supply is stable

### Build errors
- Clean project: `make clean` or **Project → Clean**
- Check toolchain path in Makefile/IDE settings
- Ensure all source files are included
- Verify STM32 HAL library is present in `Drivers/`

---

## Verification After Flashing

1. **Power cycle** the board
2. **LCD should display**: 
   ```
   Capstone Project
    ECU Simulator
   ```
   Then show main menu

3. **PC13 LED** toggles on CAN activity
4. **Adjust potentiometers** → Menu values should change

5. **Connect CAN analyzer**:
   ```bash
   # Linux with SocketCAN
   cansend can0 7DF#0201050000000000
   candump can0
   # Should see: 7E8#03410500000000 or similar
   ```

---

## Advanced: Modifying and Rebuilding

### Change Configuration

Edit `Core/Inc/ecu_config.h`:
```c
#define CAN_BAUDRATE                250000  // Change to 250 kbps
#define MAIN_LOOP_PERIOD_MS         100     // Slower update rate
#define FEATURE_USB_DEBUG           1       // Enable debug output
```

Rebuild and flash.

### Add New PID

1. Define PID in `Core/Inc/obd.h`:
   ```c
   #define INTAKE_AIR_TEMP 0x0F
   ```

2. Add case in `Core/Src/obd.c` `ecu_send_respond()`:
   ```c
   case INTAKE_AIR_TEMP:
       TxData[2] = INTAKE_AIR_TEMP;
       TxData[3] = intake_air_temp_value;
       HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData, &TxMailbox);
       break;
   ```

3. Rebuild and test

---

## References

- **STM32CubeIDE User Guide**: Help → Help Contents → STM32CubeIDE
- **OpenOCD Documentation**: [openocd.org](http://openocd.org/documentation/)
- **ARM GCC Manual**: [gcc.gnu.org](https://gcc.gnu.org/onlinedocs/)
