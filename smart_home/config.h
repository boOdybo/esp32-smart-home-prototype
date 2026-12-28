#pragma once
// ═══════════════════════════════════════════════════════
//  Smart Home v3 — config.h
//  كل التعريفات والثوابت في مكان واحد
// ═══════════════════════════════════════════════════════

// ─── WiFi AP ───
#define AP_SSID     "Prototype-Demo"
#define AP_PASSWORD "ChangeThisDemoPassword"
// IP افتراضية: 192.168.4.1

// ─── I2C ───
#define SDA_PIN  21
#define SCL_PIN  22
#define TCA_ADDR 0x70

// ─── TCA9548A Channel Map ───
#define CH_LDR_ADS   0   // ADS1115 #2 → LDR  ×4  (A0-A3)
#define CH_MQ5_ADS   1   // ADS1115 #1 → MQ5  ×4  (A0-A3)
// CH2, CH3 = empty
#define CH_LCD       4   // PCF#4 → LCD 20×4
#define CH_KEYPAD    5   // PCF#3 → Keypad 4×4
#define CH_RELAY_B   6   // PCF#2 → Relay 9-14
#define CH_RELAY_A   7   // PCF#1 → Relay 1-8

// ─── I2C Device Addresses ───
#define PCF_RELAY_A_ADDR  0x20
#define PCF_RELAY_B_ADDR  0x21
#define PCF_KEYPAD_ADDR   0x22
#define LCD_I2C_ADDR      0x27   // أو 0x3F — افحص بـ Scanner
#define ADS_ADDR          0x48   // كلا الـ ADS

// ─── GPIO Pins ───
#define DHT_PIN_1   4
#define DHT_PIN_2  13
#define DHT_PIN_3  14
#define DHT_PIN_4  27

#define US1_TRIG  16
#define US1_ECHO  17   // ← مقسّم جهد 1kΩ+2kΩ
#define US2_TRIG  18
#define US2_ECHO  19   // ← مقسّم جهد
#define US3_TRIG  23
#define US3_ECHO  25   // ← مقسّم جهد

#define MQ5_5_PIN   34   // ADC1_CH6 — MQ5 #5 مباشر
#define LDR_5_PIN   35   // ADC1_CH7 — LDR #5 مباشر
#define SERVO_PIN   26

// ─── Relay ↔ Device Map (1-indexed, تسلسل منطقي) ───
//  Relay  1 : مروحة المطبخ    ← MQ5 #1 (غاز)
//  Relay  2 : مضخة 1          ← MQ5 #2 (دخان)
//  Relay  3 : مضخة 2          ← MQ5 #3 (دخان)
//  Relay  4 : مضخة 3          ← MQ5 #4 (دخان)
//  Relay  5 : مضخة 4          ← MQ5 #5 (دخان)
//  Relay  6 : مروحة منطقة 1   ← DHT22 #1
//  Relay  7 : مروحة منطقة 2   ← DHT22 #2
//  Relay  8 : مروحة منطقة 3   ← DHT22 #3
//  Relay  9 : مروحة منطقة 4   ← DHT22 #4
//  Relay 10 : لمبة غرفة 1     ← US #1 + LDR #1
//  Relay 11 : لمبة غرفة 2     ← US #2 + LDR #2
//  Relay 12 : لمبة غرفة 3     ← US #3 + LDR #3
//  Relay 13 : لمبة مطبخ       ← LDR #4
//  Relay 14 : لمبة حمام        ← LDR #5

#define RELAY_KITCHEN_FAN     1
#define RELAY_PUMP_1          2
#define RELAY_PUMP_2          3
#define RELAY_PUMP_3          4
#define RELAY_PUMP_4          5
#define RELAY_FAN_1           6
#define RELAY_FAN_2           7
#define RELAY_FAN_3           8
#define RELAY_FAN_4           9
#define RELAY_LIGHT_ROOM1    10
#define RELAY_LIGHT_ROOM2    11
#define RELAY_LIGHT_ROOM3    12
#define RELAY_LIGHT_KITCHEN  13
#define RELAY_LIGHT_BATH     14
#define TOTAL_RELAYS         14

// ─── NVS Keys ───
#define NVS_NAMESPACE  "smarthome"
#define NVS_GAS_THR    "gasThr"
#define NVS_SMOKE_THR  "smokeThr"
#define NVS_TEMP_THR   "tempThr"
#define NVS_HUM_THR    "humThr"
#define NVS_DIST_THR   "distThr"
#define NVS_DARK_THR   "darkThr"

// ─── Default Thresholds ───
#define DEFAULT_GAS_THR    1.5f   // V — فوق هذا: غاز خطر
#define DEFAULT_SMOKE_THR  1.5f   // V — فوق هذا: دخان
#define DEFAULT_TEMP_THR  30.0f   // °C
#define DEFAULT_HUM_THR   70.0f   // %
#define DEFAULT_DIST_THR 150.0f   // cm — أقل من هذا: يوجد شخص
#define DEFAULT_DARK_THR   1.0f   // V — أقل من هذا: مظلم

// ─── Safety Limits ───
#define MAX_SIMULT_RELAYS   4     // أقصى ريليه في وقت واحد
#define RELAY_STAGGER_MS   50     // ms بين كل تشغيل
#define MQ5_WARMUP_MS   60000     // 60 ثانية إحماء

// ─── Watchdog ───
#define WDT_TIMEOUT_S      15

// ─── Ultrasonic ───
#define US_MAX_CM        400.0f   // أبعد من هذا = لا أحد

// ─── ADC Conversion ───
#define ADS_VPERCOUNT  0.0001875f  // GAIN_ONE: ±4.096V/32768
#define GPIO_VOLTS(raw)  ((raw) * 3.3f / 4095.0f)

// ─── Hysteresis (لمنع تذبذب الريليه) ───
#define HYSTERESIS_VOLT   0.15f   // V
#define HYSTERESIS_TEMP    2.0f   // °C
#define HYSTERESIS_HUM     5.0f   // %

// ─── Task Stack Sizes ───
#define STACK_SENSOR   6144
#define STACK_AUTO     4096
#define STACK_WSCAST   4096
