# ECU Simulator Testing Guide

Comprehensive testing procedures for hardware and software validation.

## Table of Contents
1. [Hardware Tests](#hardware-tests)
2. [Sensor Input Tests](#sensor-input-tests)
3. [CAN Bus Tests](#can-bus-tests)
4. [LCD & Menu Tests](#lcd--menu-tests)
5. [OBD-II Protocol Tests](#obd-ii-protocol-tests)
6. [Performance Tests](#performance-tests)

---

## Hardware Tests

### Power Supply Test

**Equipment**: Multimeter

**Procedure**:
1. Connect 12V power supply (or 5V directly to STM32)
2. Measure voltages at test points:
   - LM7805 output: **5.0V ± 0.25V**
   - STM32 VDD pin: **3.3V ± 0.1V**
3. Check power LED illuminates
4. Measure current draw: **~100-150 mA @ 5V**

**Pass Criteria**: All voltages within tolerance, current < 200 mA

---

### GPIO Test (LED Blink)

**Equipment**: None (visual inspection)

**Procedure**:
1. Flash firmware
2. Observe PC13 LED (onboard)
3. Send CAN message or trigger encoder
4. LED should toggle

**Expected**: LED blinks on CAN TX/RX activity

---

## Sensor Input Tests

### ADC Continuity Test

**Equipment**: Multimeter in continuity mode

**Procedure**:
1. Power off board
2. Test each potentiometer wiper to STM32 pin:
   - Pot 1 wiper → PA4
   - Pot 2 wiper → PA5
   - Pot 3 wiper → PA6
   - Pot 4 wiper → PA7
   - Pot 5 wiper → PB0
   - Pot 6 wiper → PB1
3. Check 3.3V and GND rails to pots

**Pass Criteria**: Continuity present, no shorts between channels

---

### Potentiometer Range Test

**Equipment**: Multimeter (voltage mode)

**Procedure**:
1. Power on board
2. Measure voltage at each pot wiper (relative to GND):
   - Pot fully CCW: **0V - 0.1V**
   - Pot mid-position: **1.5V - 1.7V**
   - Pot fully CW: **3.2V - 3.3V**

**Pass Criteria**: Full 0-3.3V swing with smooth transition

---

### ADC Value Verification

**Equipment**: Debugger or serial terminal

**Procedure**:
1. Flash firmware with debug enabled
2. Set breakpoint in `ecu_scale_analog_value()`
3. Observe `adcScanValue[]` array:
   - Pot fully CCW: **0 - 50**
   - Pot mid-position: **1900 - 2200**
   - Pot fully CW: **4045 - 4095**

**Pass Criteria**: ADC tracks pot position, minimal noise (±5 counts)

---

## CAN Bus Tests

### CAN Physical Layer Test

**Equipment**: Oscilloscope (2 channels)

**Procedure**:
1. Connect CH1 to CANH, CH2 to CANL (both relative to GND)
2. Send CAN frame from diagnostic tool
3. Measure:
   - **Differential voltage** (recessive): **0V ± 0.5V** (both ~2.5V)
   - **Differential voltage** (dominant): **2V ± 0.5V** (CANH ~3.5V, CANL ~1.5V)
   - **Bit rate**: 500 kbps (2 µs per bit)

**Expected Waveform**:
```
CANH:    3.5V ______    ______
                   |____|
                   
CANL:    1.5V ______    ______
                   |____|
                   
Diff:     ~2V  (dominant bits)
```

**Pass Criteria**: Clean transitions, correct voltage levels, 120Ω termination

---

### CAN Loopback Test

**Equipment**: CAN analyzer or second ECU simulator

**Procedure**:
1. Connect both devices to CAN bus with 120Ω termination
2. Send request from analyzer:
   ```
   cansend can0 7DF#0201050000000000
   ```
3. Observe response:
   ```
   7E8  [8]  03 41 05 XX 00 00 00 00
   ```
4. Verify XX changes when coolant pot adjusted

**Pass Criteria**: Response received within 50 ms, data matches pot position

---

### CAN Timing Test

**Equipment**: CANalyzer or SocketCAN tools

**Procedure**:
1. Send 100 requests at 10 Hz rate
2. Measure response times:
   - **P2CAN_Server**: Time from request to response < **50 ms**
   - **Average latency**: < **5 ms**
3. Check for missed responses (should be 0%)

**Pass Criteria**: 100% response rate, all responses < 50 ms

---

## LCD & Menu Tests

### LCD Communication Test

**Equipment**: Visual inspection

**Procedure**:
1. Power on simulator
2. Verify startup message displays:
   ```
   Capstone Project
    ECU Simulator
   ```
3. Wait 2 seconds → Main menu appears:
   ```
   >PIDs SUPPORT
    SHOW CUR DATA
   ```

**Pass Criteria**: Clear text, no missing characters, proper cursor position

---

### Rotary Encoder Test

**Equipment**: None (user interaction)

**Test Steps**:

| Action | Expected Result |
|--------|-----------------|
| Rotate encoder CW | Cursor moves down menu |
| Rotate encoder CCW | Cursor moves up menu |
| Rotate past last item | Wraps to first item |
| Press button | Enters submenu |
| Press button again | Returns to main menu |

**Pass Criteria**: All transitions work smoothly, no skipped detents

---

### Menu Navigation Test

**Procedure**:
1. Navigate to "SHOW CUR DATA"
2. Press button to enter
3. Rotate encoder through all 6 sensors:
   - Engine Cool Temp
   - Engine Speed
   - Vehicle Speed
   - MAF Sensor
   - Throttle
   - O2 Voltage
4. Adjust pots → Values update in real-time
5. Press button → Return to main menu

**Pass Criteria**: All sensors display, values update at ~10 Hz

---

## OBD-II Protocol Tests

### Mode 01 (Current Data) Test

**Equipment**: OBD-II scan tool or PC software (Torque, ScanXL, etc.)

| PID | Description | Test Procedure | Expected Value |
|-----|-------------|----------------|----------------|
| 0x00 | Supported PIDs | Request once | Bitmap: C8 19 B0 00 |
| 0x05 | Coolant Temp | Adjust pot 1 | Range: -40°C to 215°C |
| 0x0C | Engine RPM | Adjust pot 2 | Range: 0 to 16383 RPM |
| 0x0D | Vehicle Speed | Adjust pot 3 | Range: 0 to 255 km/h |
| 0x10 | MAF | Adjust pot 4 | Range: 0 to 655 g/s |
| 0x11 | Throttle | Adjust pot 5 | Range: 0 to 100% |
| 0x14 | O2 Voltage | Adjust pot 6 | Range: 0 to 1.275V |

**Pass Criteria**: All PIDs respond, values match pot position ±5%

---

### Mode 03 (DTCs) Test

**Procedure**:

**Test 1 - No DTCs**:
1. Clear DTCs (Mode 04)
2. Read DTCs (Mode 03)
3. Expected response: `7E8  [3]  02 43 00` (0 codes)

**Test 2 - With DTCs**:
1. Set `ecuDTC = 1` in code and reflash
2. Read DTCs
3. Expected response: `7E8  [7]  06 43 02 01 01 01 16 00`
4. Decode: P0101, P0116
5. PA3 LED should illuminate

**Pass Criteria**: DTC count and codes match, LED indicates fault

---

### Mode 04 (Clear DTCs) Test

**Procedure**:
1. With DTCs present (Mode 03 shows codes)
2. Send Mode 04 command:
   ```
   7DF  [2]  01 04
   ```
3. Expected response: `7E8  [2]  00 44`
4. Re-read DTCs (Mode 03) → Should show 0 codes
5. PA3 LED should turn off

**Pass Criteria**: DTCs cleared, LED off, Mode 03 returns 00

---

## Performance Tests

### Main Loop Timing Test

**Equipment**: Logic analyzer or oscilloscope

**Procedure**:
1. Add GPIO toggle at start/end of main loop:
   ```c
   while (1) {
       HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
       // ... main loop code ...
       HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
       HAL_Delay(50);
   }
   ```
2. Measure pulse width and period on PA8

**Expected**:
- Pulse width: **~10 ms** (processing time)
- Period: **50 ms** (20 Hz loop rate)

**Pass Criteria**: Period = 50 ms ± 2 ms, jitter < 1 ms

---

### CAN Bus Load Test

**Equipment**: CANalyzer or Busmaster

**Procedure**:
1. Send requests for all 6 PIDs at 10 Hz (60 msgs/sec)
2. Monitor bus load over 60 seconds
3. Check for:
   - Bus off errors
   - Retransmissions
   - Dropped frames

**Expected Bus Load**: < 1%

**Pass Criteria**: 0 errors, all frames acknowledged

---

### ADC Noise Test

**Equipment**: Debugger, multimeter

**Procedure**:
1. Set pot to mid-position (secure with tape)
2. Record 100 ADC samples via debugger
3. Calculate:
   - Mean: μ
   - Standard deviation: σ
4. Measure actual voltage with multimeter

**Expected**:
- ADC mean within ±10 counts of (Vmeasured / 3.3) × 4095
- Standard deviation < 5 counts

**Pass Criteria**: σ < 5 counts (clean signal, minimal noise)

---

## Acceptance Criteria Summary

| Test Category | Pass/Fail Criteria |
|---------------|-------------------|
| Power Supply | ✅ 3.3V ± 0.1V, 5V ± 0.25V |
| ADC Inputs | ✅ 0-4095 range, σ < 5 counts |
| CAN Physical | ✅ 2V differential, clean waveforms |
| CAN Protocol | ✅ 100% response rate, < 50 ms latency |
| LCD Display | ✅ All characters visible, no artifacts |
| Menu Navigation | ✅ All transitions work, no freezes |
| OBD-II Mode 01 | ✅ All 6 PIDs respond correctly |
| OBD-II Mode 03/04 | ✅ DTCs read/clear successfully |
| Timing | ✅ 50 ms loop period ± 2 ms |

---

## Troubleshooting Failed Tests

### ADC values stuck at 0 or 4095
- Check pot wiring (may be reversed or shorted)
- Verify 3.3V rail voltage
- Test pot with multimeter (should be 10kΩ)

### CAN no response
- Verify TJA1050 power (5V on pins 3, 8)
- Check termination resistor (120Ω)
- Confirm STM32 CAN TX/RX pins not swapped
- Test with CAN loopback mode first

### LCD blank or garbled
- Check I2C address (try 0x27 or 0x3F)
- Verify I2C SCL/SDA wiring
- Test I2C with scanner (should detect device)
- Check contrast pot on LCD module

### Menu not responding to encoder
- Verify TIM2 encoder mode enabled
- Check Phase A/B wiring (PA0/PA1)
- Test encoder with multimeter (resistance changes)
- Reduce debounce delay in code

---

## Test Report Template

```
ECU SIMULATOR TEST REPORT
=========================
Date: __________
Tester: __________
Board S/N: __________

[ ] Power Supply Test - PASS / FAIL
    Notes: _________________________

[ ] ADC Range Test - PASS / FAIL
    Notes: _________________________

[ ] CAN Physical Test - PASS / FAIL
    Notes: _________________________

[ ] CAN Protocol Test - PASS / FAIL
    Response rate: _____%

[ ] LCD Display Test - PASS / FAIL
    Notes: _________________________

[ ] Menu Navigation Test - PASS / FAIL
    Notes: _________________________

[ ] OBD-II Mode 01 Test - PASS / FAIL
    PIDs tested: ____________________

[ ] OBD-II Mode 03/04 Test - PASS / FAIL
    DTCs: ___________________________

[ ] Performance Test - PASS / FAIL
    Loop period: _____ ms

OVERALL RESULT: PASS / FAIL

Signature: __________
```

---

**Document Version**: 1.0  
**Test Suite Version**: 1.0  
**Last Updated**: 2024
