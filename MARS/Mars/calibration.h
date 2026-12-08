#ifndef CALIBRATION_H
#define CALIBRATION_H

#include "config.h"

extern float offsetVoltage;

// ============================================================
// ACS712 ZERO-CURRENT CALIBRATION
// MOTOR MUST BE OFF AND CURRENT SENSOR MUST HAVE ZERO CURRENT.
// ============================================================

inline void calibrateCurrentSensor()
{
    Serial.println("ACS712 zero-current calibration");
    Serial.println("Keep motor OFF; ensure zero current.");

    delay(2000);

    float sumSensorVoltage = 0.0f;
    int validSamples = 0;

    for (int i = 0; i < CURRENT_CALIBRATION_SAMPLES; i++)
    {
        const uint32_t milliVolts =
            analogReadMilliVolts(CURRENT_PIN);

        const float adcVoltage =
            milliVolts / 1000.0f;

        // Convert divider output back to sensor voltage
        const float sensorVoltage =
            adcVoltage / ACS712_DIVIDER_RATIO;

        sumSensorVoltage += sensorVoltage;
        validSamples++;

        delay(2);
    }

    if (validSamples > 0)
        offsetVoltage = sumSensorVoltage / validSamples;
    else
        offsetVoltage = ACS712_OFFSET;

    Serial.print("Sensor-side offset: ");
    Serial.print(offsetVoltage, 4);
    Serial.println(" V");
}

#endif
