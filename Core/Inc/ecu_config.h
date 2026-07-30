/**
 ******************************************************************************
 * @file           : ecu_config.h
 * @brief          : ECU Simulator Configuration Header
 * @description    : Central configuration file for sensor ranges, calibration,
 *                   timing parameters, and feature flags
 ******************************************************************************
 * @attention
 *
 * This is the primary configuration file for the ECU simulator.
 * Modify values here to customize sensor behavior, timing, and features.
 *
 ******************************************************************************
 */

#ifndef INC_ECU_CONFIG_H_
#define INC_ECU_CONFIG_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>

/* ============================================================================
   FIRMWARE VERSION
   ============================================================================ */
#define ECU_FW_VERSION_MAJOR    1
#define ECU_FW_VERSION_MINOR    0
#define ECU_FW_VERSION_PATCH    0
#define ECU_FW_BUILD_DATE       __DATE__
#define ECU_FW_BUILD_TIME       __TIME__

/* ============================================================================
   FEATURE FLAGS - Enable/Disable Optional Features
   ============================================================================ */

/** Enable USB serial debug output via USART1 (PA9/PA10) */
#define FEATURE_USB_DEBUG           0  // 0=Disabled, 1=Enabled

/** Enable fault injection mode (simulate sensor failures) */
#define FEATURE_FAULT_INJECTION     0  // 0=Disabled, 1=Enabled

/** Enable data logging to external storage (future: SD card) */
#define FEATURE_DATA_LOGGING        0  // 0=Disabled, 1=Enabled

/** Enable heartbeat LED on PC13 (toggles periodically) */
#define FEATURE_HEARTBEAT_LED       1  // 0=Disabled, 1=Enabled

/** Enable DTC indicator LED on PA3 */
#define FEATURE_DTC_LED             1  // 0=Disabled, 1=Enabled

/** Enable sensor calibration mode via menu */
#define FEATURE_CALIBRATION_MODE    0  // 0=Disabled, 1=Enabled

/** Enable extended CAN diagnostics (frame counters, error stats) */
#define FEATURE_CAN_DIAGNOSTICS     0  // 0=Disabled, 1=Enabled

/* ============================================================================
   TIMING CONFIGURATION
   ============================================================================ */

/** Main loop cycle time (milliseconds) */
#define MAIN_LOOP_PERIOD_MS         50

/** ADC sampling rate (Hz) - inverse of main loop period */
#define ADC_SAMPLE_RATE_HZ          (1000 / MAIN_LOOP_PERIOD_MS)

/** LCD update rate divider (updates every N main loops) */
#define LCD_UPDATE_DIVIDER          2  // LCD updates at 10 Hz (50ms × 2)

/** CAN TX interval for periodic broadcasts (ms, 0=disabled) */
#define CAN_PERIODIC_TX_INTERVAL_MS 0  // 0=request-only mode, 100=10Hz broadcast

/** Rotary encoder debounce delay (milliseconds) */
#define ENCODER_DEBOUNCE_MS         1000

/** Push button debounce delay (milliseconds) */
#define BUTTON_DEBOUNCE_MS          50

/** Heartbeat LED toggle period (milliseconds) */
#define HEARTBEAT_LED_PERIOD_MS     500

/* ============================================================================
   CAN BUS CONFIGURATION
   ============================================================================ */

/** CAN bus baud rate (bps) - Options: 100000, 125000, 250000, 500000, 1000000 */
#define CAN_BAUDRATE                500000

/** ECU CAN response ID (standard OBD-II: 0x7E8 for ECU #0) */
#define CAN_ECU_RESPONSE_ID         0x7E8

/** Accept functional broadcast requests (0x7DF) */
#define CAN_ACCEPT_BROADCAST        1

/** Accept physical requests to this ECU (0x7E0 + ECU_NUMBER) */
#define CAN_ACCEPT_PHYSICAL         1

/** ECU number (0-7 for OBD-II, determines request ID 0x7E0-0x7E7) */
#define CAN_ECU_NUMBER              0

/** Auto-retransmit failed CAN frames */
#define CAN_AUTO_RETRANSMIT         1  // 0=Disabled, 1=Enabled

/* ============================================================================
   SENSOR CONFIGURATION - Ranges and Scaling
   ============================================================================ */

/* Coolant Temperature Sensor (PID 0x05)
   ADC Input: PA4 (Channel 4)
   Formula: Temperature (°C) = ADC_value - 40
   OBD-II Range: -40°C to 215°C (0x00 to 0xFF)
*/
#define COOLANT_TEMP_MIN_DEGC       -40
#define COOLANT_TEMP_MAX_DEGC       215
#define COOLANT_TEMP_DEFAULT_DEGC   20  // Startup value

/* Engine Speed Sensor (PID 0x0C)
   ADC Input: PA5 (Channel 5)
   Formula: RPM = ((A × 256) + B) / 4
   OBD-II Range: 0 to 16383.75 RPM (0x0000 to 0xFFFF)
*/
#define ENGINE_RPM_MIN              0
#define ENGINE_RPM_MAX              8000
#define ENGINE_RPM_IDLE             800     // Typical idle speed
#define ENGINE_RPM_REDLINE          7000    // Max safe RPM

/* Vehicle Speed Sensor (PID 0x0D)
   ADC Input: PA6 (Channel 6)
   Formula: Speed (km/h) = A
   OBD-II Range: 0 to 255 km/h (0x00 to 0xFF)
*/
#define VEHICLE_SPEED_MIN_KMH       0
#define VEHICLE_SPEED_MAX_KMH       255
#define VEHICLE_SPEED_DEFAULT_KMH   0

/* Mass Air Flow Sensor (PID 0x10)
   ADC Input: PA7 (Channel 7)
   Formula: MAF (g/s) = ((A × 256) + B) / 100
   OBD-II Range: 0 to 655.35 g/s (0x0000 to 0xFFFF)
*/
#define MAF_MIN_GPS                 0
#define MAF_MAX_GPS                 655
#define MAF_IDLE_GPS                5       // Typical idle MAF

/* Throttle Position Sensor (PID 0x11)
   ADC Input: PB0 (Channel 8)
   Formula: Throttle (%) = (A × 100) / 255
   OBD-II Range: 0 to 100% (0x00 to 0xFF)
*/
#define THROTTLE_MIN_PERCENT        0
#define THROTTLE_MAX_PERCENT        100
#define THROTTLE_DEFAULT_PERCENT    0

/* O2 Sensor Voltage (PID 0x14)
   ADC Input: PB1 (Channel 9)
   Formula: Voltage (V) = A / 200
   OBD-II Range: 0 to 1.275V (0x00 to 0xFF)
*/
#define O2_VOLTAGE_MIN_V            0.0f
#define O2_VOLTAGE_MAX_V            1.275f
#define O2_VOLTAGE_LEAN_V           0.1f    // Lean mixture
#define O2_VOLTAGE_STOICH_V         0.45f   // Stoichiometric (14.7:1)
#define O2_VOLTAGE_RICH_V           0.9f    // Rich mixture

/* ============================================================================
   ADC CONFIGURATION
   ============================================================================ */

/** ADC resolution (12-bit for STM32F1) */
#define ADC_RESOLUTION_BITS         12
#define ADC_MAX_VALUE               ((1 << ADC_RESOLUTION_BITS) - 1)  // 4095

/** ADC reference voltage (Volts) */
#define ADC_VREF_VOLTS              3.3f

/** Number of ADC channels (sensor inputs) */
#define ADC_NUM_CHANNELS            6

/** ADC channel mapping */
typedef enum {
    ADC_CHANNEL_COOLANT_TEMP = 0,
    ADC_CHANNEL_ENGINE_SPEED = 1,
    ADC_CHANNEL_VEHICLE_SPEED = 2,
    ADC_CHANNEL_MAF = 3,
    ADC_CHANNEL_THROTTLE = 4,
    ADC_CHANNEL_O2_VOLTAGE = 5
} ADC_ChannelIndex_t;

/* ============================================================================
   LCD DISPLAY CONFIGURATION
   ============================================================================ */

/** I2C LCD address (common: 0x27 or 0x3F) */
#define LCD_I2C_ADDRESS             0x27

/** LCD dimensions */
#define LCD_ROWS                    2
#define LCD_COLS                    16

/** Startup message display duration (milliseconds) */
#define LCD_STARTUP_MESSAGE_MS      2000

/** LCD refresh rate (Hz) */
#define LCD_REFRESH_RATE_HZ         (ADC_SAMPLE_RATE_HZ / LCD_UPDATE_DIVIDER)

/* ============================================================================
   MENU CONFIGURATION
   ============================================================================ */

/** Number of main menu items */
#define MENU_MAIN_LENGTH            3

/** Number of Mode 1 (Current Data) PID options */
#define MENU_MODE1_LENGTH           6

/** Number of simulated DTCs in Mode 3 */
#define MENU_MODE3_DTC_COUNT        2

/* ============================================================================
   DIAGNOSTIC TROUBLE CODE (DTC) CONFIGURATION
   ============================================================================ */

/** Simulated DTCs (format: 0xHHLL for OBD-II encoding) */
#define DTC_P0101                   0x0101  // MAF Sensor Range/Performance
#define DTC_U0158                   0x0116  // Coolant Temp Sensor Range (code mismatch in comment)

/** DTC storage capacity */
#define DTC_MAX_STORED              2

/** MIL (Malfunction Indicator Lamp) GPIO - PA3 */
#define MIL_GPIO_PORT               GPIOA
#define MIL_GPIO_PIN                GPIO_PIN_3

/* ============================================================================
   FAULT INJECTION CONFIGURATION (if FEATURE_FAULT_INJECTION enabled)
   ============================================================================ */

#if FEATURE_FAULT_INJECTION

/** Fault types */
typedef enum {
    FAULT_NONE = 0,
    FAULT_SENSOR_OPEN_CIRCUIT,   // Sensor disconnected (ADC reads max/min)
    FAULT_SENSOR_SHORT_CIRCUIT,  // Sensor shorted (ADC reads 0 or max)
    FAULT_SENSOR_OUT_OF_RANGE,   // Value exceeds plausible range
    FAULT_INTERMITTENT,          // Random dropouts
    FAULT_STUCK_VALUE            // Sensor frozen at one value
} FaultType_t;

/** Fault injection GPIO trigger (PA2 button) */
#define FAULT_INJECT_GPIO_PORT      GPIOA
#define FAULT_INJECT_GPIO_PIN       GPIO_PIN_2

#endif // FEATURE_FAULT_INJECTION

/* ============================================================================
   DEBUG UART CONFIGURATION (if FEATURE_USB_DEBUG enabled)
   ============================================================================ */

#if FEATURE_USB_DEBUG

/** UART instance for debug output */
#define DEBUG_UART                  huart1

/** Debug UART baud rate */
#define DEBUG_UART_BAUDRATE         115200

/** Debug message buffer size */
#define DEBUG_MSG_BUFFER_SIZE       256

/** Enable verbose CAN frame logging */
#define DEBUG_LOG_CAN_FRAMES        1

/** Enable ADC value logging */
#define DEBUG_LOG_ADC_VALUES        0

#endif // FEATURE_USB_DEBUG

/* ============================================================================
   CALIBRATION DATA STRUCTURE (if FEATURE_CALIBRATION_MODE enabled)
   ============================================================================ */

#if FEATURE_CALIBRATION_MODE

/** Calibration data stored in EEPROM (or flash emulation) */
typedef struct {
    uint32_t magic;              // Validation marker (0xCAFEBABE)
    uint16_t checksum;           // CRC16 of calibration data
    
    // Sensor offset adjustments (added to scaled value)
    int16_t coolant_temp_offset_degc;
    int16_t engine_rpm_offset;
    int16_t vehicle_speed_offset_kmh;
    int16_t maf_offset_gps;
    int16_t throttle_offset_percent;
    float   o2_voltage_offset_v;
    
    // Sensor gain multipliers (scaled value × gain)
    float coolant_temp_gain;
    float engine_rpm_gain;
    float vehicle_speed_gain;
    float maf_gain;
    float throttle_gain;
    float o2_voltage_gain;
    
} ECU_CalibrationData_t;

#define CALIBRATION_MAGIC           0xCAFEBABE

#endif // FEATURE_CALIBRATION_MODE

/* ============================================================================
   UTILITY MACROS
   ============================================================================ */

/** Convert ADC raw value to voltage */
#define ADC_TO_VOLTAGE(adc_val) \
    (((float)(adc_val) * ADC_VREF_VOLTS) / ADC_MAX_VALUE)

/** Linear mapping macro (same as Arduino map()) */
#define MAP(x, in_min, in_max, out_min, out_max) \
    (((x) - (in_min)) * ((out_max) - (out_min)) / ((in_max) - (in_min)) + (out_min))

/** Clamp value to range [min, max] */
#define CLAMP(x, min, max) \
    ((x) < (min) ? (min) : ((x) > (max) ? (max) : (x)))

/* ============================================================================
   FUNCTION PROTOTYPES
   ============================================================================ */

#if FEATURE_CALIBRATION_MODE
void ECU_LoadCalibration(void);
void ECU_SaveCalibration(void);
void ECU_ResetCalibration(void);
#endif

#if FEATURE_USB_DEBUG
void Debug_Init(void);
void Debug_Printf(const char *format, ...);
#endif

#ifdef __cplusplus
}
#endif

#endif /* INC_ECU_CONFIG_H_ */
