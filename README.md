MARS / MOTOR MIND — FINAL PROTOTYPE SOURCE

FILES
- Mars.ino          Main ESP32 firmware
- config.h          Pins, thresholds, Wi-Fi and Blynk credentials
- sensors.h         MPU6050, ACS712, RPM sensor acquisition
- features.h        Eight-feature order used by the model
- motor_model.h     Existing trained Decision Tree model
- ai_engine.h       Raw AI prediction + physical-threshold final fault logic
- health_model.h    Provisional motor-health/service estimate
- alerts.h          LEDs and buzzer logic
- logger.h          Serial INFO / DEBUG / DATASET modes
- calibration.h     ACS712 zero-current calibration
- iot_blynk.h       Blynk virtual-pin updates

FAULT LABELS / PRIORITY
STOPPED: RPM < RPM_MIN_VALID (default 100 RPM)
OVERHEAT: temperature > 36.0 C
IMBALANCE: vibration RMS > 14.0
OVERLOAD: current RMS > 1.5 A (prototype threshold; validate for the motor)
NORMAL: none of the above conditions applies

Priority when multiple conditions occur:
STOPPED > OVERHEAT > IMBALANCE > OVERLOAD > NORMAL
Abnormal states require ABNORMAL_CONFIRM_COUNT matching readings; NORMAL
requires NORMAL_CONFIRM_COUNT matching readings. Startup grace remains enabled.

IMPORTANT
1. The Decision Tree still runs and its raw class is logged, but its raw
   OVERHEAT/IMBALANCE predictions no longer directly determine final status.
   The final status is threshold-based, not a retrained AI model.
2. The 14 vibration-RMS threshold is in the units produced by the existing
   sensor code. Verify sensor mounting/units before relying on it.
3. 36 C and 1.5 A are prototype thresholds requested/used for this project;
   they are not universal motor safety limits. Set overload threshold using
   the motor's rated current and validated sensor readings.
4. During ACS712 calibration, keep the motor OFF and ensure the current sensor
   output reaches ESP32 GPIO34 through a suitable voltage divider if powered
   from 5 V. Verify GPIO voltage before connecting/powering the system.
5. Open Serial Monitor at 115200 baud. Type d for DEBUG, i for INFO, c for
   comma-separated DATASET output.
6. Blynk datastream mapping in iot_blynk.h:
   V0 temperature, V1 vibration RMS, V2 current RMS, V3 motor health,
   V4 fault, V5 RPM, V6 normal LED, V7 warning LED, V8 fault LED,
   V9 buzzer, V10 RUL/service index, V11 maintenance status.
7. Arduino libraries required include the ESP32 board package, OneWire,
   DallasTemperature, Blynk, and the same Eloquent ML generated-model headers
   used by the original project.
8. Credentials are preserved in config.h from the supplied project file.
   Keep this ZIP private. If credentials were shared publicly, rotate them.

No physical hardware test or Arduino IDE compilation was performed while
assembling this source bundle. Compile/Verify in Arduino IDE before uploading.
