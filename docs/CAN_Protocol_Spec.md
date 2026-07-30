# CAN Bus Protocol Specification
## ECU Simulator - OBD-II Implementation

**Document Version**: 1.0  
**Protocol Standard**: ISO 15765-4 (CAN for OBD-II)  
**Last Updated**: 2024

---

## Table of Contents
1. [Overview](#overview)
2. [Physical Layer](#physical-layer)
3. [Data Link Layer](#data-link-layer)
4. [Application Layer - OBD-II](#application-layer---obd-ii)
5. [Supported Services](#supported-services)
6. [PID Definitions](#pid-definitions)
7. [Example Transactions](#example-transactions)
8. [Timing Requirements](#timing-requirements)
9. [Error Handling](#error-handling)

---

## Overview

This ECU simulator implements a subset of the OBD-II protocol over CAN bus (ISO 15765-4). It responds to diagnostic requests from OBD-II scan tools and provides real-time simulated sensor data.

### Key Features
- **Standard 11-bit CAN identifiers**
- **500 kbps baud rate** (configurable)
- **ISO 15765-4 compliant** frame format
- **OBD-II Modes 01-04** support
- **6 real-time sensor PIDs**

### Scope
This implementation covers:
- ✅ Mode 01: Current powertrain data
- ✅ Mode 02: Freeze frame data
- ✅ Mode 03: Stored diagnostic trouble codes
- ✅ Mode 04: Clear DTCs and stored values

Not implemented (future):
- ❌ Mode 05: O2 sensor monitoring
- ❌ Mode 06: On-board monitoring test results
- ❌ Mode 07: Pending DTCs
- ❌ Mode 09: Vehicle information

---

## Physical Layer

### CAN Bus Configuration

| Parameter | Value | Notes |
|-----------|-------|-------|
| **Topology** | Linear bus | Two-wire differential |
| **Voltage Levels** | CAN High: 3.5V (dominant)<br>CAN Low: 1.5V (dominant) | Recessive: both ~2.5V |
| **Termination** | 120Ω at each end | Required for signal integrity |
| **Max Bus Length** | ~40m at 500kbps | Longer at lower speeds |
| **Max Nodes** | 30 (practical limit) | Electrical loading constraint |

### Hardware Interface

**Transceiver**: TJA1050 High-speed CAN transceiver

```
STM32F103                TJA1050                 CAN Bus
┌─────────┐             ┌─────────┐             ┌──────────┐
│         │             │         │             │          │
│ PA12 TX ├────────────→│1 TXD    │             │          │
│         │             │         │             │          │
│ PA11 RX │←────────────┤4 RXD    │             │          │
│         │             │         │             │          │
│         │             │6 CANH   ├────────────→│ CAN H    │
│         │             │         │             │          │
│         │             │7 CANL   ├────────────→│ CAN L    │
│         │             │         │             │          │
└─────────┘             │8 VCC    │ +5V         └──────────┘
                        │2 GND    │ GND
                        │3 Vref   │ N/C
                        │5 Vio    │ +5V
                        └─────────┘
```

### Bit Timing Configuration

For **500 kbps** at **36 MHz APB1 clock**:

```c
hcan.Init.Prescaler = 4;              // TQ = 4 × (1/36MHz) = 111.11 ns
hcan.Init.SyncJumpWidth = CAN_SJW_1TQ;
hcan.Init.TimeSeg1 = CAN_BS1_15TQ;    // Prop_Seg + Phase_Seg1
hcan.Init.TimeSeg2 = CAN_BS2_2TQ;     // Phase_Seg2
```

**Bit Time Calculation**:
- Total bit time = 1 + TimeSeg1 + TimeSeg2 = 1 + 15 + 2 = **18 TQ**
- Baud rate = 36 MHz / (Prescaler × 18 TQ) = 36M / (4 × 18) = **500 kbps**
- Sample point = (1 + 15) / 18 = **88.9%**

### Alternative Baud Rates

| Speed | Prescaler | Bit Rate | Use Case |
|-------|-----------|----------|----------|
| 1000 kbps | 2 | 1 Mbps | High-speed automotive CAN |
| 500 kbps | 4 | 500 kbps | **Standard OBD-II** |
| 250 kbps | 8 | 250 kbps | Body control networks |
| 125 kbps | 16 | 125 kbps | Low-speed CAN |
| 100 kbps | 20 | 100 kbps | Legacy systems |

---

## Data Link Layer

### CAN Frame Format

Standard CAN 2.0A frame (11-bit identifier):

```
┌────────┬─────┬────┬────┬───────────────────────┬─────┬───┬─────┬───┐
│  SOF   │ ID  │RTR │IDE │  DLC  │    Data       │ CRC │ACK│ EOF │IFS│
│ 1 bit  │11bit│1bit│1bit│ 4 bit │  0-8 bytes    │15bit│2b │7bit │3b │
└────────┴─────┴────┴────┴───────┴───────────────┴─────┴───┴─────┴───┘
```

**Frame Components**:
- **SOF** (Start of Frame): 1 dominant bit
- **ID** (Identifier): 11-bit message priority/address
- **RTR** (Remote Transmission Request): 0 for data frame
- **IDE** (Identifier Extension): 0 for standard frame
- **DLC** (Data Length Code): Number of data bytes (0-8)
- **Data**: Payload (0-8 bytes)
- **CRC** (Cyclic Redundancy Check): Error detection
- **ACK** (Acknowledge): Receiver acknowledgment
- **EOF** (End of Frame): 7 recessive bits
- **IFS** (Interframe Space): Minimum gap between frames

### OBD-II CAN Identifiers

| ID (Hex) | ID (Dec) | Direction | Description |
|----------|----------|-----------|-------------|
| **0x7DF** | 2015 | Tool → ECU | Functional request (broadcast) |
| **0x7E0** | 2016 | Tool → ECU | Physical request to ECU #0 |
| **0x7E8** | 2024 | ECU → Tool | Response from ECU #0 |
| **0x7E1** | 2017 | Tool → ECU | Physical request to ECU #1 |
| **0x7E9** | 2025 | ECU → Tool | Response from ECU #1 |
| ... | ... | ... | ... |
| **0x7E7** | 2023 | Tool → ECU | Physical request to ECU #7 |
| **0x7EF** | 2031 | ECU → Tool | Response from ECU #7 |

**This simulator responds to**:
- **Request ID**: `0x7DF` (functional broadcast)
- **Response ID**: `0x7E8` (ECU #0)

### CAN Filter Configuration

The ECU simulator accepts all messages (promiscuous mode):

```c
CAN_FilterTypeDef canfilterconfig;
canfilterconfig.FilterActivation = CAN_FILTER_ENABLE;
canfilterconfig.FilterBank = 10;
canfilterconfig.FilterFIFOAssignment = CAN_FILTER_FIFO0;
canfilterconfig.FilterIdHigh = 0x0000;
canfilterconfig.FilterIdLow = 0x0000;
canfilterconfig.FilterMaskIdHigh = 0x0000;  // Accept all
canfilterconfig.FilterMaskIdLow = 0x0000;   // Accept all
canfilterconfig.FilterMode = CAN_FILTERMODE_IDMASK;
canfilterconfig.FilterScale = CAN_FILTERSCALE_32BIT;
```

To filter only OBD-II requests (`0x7DF`):
```c
canfilterconfig.FilterIdHigh = (0x7DF << 5);      // Standard ID in upper 11 bits
canfilterconfig.FilterMaskIdHigh = (0x7FF << 5);  // Exact match
```

---

## Application Layer - OBD-II

### ISO 15765-4 Frame Structure

OBD-II uses **Single Frame** messages (≤7 data bytes):

```
Byte 0: Length (number of valid data bytes)
Byte 1: Service ID (Mode)
Byte 2: PID (Parameter ID)
Byte 3-7: Data (varies by PID)
```

**Example - Request coolant temperature**:
```
CAN ID: 0x7DF
Data:   [02 01 05 00 00 00 00 00]
         ││ │  │  └──┴──┴──┴──┴─ Padding (ignored)
         ││ │  └─────────────── PID: 0x05 (Coolant temp)
         ││ └────────────────── Mode: 0x01 (Current data)
         │└─────────────────── Length: 2 bytes (Mode + PID)
         └──────────────────── Byte index
```

**Response**:
```
CAN ID: 0x7E8
Data:   [03 41 05 4B 00 00 00 00]
         ││ │  │  │  └──┴──┴──┴─ Padding
         ││ │  │  └──────────── Data A: 0x4B (75 decimal)
         ││ │  └─────────────── PID: 0x05
         ││ └────────────────── Response Mode: 0x41 (0x01 + 0x40)
         │└─────────────────── Length: 3 bytes
         └──────────────────── Byte index

Decoded value: 75 - 40 = 35°C
```

### Service (Mode) Format

| Mode | Response | Name | Description |
|------|----------|------|-------------|
| 0x01 | 0x41 | Current Data | Real-time sensor values |
| 0x02 | 0x42 | Freeze Frame | Snapshot at DTC occurrence |
| 0x03 | 0x43 | Stored DTCs | Retrieve diagnostic codes |
| 0x04 | 0x44 | Clear DTCs | Erase codes and reset MIL |

**Response Mode** = Request Mode + 0x40

---

## Supported Services

### Mode 01: Show Current Data

Returns real-time sensor values.

**Request Format**:
```
[Length=02, Mode=01, PID, 00, 00, 00, 00, 00]
```

**Response Format**:
```
[Length, 41, PID, Data_A, Data_B, ...]
```

**Supported PIDs** (see next section for details):
- `0x00`: Supported PIDs [01-20]
- `0x01`: Monitor status since DTCs cleared
- `0x05`: Engine coolant temperature
- `0x0C`: Engine RPM
- `0x0D`: Vehicle speed
- `0x10`: MAF air flow rate
- `0x11`: Throttle position
- `0x14`: O2 sensor voltage (Bank 1, Sensor 1)

### Mode 02: Show Freeze Frame Data

Returns snapshot of sensor values at the time a DTC was set.

**Request**:
```
[02, 02, Frame#, 00, 00, 00, 00, 00]
```

**Response** (Simplified - returns fixed values):
```
[06, 42, 02, C8, 19, B0, 00, 00]
```

### Mode 03: Show Stored DTCs

Returns active diagnostic trouble codes.

**Request**:
```
[01, 03, 00, 00, 00, 00, 00, 00]
```

**Response (No DTCs)**:
```
[02, 43, 00, 00, 00, 00, 00, 00]
     ││ └─ Number of DTCs = 0
     │└─── Response mode
     └──── Length
```

**Response (With DTCs)**:
```
[06, 43, 02, 01, 01, 01, 16, 00]
     ││ │  │  │  │  │
     ││ │  └──┴─ DTC 1: 0x0101 = P0101 (MAF fault)
     ││ │     └──┴─ DTC 2: 0x0116 = P0116 (Coolant temp fault)
     ││ └─ Number of DTCs = 2
     │└─── Response mode
     └──── Length
```

**DTC Encoding**:
- **First byte**: `AB` where `A` = type, `B` = first digit
  - Type: 0=P (Powertrain), 1=C (Chassis), 2=B (Body), 3=U (Network)
- **Second byte**: `CD` = remaining three digits

Example: `0x0101` decodes to:
- `0x01`: Type 0 (P), first digit 1 → **P01**
- `0x01`: Remaining digits 01 → **P0101**

### Mode 04: Clear DTCs and Stored Values

Clears all diagnostic trouble codes and resets MIL (Malfunction Indicator Lamp).

**Request**:
```
[01, 04, 00, 00, 00, 00, 00, 00]
```

**Response**:
```
[00, 44, 00, 00, 00, 00, 00, 00]
     │
     └─── Response mode (no additional data)
```

**Side Effects**:
- Clears `ecuDTC` flag
- Turns off DTC indicator LED (PA3)

---

## PID Definitions

### PID 0x00: Supported PIDs [01-20]

**Request**: `[02, 01, 00, 00, 00, 00, 00, 00]`  
**Response**: `[06, 41, 00, C8, 19, B0, 00, 00]`

**Decoding the bitmap**:
```
Data bytes: C8    19    B0    00
Binary:     1100  0001  1011  0000
            1000  1001  0000  0000

Bit positions (1 = supported):
  Byte 1 (C8 = 0xC8): Bits 1, 2, 7, 8
  Byte 2 (19 = 0x19): Bits 9, 12, 13
  Byte 3 (B0 = 0xB0): Bits 17, 18, 20, 21
  Byte 4: None

Supported PIDs: 01, 05, 0C, 0D, 10, 11, 14
```

### PID 0x01: Monitor Status

**Request**: `[02, 01, 01, 00, 00, 00, 00, 00]`  
**Response**: `[05, 41, 01, E8, 07, FF, 00, 00]`

Returns emissions-related monitoring status.

### PID 0x05: Engine Coolant Temperature

**Request**: `[02, 01, 05, 00, 00, 00, 00, 00]`  
**Response**: `[03, 41, 05, A, 00, 00, 00, 00]`

**Formula**: `Temperature (°C) = A - 40`  
**Range**: -40°C to 215°C  
**Example**: `A=0x4B (75)` → `75 - 40 = 35°C`

### PID 0x0C: Engine RPM

**Request**: `[02, 01, 0C, 00, 00, 00, 00, 00]`  
**Response**: `[04, 41, 0C, A, B, 00, 00, 00]`

**Formula**: `RPM = ((A × 256) + B) / 4`  
**Range**: 0 to 16,383.75 RPM  
**Example**: `A=0x1F, B=0x40` → `((31 × 256) + 64) / 4 = 2000 RPM`

**Encoding**:
```c
uint16_t raw_value = rpm * 4;
TxData[3] = (raw_value >> 8) & 0xFF;  // High byte
TxData[4] = raw_value & 0xFF;          // Low byte
```

### PID 0x0D: Vehicle Speed

**Request**: `[02, 01, 0D, 00, 00, 00, 00, 00]`  
**Response**: `[03, 41, 0D, A, 00, 00, 00, 00]`

**Formula**: `Speed (km/h) = A`  
**Range**: 0 to 255 km/h  
**Example**: `A=0x50 (80)` → `80 km/h`

### PID 0x10: MAF Air Flow Rate

**Request**: `[02, 01, 10, 00, 00, 00, 00, 00]`  
**Response**: `[04, 41, 10, A, B, 00, 00, 00]`

**Formula**: `MAF (g/s) = ((A × 256) + B) / 100`  
**Range**: 0 to 655.35 g/s  
**Example**: `A=0x13, B=0x88` → `((19 × 256) + 136) / 100 = 50.00 g/s`

### PID 0x11: Throttle Position

**Request**: `[02, 01, 11, 00, 00, 00, 00, 00]`  
**Response**: `[03, 41, 11, A, 00, 00, 00, 00]`

**Formula**: `Throttle (%) = (A × 100) / 255`  
**Range**: 0 to 100%  
**Example**: `A=0x80 (128)` → `(128 × 100) / 255 = 50.2%`

### PID 0x14: O2 Sensor Voltage (Bank 1, Sensor 1)

**Request**: `[02, 01, 14, 00, 00, 00, 00, 00]`  
**Response**: `[04, 41, 14, A, B, 00, 00, 00]`

**Formula**: `Voltage (V) = A / 200` (Byte B is short-term fuel trim)  
**Range**: 0 to 1.275V  
**Example**: `A=0xB4 (180)` → `180 / 200 = 0.90V`

---

## Example Transactions

### Example 1: Read Engine RPM (2000 RPM)

**1. Diagnostic tool sends request**:
```
CAN Frame:
  ID:  0x7DF
  DLC: 8
  Data: [02 01 0C 00 00 00 00 00]
```

**2. ECU receives in callback**:
```c
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan) {
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData);
    if (RxHeader.StdId == 0x7DF) {
        ecu_send_respond();
    }
}
```

**3. ECU processes request**:
```c
// In ecu_send_respond():
if (RxData[1] == MODE1 && RxData[2] == ENGINE_SPEED) {
    TxData[0] = 0x04;
    TxData[1] = MODE1_RESPONSE;  // 0x41
    TxData[2] = ENGINE_SPEED;    // 0x0C
    
    // Encode 2000 RPM: 2000 * 4 = 8000 = 0x1F40
    TxData[3] = (obd2_data.engine_speed & 0xFF00) >> 8;  // 0x1F
    TxData[4] = obd2_data.engine_speed & 0x00FF;         // 0x40
    
    HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData, &TxMailbox);
}
```

**4. ECU sends response**:
```
CAN Frame:
  ID:  0x7E8
  DLC: 8
  Data: [04 41 0C 1F 40 00 00 00]
```

**5. Tool decodes**:
```
RPM = ((0x1F × 256) + 0x40) / 4
    = ((31 × 256) + 64) / 4
    = (7936 + 64) / 4
    = 8000 / 4
    = 2000 RPM
```

### Example 2: Check for DTCs

**Request**:
```
ID: 0x7DF, Data: [01 03 00 00 00 00 00 00]
```

**Response (No DTCs)**:
```
ID: 0x7E8, Data: [02 43 00 00 00 00 00 00]
```

**Response (With 2 DTCs: P0101 and U0158)**:
```
ID: 0x7E8, Data: [06 43 02 01 01 01 16 00]
                          │  └──┴─ DTC1: 0x0101 = P0101
                          └─ 2 codes
                          
DTC Decoding:
  0x0101: 0=P (Powertrain), 101 = P0101 (MAF Sensor Range/Performance)
  0x0116: 0=P, 116 = P0116 (Coolant Temp Sensor Range)
  
  Note: Actual DTCs are 0x0101 and 0x0116 (not U0158 as comment states)
```

### Example 3: Clear DTCs

**Request**:
```
ID: 0x7DF, Data: [01 04 00 00 00 00 00 00]
```

**Response**:
```
ID: 0x7E8, Data: [00 44 00 00 00 00 00 00]
```

**Side Effect**: `ecuDTC` variable set to 0, PA3 LED turns off

---

## Timing Requirements

### Response Timing (ISO 15765-4)

| Event | Maximum Time | Notes |
|-------|-------------|-------|
| **P2CAN_Server** | 50 ms | Time from request to first response |
| **P2CAN_Server_max** | 5000 ms | Extended timeout (not used here) |
| **Inter-frame delay** | 0-127 ms | Between consecutive frames (multi-frame only) |

**Implementation**: This simulator responds immediately (< 1 ms typical) due to interrupt-driven CAN reception.

### Main Loop Timing

```c
while (1) {
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adcScanValue, 6);
    while (!adcConvCompleted);  // Wait for ADC conversion (~150 µs)
    adcConvCompleted = 0;
    ecu_scale_analog_value();   // Scale values (~50 µs)
    
    // Menu processing (~10 ms with LCD delays)
    if (stateMenu == 0) loop_menu();
    else setting_value(menuMainCnt);
    
    HAL_Delay(50);  // 50 ms cycle time
}
```

**Total loop period**: ~50 ms (20 Hz sensor update rate)

---

## Error Handling

### CAN Bus Errors

The STM32 CAN peripheral automatically handles:
- **Bit errors**: Monitors transmitted bits vs. bus level
- **Stuff errors**: Missing/extra stuff bits
- **CRC errors**: Frame corruption detection
- **Form errors**: Invalid frame format
- **ACK errors**: No acknowledgment received

**Error recovery**: Automatic retransmission with exponential back-off.

### Application-Level Errors

**Unsupported PID**: No response sent (scan tool will timeout)

**Invalid Mode**: No response sent

**Mailbox full**: 
```c
if (HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData, &TxMailbox) != HAL_OK) {
    // Message not sent - mailbox full or CAN bus off
}
```

### Diagnostic Trouble Codes (DTCs)

**Simulated DTCs**:
- **P0101**: MAF Sensor Circuit Range/Performance Problem
- **U0158**: Lost Communication With Head-Up Display (HUD) Control Module

**Trigger**: Set `ecuDTC = 1` in firmware or via external input.

**Clear**: Send Mode 04 command or reset MCU.

---

## Appendix: Full CAN Frame Examples

### Complete Transaction Trace

**Scenario**: Scan tool reads all 6 sensors

```
Time    ID    Data                                Description
-----   ----  ----------------------------------  ---------------------------------
0.000   7DF   [02 01 05 00 00 00 00 00]           Request: Coolant Temp
0.001   7E8   [03 41 05 4B 00 00 00 00]           Response: 35°C

0.050   7DF   [02 01 0C 00 00 00 00 00]           Request: Engine RPM
0.051   7E8   [04 41 0C 1F 40 00 00 00]           Response: 2000 RPM

0.100   7DF   [02 01 0D 00 00 00 00 00]           Request: Vehicle Speed
0.101   7E8   [03 41 0D 50 00 00 00 00]           Response: 80 km/h

0.150   7DF   [02 01 10 00 00 00 00 00]           Request: MAF
0.151   7E8   [04 41 10 13 88 00 00 00]           Response: 50.00 g/s

0.200   7DF   [02 01 11 00 00 00 00 00]           Request: Throttle
0.201   7E8   [03 41 11 80 00 00 00 00]           Response: 50.2%

0.250   7DF   [02 01 14 00 00 00 00 00]           Request: O2 Voltage
0.251   7E8   [04 41 14 B4 FF 00 00 00]           Response: 0.90V
```

---

## References

1. **ISO 15765-4:2016**: Road vehicles — Diagnostic communication over Controller Area Network (DoCAN)
2. **SAE J1979**: E/E Diagnostic Test Modes
3. **Wikipedia OBD-II PIDs**: https://en.wikipedia.org/wiki/OBD-II_PIDs
4. **CAN Specification 2.0**: Bosch, 1991
5. **STM32F1xx Reference Manual (RM0008)**: STMicroelectronics

---

**Document Status**: Complete  
**Reviewed By**: Firmware Team  
**Next Review**: 2025 Q1
