# ECU Simulator Architecture

**Document Version**: 1.0  
**Last Updated**: 2024

## Table of Contents
1. [System Overview](#system-overview)
2. [Software Architecture](#software-architecture)
3. [Module Descriptions](#module-descriptions)
4. [Data Flow](#data-flow)
5. [Interrupt Handling](#interrupt-handling)
6. [State Machines](#state-machines)
7. [Memory Map](#memory-map)
8. [Performance Analysis](#performance-analysis)

---

## System Overview

### High-Level Block Diagram

```
┌─────────────────────────────────────────────────────────────────┐
│                     STM32F103C8T6 ECU Simulator                 │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  ┌──────────┐   ┌──────────┐   ┌──────────┐   ┌──────────┐   │
│  │   ADC    │   │   CAN    │   │   I2C    │   │   TIM    │   │
│  │  Module  │   │  Module  │   │  Module  │   │  Module  │   │
│  └────┬─────┘   └────┬─────┘   └────┬─────┘   └────┬─────┘   │
│       │              │              │              │          │
│       └──────────────┼──────────────┼──────────────┘          │
│                      │              │                         │
│              ┌───────▼──────────────▼────────┐                │
│              │   OBD-II Protocol Handler     │                │
│              └───────┬───────────────────────┘                │
│                      │                                        │
│              ┌───────▼───────────────────────┐                │
│              │   Application State Machine   │                │
│              └───────┬───────────────────────┘                │
│                      │                                        │
│              ┌───────▼───────────────────────┐                │
│              │      Menu & Display System    │                │
│              └───────────────────────────────┘                │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘

External Interfaces:
  - 6 × Analog Potentiometers (Sensor Simulation)
  - CAN Bus (OBD-II Communication)
  - 16x2 LCD I2C Display
  - Rotary Encoder + Push Button
  - Status LEDs
```


### System Layers

| Layer | Components | Responsibility |
|-------|-----------|----------------|
| **Application** | `main.c`, `obd.c` | Business logic, OBD-II handling, menu state machine |
| **Middleware** | `lcd_i2c.c` menu functions | User interface, display management |
| **HAL Drivers** | `can.c`, `adc.c`, `tim.c`, `i2c.c` | Hardware abstraction, peripheral init |
| **HAL Library** | STM32F1xx HAL | Low-level register access, interrupt handlers |
| **Hardware** | STM32F103 peripherals | CAN, ADC, I2C, GPIO, Timers |

---

## Software Architecture

### Modular Design Principles

The firmware follows these design patterns:

1. **Hardware Abstraction**: HAL separates hardware details from application
2. **Single Responsibility**: Each module has one clear purpose
3. **Interrupt-Driven I/O**: Efficient event handling with minimal polling
4. **State Machine Control**: Menu and protocol handling use state machines
5. **Configuration Isolation**: Centralized config in `ecu_config.h`

### File Organization

```
Core/
├── Inc/
│   ├── main.h              # System-wide definitions, pin mappings
│   ├── ecu_config.h        # ⭐ NEW: Centralized configuration
│   ├── obd.h               # OBD-II protocol definitions & structures
│   ├── can.h               # CAN peripheral interface
│   ├── adc.h               # ADC interface & DMA
│   ├── lcd_i2c.h           # LCD driver & menu system
│   ├── tim.h               # Timer/encoder interface
│   └── [hal headers]       # STM32 HAL peripheral headers
│
└── Src/
    ├── main.c              # Entry point, main loop, init sequence
    ├── obd.c               # OBD-II frame parsing, response generation
    ├── can.c               # CAN init, filters, Tx/Rx callbacks
    ├── adc.c               # ADC init, DMA config, conversion callback
    ├── lcd_i2c.c           # LCD I2C driver, menu navigation logic
    ├── tim.c               # Timer/encoder init, rotary encoder reading
    └── [hal sources]       # MSP (MCU Support Package) init functions
```


---

## Module Descriptions

### 1. Main Application (`main.c`)

**Purpose**: System initialization and main control loop

**Key Functions**:
- `main()`: Entry point, peripheral initialization, infinite loop
- `SystemClock_Config()`: Configure 72 MHz system clock from 8 MHz HSE

**Initialization Sequence**:
```c
HAL_Init();                      // Initialize HAL library
SystemClock_Config();            // Setup 72 MHz clock
MX_GPIO_Init();                  // Configure GPIO pins
MX_DMA_Init();                   // Setup DMA for ADC
MX_CAN_Init();                   // Initialize CAN peripheral
MX_ADC1_Init();                  // Configure ADC1 with 6 channels
MX_I2C1_Init();                  // Setup I2C1 for LCD
MX_TIM2_Init();                  // Configure TIM2 for encoder

CAN_FilterConfig();              // Setup CAN acceptance filters
HAL_CAN_Start(&hcan);            // Start CAN peripheral
HAL_CAN_ActivateNotification();  // Enable RX interrupts
HAL_ADC_Start_DMA();             // Start continuous ADC with DMA
HAL_TIM_Encoder_Start_IT();      // Start encoder input capture

LCD_Init();                      // Initialize LCD display
// Display startup message
```

**Main Loop** (50 ms cycle):
```c
while (1) {
    // 1. Trigger ADC conversion
    HAL_ADC_Start_DMA(&hadc1, adcScanValue, 6);
    while (!adcConvCompleted);
    adcConvCompleted = 0;
    
    // 2. Scale ADC values to OBD-II format
    ecu_scale_analog_value();
    
    // 3. Handle menu navigation or display
    if (stateMenu == 0) {
        loop_menu();          // Main menu navigation
    } else {
        setting_value();      // Display selected sensor value
    }
    
    // 4. Delay for consistent loop timing
    HAL_Delay(50);
}
```


### 2. OBD-II Protocol Handler (`obd.c`)

**Purpose**: Implement OBD-II request/response protocol

**Key Data Structures**:
```c
typedef struct {
    int16_t  engine_coolant_temp;  // Raw OBD value (A-40 format)
    uint16_t engine_speed;          // Raw OBD value (RPM × 4)
    uint16_t vehicle_speed;         // km/h
    uint16_t maf_sensor;            // g/s × 100
    uint16_t throttle;              // Percentage × 2.55
    int16_t  o2_voltage;            // Voltage × 200
} OBD2Data;

typedef struct {
    int16_t  engine_coolant_temp;  // Decoded °C
    uint16_t engine_speed;          // Decoded RPM
    uint16_t vehicle_speed;         // km/h
    uint16_t maf_sensor;            // Decoded g/s
    uint16_t throttle;              // Decoded %
    float    o2_voltage;            // Decoded V
} ECUValue;
```

**Key Functions**:

- **`ecu_scale_analog_value()`**: Convert 12-bit ADC to OBD-II format
  ```c
  obd2_data.engine_coolant_temp = map(adcScanValue[0], 0, 4095, 0, 0xFF);
  obd2_data.engine_speed = map(adcScanValue[1], 0, 4095, 0, 0xFFFF);
  // ... repeat for all 6 sensors
  ```

- **`ecu_send_respond()`**: Parse CAN request, build OBD-II response
  ```c
  if (RxData[1] == MODE1) {
      switch (RxData[2]) {
          case ENGINE_SPEED:
              TxData[0] = 0x04;  // Length
              TxData[1] = MODE1_RESPONSE;  // 0x41
              TxData[2] = ENGINE_SPEED;
              TxData[3] = (obd2_data.engine_speed >> 8) & 0xFF;
              TxData[4] = obd2_data.engine_speed & 0xFF;
              HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData, &TxMailbox);
              break;
      }
  }
  ```

- **`ecu_display_LCD()`**: Decode OBD values for LCD display
- **`display_ecu_value()`**: Format sensor value with units


### 3. CAN Bus Driver (`can.c`)

**Purpose**: CAN peripheral configuration and message handling

**Configuration**:
- Baud rate: 500 kbps (configurable via `CAN_SetBaudRate()`)
- Mode: Normal (not loopback or silent)
- Filters: Accept all messages (0x000 mask)

**Key Functions**:

- **`MX_CAN_Init()`**: Configure CAN bit timing
  ```c
  hcan.Init.Prescaler = 4;             // 500 kbps @ 36 MHz APB1
  hcan.Init.TimeSeg1 = CAN_BS1_15TQ;
  hcan.Init.TimeSeg2 = CAN_BS2_2TQ;
  ```

- **`CAN_FilterConfig()`**: Setup message acceptance filters
  ```c
  canfilterconfig.FilterMode = CAN_FILTERMODE_IDMASK;
  canfilterconfig.FilterIdHigh = 0x0000;
  canfilterconfig.FilterMaskIdHigh = 0x0000;  // Accept all IDs
  ```

- **`HAL_CAN_RxFifo0MsgPendingCallback()`**: Interrupt handler for RX
  ```c
  void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan) {
      HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);  // Activity indicator
      HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData);
      
      if (RxHeader.StdId == 0x7DF) {  // OBD-II request
          ecu_send_respond();
      }
  }
  ```

**Frame Format**:
- Standard 11-bit identifier (CAN 2.0A)
- Data frames only (RTR = 0)
- DLC = 8 bytes (fixed for OBD-II)

### 4. ADC Driver (`adc.c`)

**Purpose**: Analog-to-digital conversion via DMA

**Configuration**:
- 12-bit resolution (0-4095)
- 6 channels in scan mode
- DMA circular buffer for continuous conversion
- Sampling time: 239.5 cycles per channel

**Key Functions**:

- **`MX_ADC1_Init()`**: Configure ADC channels
  ```c
  hadc1.Init.ScanConvMode = ADC_SCAN_ENABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.NbrOfConversion = 6;
  
  // Configure each channel (CH4-CH9)
  ```

- **`HAL_ADC_ConvCpltCallback()`**: DMA conversion complete
  ```c
  void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc) {
      adcConvCompleted = 1;  // Signal main loop
  }
  ```

**DMA Flow**:
```
ADC1 → DMA1_Channel1 → adcScanValue[6] array
                        ↓
                    Callback sets flag
                        ↓
                  Main loop processes
```


### 5. LCD Menu System (`lcd_i2c.c`)

**Purpose**: I2C LCD driver and user interface menu

**LCD Communication** (4-bit mode via PCF8574 I2C expander):
```c
void LCD_Send_Cmd(char cmd) {
    // Split 8-bit command into two 4-bit nibbles
    data_u = (cmd & 0xf0);
    data_l = ((cmd << 4) & 0xf0);
    
    // Send upper nibble with enable pulse
    data_t[0] = data_u | 0x0C;  // EN=1, RS=0
    data_t[1] = data_u | 0x08;  // EN=0, RS=0
    
    // Send lower nibble with enable pulse
    data_t[2] = data_l | 0x0C;
    data_t[3] = data_l | 0x08;
    
    HAL_I2C_Master_Transmit(&hi2c1, SLAVE_ADDRESS_LCD, data_t, 4, 100);
}
```

**Menu State Machine**:
```
┌─────────────┐
│ Main Menu   │  stateMenu = 0
│ (scrolling) │
└──────┬──────┘
       │ Button Press
       ▼
┌─────────────┐
│ Submenu     │  stateMenu = 1
│ (display    │
│  values)    │
└──────┬──────┘
       │ Button Press
       ▼
   (back to main)
```

**Key Functions**:
- **`loop_menu()`**: Handle encoder rotation in main menu
- **`update_menu()`**: Redraw menu with cursor position
- **`setting_value()`**: Display selected sensor reading
- **`push_button_menu()`**: Handle state transitions

**Menu Items**:
1. PIDs SUPPORT → Shows supported OBD PIDs (Mode 01 Service 00)
2. SHOW CUR DATA → Real-time sensor values (6 options)
3. SHOW STORED DTC → Diagnostic trouble codes

### 6. Timer/Encoder Driver (`tim.c`)

**Purpose**: Rotary encoder input via timer quadrature decoder

**Configuration**:
- TIM2 in encoder mode (counts A/B edges)
- Phase A: PA0 (TIM2_CH1)
- Phase B: PA1 (TIM2_CH2)
- Counter: 16-bit, wraps at 0xFFFF

**Key Function**:
```c
uint8_t rotary_encoder_value(void) {
    int32_t current_count = __HAL_TIM_GET_COUNTER(&htim2);
    
    if (current_count > last_encoder_count) {
        encoder_count++;  // Clockwise
    } else if (current_count < last_encoder_count) {
        encoder_count--;  // Counter-clockwise
    }
    
    last_encoder_count = current_count;
    HAL_Delay(50);  // Debounce
    return encoder_count;
}
```


---

## Data Flow

### Sensor Data Pipeline

```
Potentiometers → ADC Channels → DMA Buffer → Scaling → OBD-II Format → CAN TX
     (0-3.3V)    (12-bit RAW)   adcScanValue[]  (map)   obd2_data     (TxData)
                                                                           ↓
                                                                      Scan Tool
```

**Step-by-Step**:
1. **ADC Conversion**: Hardware samples 6 channels sequentially
2. **DMA Transfer**: Results stored in `adcScanValue[6]` array automatically
3. **Callback Trigger**: `HAL_ADC_ConvCpltCallback()` sets flag
4. **Main Loop Processing**: 
   - Calls `ecu_scale_analog_value()`
   - Maps 0-4095 to OBD-II range per sensor
5. **CAN Request**: Scan tool sends Mode 01 request
6. **Response Generation**: `ecu_send_respond()` packages data into CAN frame
7. **Transmission**: HAL sends frame on CAN bus

### Menu Interaction Flow

```
Encoder Rotation → TIM2 Counter → rotary_encoder_value() → menuMainCnt
                                                                 ↓
                                                          update_menu()
                                                                 ↓
                                                          LCD Display

Button Press → GPIO Interrupt → stateMenu Toggle → Submenu/Exit
```

---

## Interrupt Handling

### Interrupt Priorities (NVIC)

| IRQ | Peripheral | Priority | Purpose |
|-----|-----------|----------|---------|
| `USB_LP_CAN1_RX0_IRQn` | CAN RX FIFO0 | 0 (highest) | CAN message received |
| `DMA1_Channel1_IRQn` | ADC DMA | 1 | ADC conversion complete |
| `TIM2_IRQn` | Timer 2 | 2 | Encoder overflow (optional) |

### CAN RX Interrupt Flow

```c
CAN Message Received
    ↓
USB_LP_CAN1_RX0_IRQHandler()  (HAL)
    ↓
HAL_CAN_IRQHandler(&hcan)
    ↓
HAL_CAN_RxFifo0MsgPendingCallback()  (user callback)
    ↓
Check message ID (0x7DF?)
    ↓
Call ecu_send_respond()
    ↓
Build response in TxData[]
    ↓
HAL_CAN_AddTxMessage()
    ↓
Return to main loop
```

**Timing**: Entire ISR executes in < 100 µs (minimal processing)

### ADC DMA Interrupt Flow

```c
ADC Conversion Sequence Complete (all 6 channels)
    ↓
DMA1_Channel1_IRQHandler()
    ↓
HAL_DMA_IRQHandler(&hdma_adc1)
    ↓
HAL_ADC_ConvCpltCallback()
    ↓
Set adcConvCompleted = 1
    ↓
Main loop wakes from while(!adcConvCompleted)
```


---

## State Machines

### Menu State Machine

```
State: stateMenu (0 or 1)

┌──────────────────────────────────────────────────┐
│ STATE 0: MAIN MENU                               │
│                                                  │
│  Actions:                                        │
│  - loop_menu() handles encoder input            │
│  - update_menu() displays menu items            │
│  - menuMainCnt tracks selected item (0-2)       │
│                                                  │
│  Transitions:                                    │
│  - Button press → STATE 1                       │
└──────────────────┬───────────────────────────────┘
                   │
                   ▼ Button Press
┌──────────────────────────────────────────────────┐
│ STATE 1: SUBMENU / VALUE DISPLAY                 │
│                                                  │
│  Actions:                                        │
│  - setting_value() handles encoder input        │
│  - update_setting_value() displays data         │
│  - optionSelect tracks PID (0-5) for Mode 1     │
│  - mode3Select tracks DTC (0-1) for Mode 3      │
│                                                  │
│  Transitions:                                    │
│  - Button press → STATE 0                       │
└──────────────────┬───────────────────────────────┘
                   │
                   ▼ Button Press
                  (loop)
```

### DTC State Machine

```
┌──────────────┐
│ ecuDTC = 0   │  No faults
│ (Normal)     │
└──────┬───────┘
       │ Fault detected (user sets ecuDTC = 1)
       │ or external trigger on PA2
       ▼
┌──────────────┐
│ ecuDTC = 1   │  Faults present
│ (DTC Active) │  PA3 LED ON
└──────┬───────┘
       │ Mode 04 Clear command received
       │ or system reset
       ▼
  (back to Normal)
```


---

## Memory Map

### Flash Memory (64 KB)

| Address Range | Size | Contents |
|--------------|------|----------|
| 0x0800_0000 - 0x0800_01FF | 512 B | Vector table, startup code |
| 0x0800_0200 - 0x0800_FFFF | ~63.5 KB | Firmware code & constants |

**Usage**:
- Code: ~40 KB (HAL + application)
- Const data: ~5 KB (strings, lookup tables)
- **Available**: ~19 KB for future features

### SRAM (20 KB)

| Section | Size | Contents |
|---------|------|----------|
| **BSS** | ~1 KB | Uninitialized global variables |
| **Data** | ~2 KB | Initialized global variables |
| **Heap** | ~2 KB | Dynamic memory (malloc, unused) |
| **Stack** | ~2 KB | Function call stack |
| **Peripherals** | ~1 KB | DMA buffers, CAN buffers |
| **Available** | ~12 KB | Future expansion |

**Key Variables**:
```c
uint16_t adcScanValue[6];        // 12 bytes
uint8_t TxData[8], RxData[8];    // 16 bytes
OBD2Data obd2_data;              // 12 bytes
ECUValue ecuValue;               // 14 bytes
char lcd_buffer[17];             // 17 bytes (menu strings)
```

### Peripheral Memory (APB1/APB2)

| Peripheral | Base Address | Clock Domain |
|-----------|--------------|--------------|
| CAN1 | 0x4000_6400 | APB1 (36 MHz) |
| I2C1 | 0x4000_5400 | APB1 (36 MHz) |
| TIM2 | 0x4000_0000 | APB1 (36 MHz) |
| ADC1 | 0x4001_2400 | APB2 (72 MHz) |
| GPIOA | 0x4001_0800 | APB2 (72 MHz) |

---

## Performance Analysis

### CPU Utilization (per 50 ms cycle)

| Task | Time | % CPU | Notes |
|------|------|-------|-------|
| **ADC + DMA** | 150 µs | 0.3% | Hardware-driven |
| **Scale values** | 50 µs | 0.1% | 6 × map() calls |
| **Menu processing** | 10 ms | 20% | LCD I2C writes (slow) |
| **Encoder read** | 100 µs | 0.2% | TIM2 counter read |
| **HAL_Delay(50)** | 39.7 ms | 79.4% | Idle time |
| **Total** | 50 ms | 100% | |

**Bottleneck**: I2C LCD updates (400 kHz I2C, ~25 ms per full screen refresh)

**Optimization Potential**:
- Use faster I2C (800 kHz): Saves ~12 ms per cycle
- Update only changed LCD characters: Saves ~20 ms
- Remove encoder debounce delay: Saves ~50 ms (use hardware filtering)


### CAN Bus Load Analysis

**Typical OBD-II scan (6 PIDs at 1 Hz)**:

| Frame | Bytes | Bits | Time @ 500 kbps | Overhead | Total |
|-------|-------|------|-----------------|----------|-------|
| Request | 8 | 108* | 216 µs | 30 µs | 246 µs |
| Response | 8 | 108* | 216 µs | 30 µs | 246 µs |
| **Per PID** | - | - | - | - | **492 µs** |
| **6 PIDs** | - | - | - | - | **2.95 ms** |

*Including SOF, arbitration, control, CRC, ACK, EOF, IFS

**Bus utilization**: 2.95 ms / 1000 ms = **0.3%**

**Max sustainable rate**: ~2000 requests/sec (far exceeds typical OBD-II usage)

### Power Consumption Estimates

| Component | Current | Notes |
|-----------|---------|-------|
| STM32F103 (Run mode, 72 MHz) | 40 mA | From datasheet |
| TJA1050 CAN transceiver | 25 mA | Active mode |
| LCD backlight | 20 mA | Typical 16x2 LCD |
| LCD logic | 2 mA | PCF8574 + HD44780 |
| LEDs (3 × 10 mA) | 30 mA | Status indicators |
| **Total** | **117 mA @ 5V** | |

**5V rail power**: 117 mA × 5V = **0.585 W**

**LM7805 input** (assuming 70% efficiency): ~0.84 W → **70 mA @ 12V**

---

## Future Enhancements

### Planned Architecture Changes

1. **RTOS Integration**:
   - FreeRTOS for task scheduling
   - Separate tasks for ADC, CAN, LCD, menu
   - Improved responsiveness and timing determinism

2. **Flash-Based Data Logging**:
   - Use upper 16 KB of flash for EEPROM emulation
   - Store last 100 sensor snapshots
   - Timestamp with RTC (VBAT-backed)

3. **USB Serial Interface**:
   - Enable USART1 with USB-UART bridge
   - Debug console for real-time monitoring
   - Parameter tuning without recompilation

4. **Extended Diagnostics**:
   - CAN error counters (TEC/REC)
   - ADC noise statistics
   - LCD frame rate monitoring

5. **Wireless Connectivity**:
   - ESP8266/ESP32 UART interface
   - WiFi OBD-II server (ELM327 emulation)
   - Web dashboard for remote monitoring

---

## References

- **STM32F103 Reference Manual (RM0008)**: [Link](https://www.st.com/resource/en/reference_manual/cd00171190.pdf)
- **STM32 HAL Driver Documentation**: Included in CubeIDE
- **ISO 15765-4**: Diagnostic communication over CAN
- **OBD-II PIDs**: https://en.wikipedia.org/wiki/OBD-II_PIDs

---

**Document Version**: 1.0  
**Last Updated**: 2024  
**Reviewed By**: Firmware Team
