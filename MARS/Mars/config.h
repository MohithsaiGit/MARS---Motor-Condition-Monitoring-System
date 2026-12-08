#ifndef CONFIG_H
#define CONFIG_H

// ================= PIN DEFINITIONS =================
#define IR_PIN          27
#define CURRENT_PIN     34
#define ONE_WIRE_BUS    4

#define BUZZER_PIN      26

#define LED_NORMAL      18
#define LED_WARNING     19
#define LED_FAULT       33

#define SDA_PIN         21
#define SCL_PIN         22

#define UART_TX         25

// ================= WIFI / BLYNK =================
// Replace these three values before uploading.
#define WIFI_SSID       "Mohith_suvas"
#define WIFI_PASS       "Mohith@2008"

#define BLYNK_TEMPLATE_ID   "TMPL31kmEqaqj"
#define BLYNK_TEMPLATE_NAME "MARS"
#define BLYNK_AUTH_TOKEN "gNaUCAbYF-Nv6-uw5Ttrc00G-Fh1PHkL"

// ================= ADC =================
#define ADC_MAX_VALUE           4095.0f
#define ADC_REFERENCE_VOLTAGE   3.3f

// ================= ACS712 =================
// ACS712-30A nominal sensitivity = 66 mV/A.
#define ACS712_SENSITIVITY   0.066f
#define ACS712_OFFSET        2.500f
#define CURRENT_CALIBRATION_SAMPLES 500
#define ACS712_DIVIDER_RATIO (10000.0f / 30000.0f)

// ================= SAMPLING =================
#define VIBRATION_SAMPLES          150
#define CURRENT_SAMPLES            500
#define VIBRATION_SAMPLE_DELAY_MS 1

// ================= RPM =================
#define PULSES_PER_REVOLUTION 1
#define IR_DEBOUNCE_US        10000UL

// ================= TEMPERATURE =================
#define TEMP_UPDATE_INTERVAL_MS 1000UL

// ================= VIBRATION =================
#define SUBTRACT_GRAVITY 1

// ================= MARS SYSTEM =================
#define RPM_MIN_VALID          100.0f
#define ABNORMAL_CONFIRM_COUNT 5
#define NORMAL_CONFIRM_COUNT   3
#define STARTUP_GRACE_MS       2500UL

#define VIBRATION_THRESHOLD    1.0f
#define CURRENT_THRESHOLD      1.5f
#define TEMPERATURE_THRESHOLD  60.0f

#define HEALTH_WARNING_LEVEL   70.0f
#define HEALTH_CRITICAL_LEVEL  40.0f

// ================= BLYNK =================
#define BLYNK_UPDATE_INTERVAL_MS 1000UL
#define BLYNK_RECONNECT_INTERVAL_MS 10000UL

// ================= LOGGER =================
#define LOG_DEBUG   0
#define LOG_INFO    1
#define LOG_DATASET 2

#endif
