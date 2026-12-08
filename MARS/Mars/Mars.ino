/*
====================================================
MOTOR MIND AI — FINAL DEPLOYMENT
ESP32 + MPU6050 + ACS712 + DS18B20 + IR RPM
Decision Tree + Health + Service Index + Blynk IoT

ML FEATURES:
0 = vibRMS
1 = vibMean
2 = vibStdDev
3 = currentRMS
4 = currentMean
5 = currentStdDev
6 = RPM
7 = temperature

ML LABELS:
0 = NORMAL
1 = OVERLOAD
2 = OVERHEAT
3 = IMBALANCE
====================================================
*/

#include <Wire.h>
#include <DallasTemperature.h>
#include <OneWire.h>

#include "config.h"
#include "sensors.h"
#include "features.h"
#include "motor_model.h"
#include "ai_engine.h"
#include "health_model.h"
#include "alerts.h"
#include "logger.h"
#include "calibration.h"
#include "iot_blynk.h"

// =================================================
// OBJECTS
// =================================================
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature tempSensor(&oneWire);

Eloquent::ML::Port::DecisionTree model;
BlynkTimer timer;

// =================================================
// GLOBALS
// =================================================
volatile unsigned long pulseCount = 0;
volatile unsigned long lastPulseTime = 0;

float filteredRPM = 0.0f;
float offsetVoltage = ACS712_OFFSET;

float vibMean = 0.0f;
float vibRMS = 0.0f;
float vibStdDev = 0.0f;

float currentMean = 0.0f;
float currentRMS = 0.0f;
float currentStdDev = 0.0f;

float rpm = 0.0f;
float tempC = 25.0f;

MotorFeatures f = {};
float features[8] = {};

int aiPrediction = 0;
String fault = "NORMAL";
int abnormalCount = 0;

float motorhealth = -1.0f; // -1 = N/A until the motor has run
float RUL = -1.0f;
String maintenance = "N/A - motor not running";

bool normalLED = false;
bool warningLED = false;
bool faultLED = false;
bool buzzer = false;
bool alertSent = false;

unsigned long lastTempRequest = 0;
unsigned long motorStartTime = 0;
bool motorWasRunning = false;

// =================================================
// SETUP
// =================================================
void setup()
{
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("======================================");
    Serial.println("       MOTOR MIND AI STARTING");
    Serial.println("======================================");

    // -------------------------------------------------
    // I2C
    // -------------------------------------------------
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(100000);

    // -------------------------------------------------
    // MPU6050
    // -------------------------------------------------
    Serial.println("Initializing MPU6050...");

    if (!initMPU6050())
    {
        Serial.println("ERROR: MPU6050 not found!");
        while (true)
            delay(1000);
    }

    Serial.println("MPU6050 detected.");

    // -------------------------------------------------
    // UART
    // -------------------------------------------------
    Serial2.begin(9600, SERIAL_8N1, -1, UART_TX);

    // -------------------------------------------------
    // IR RPM
    // -------------------------------------------------
    pinMode(IR_PIN, INPUT_PULLUP);

    attachInterrupt(
        digitalPinToInterrupt(IR_PIN),
        countPulse,
        RISING
    );

    // -------------------------------------------------
    // ACS712
    // -------------------------------------------------
    analogReadResolution(12);
    analogSetPinAttenuation(CURRENT_PIN, ADC_11db);

    // The motor MUST be OFF during boot calibration. This measures the
    // actual ACS712 zero-current offset and reduces false current readings.
    calibrateCurrentSensor();

    // -------------------------------------------------
    // DS18B20
    // -------------------------------------------------
    tempSensor.begin();
    tempSensor.setResolution(9);
    tempSensor.setWaitForConversion(false);
    tempSensor.requestTemperatures();
    lastTempRequest = millis();

    // -------------------------------------------------
    // ALERT OUTPUTS
    // -------------------------------------------------
    pinMode(LED_NORMAL, OUTPUT);
    pinMode(LED_WARNING, OUTPUT);
    pinMode(LED_FAULT, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    digitalWrite(LED_NORMAL, LOW);
    digitalWrite(LED_WARNING, LOW);
    digitalWrite(LED_FAULT, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    // -------------------------------------------------
    // LOGGER
    // -------------------------------------------------
    initLogger();

    // -------------------------------------------------
    // BLYNK
    // -------------------------------------------------
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Blynk.config(BLYNK_AUTH_TOKEN);

    timer.setInterval(
        BLYNK_UPDATE_INTERVAL_MS,
        sendDataToBlynk
    );

    Serial.println("WiFi/Blynk initialization complete.");

    // -------------------------------------------------
    // READY
    // -------------------------------------------------
    Serial.println();
    Serial.println("======================================");
    Serial.println("       MOTOR MIND AI READY");
    Serial.println("======================================");

    Serial.println("ML Classes:");
    Serial.println("0 = NORMAL");
    Serial.println("1 = OVERLOAD");
    Serial.println("2 = OVERHEAT");
    Serial.println("3 = IMBALANCE");
    Serial.println("Final status rules:");
    Serial.println("RPM < RPM_MIN_VALID = STOPPED");
    Serial.println("Temperature > 36 C = OVERHEAT");
    Serial.println("Vibration RMS > 14 = IMBALANCE");
    Serial.println("Current RMS > 1.5 A = OVERLOAD (prototype threshold)");

    Serial.println("Startup grace: 2.5 seconds after valid RPM");
    Serial.println("Health = provisional index; stopped motor reports -1 (N/A)");
    Serial.println("======================================");
}

// =================================================
// LOOP
// =================================================
void loop()
{
    checkLoggerCommand();

    // -------------------------------------------------
    // WIFI / BLYNK
    // -------------------------------------------------
    manageWiFi();

    if (Blynk.connected())
        Blynk.run();

    timer.run();

    // -------------------------------------------------
    // TEMPERATURE
    // -------------------------------------------------
    if (millis() - lastTempRequest >= TEMP_UPDATE_INTERVAL_MS)
    {
        const float newTemp =
            tempSensor.getTempCByIndex(0);

        tempSensor.requestTemperatures();
        lastTempRequest = millis();

        if (newTemp != DEVICE_DISCONNECTED_C &&
            newTemp > -100.0f &&
            newTemp < 125.0f)
        {
            tempC = newTemp;
        }
    }

    // -------------------------------------------------
    // SENSORS
    // -------------------------------------------------
    readVibration(vibMean, vibRMS, vibStdDev);
    readCurrent(currentMean, currentRMS, currentStdDev);
    rpm = readRPM();

    // -------------------------------------------------
    // FEATURES
    // -------------------------------------------------
    f.vibRMS = vibRMS;
    f.vibMean = vibMean;
    f.vibStdDev = vibStdDev;

    f.currentRMS = currentRMS;
    f.currentMean = currentMean;
    f.currentStdDev = currentStdDev;

    f.rpm = rpm;
    f.temperature = tempC;

    buildFeatureArray(f, features);

    // -------------------------------------------------
    // AI + STARTUP STATE
    // -------------------------------------------------
    aiPrediction = runAI(features); // retained for diagnostics during startup

    const bool motorRunning = (rpm >= RPM_MIN_VALID);
    const unsigned long now = millis();

    if (!motorRunning)
    {
        motorWasRunning = false;
        motorStartTime = 0;
        fault = updateFaultState(aiPrediction, rpm, vibRMS, tempC, currentRMS); // returns STOPPED and resets confirmation
        motorhealth = -1.0f; // health is N/A while stopped, not 92% healthy
        RUL = -1.0f;
        maintenance = "N/A - motor not running";
    }
    else
    {
        if (!motorWasRunning)
        {
            motorWasRunning = true;
            motorStartTime = now;
        }

        if ((unsigned long)(now - motorStartTime) < STARTUP_GRACE_MS)
        {
            fault = "STARTING";
            // Do not let inrush / unstable startup samples change health.
        }
        else
        {
            fault = updateFaultState(aiPrediction, rpm, vibRMS, tempC, currentRMS);
            motorhealth = calculateMotorHealth(vibStdDev, currentRMS, tempC);
            RUL = calculateServiceIndex(motorhealth);
            maintenance = maintenanceAdvice(motorhealth);
        }
    }

    // -------------------------------------------------
    // ALERTS
    // -------------------------------------------------
    const bool warningState =
        checkWarningState(motorhealth);

    
     updateAlerts(fault, warningState);
     buzzer=(fault == "STOPPED"|| fault == "OVERHEAT");

 // Read LED states after updating alerts
 normalLED  = (digitalRead(LED_NORMAL) == HIGH);
 warningLED = (digitalRead(LED_WARNING) == HIGH);
  faultLED   = (digitalRead(LED_FAULT) == HIGH);



checkMotorAlert(motorhealth);
    checkMotorAlert(motorhealth);

    // -------------------------------------------------
    // LOGGING
    // -------------------------------------------------
    logDebug(
        vibRMS,
        vibMean,
        vibStdDev,
        currentRMS,
        currentMean,
        currentStdDev,
        rpm,
        tempC,
        aiPrediction,
        fault,
        motorhealth
    );

    logInfo(
        rpm,
        tempC,
        motorhealth,
        fault
    );

    logDataset(
        millis(),
        vibRMS,
        vibMean,
        vibStdDev,
        currentRMS,
        currentMean,
        currentStdDev,
        rpm,
        tempC,
        aiPrediction,
        fault
    );

    delay(50);
}
