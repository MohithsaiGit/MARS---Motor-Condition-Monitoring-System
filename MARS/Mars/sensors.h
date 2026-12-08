#ifndef SENSORS_H
#define SENSORS_H

#include <Wire.h>
#include <math.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#include "config.h"

#define MPU6050_ADDR         0x68
#define MPU6050_PWR_MGMT_1   0x6B
#define MPU6050_SMPLRT_DIV   0x19
#define MPU6050_CONFIG       0x1A
#define MPU6050_ACCEL_CONFIG 0x1C
#define MPU6050_ACCEL_XOUT_H 0x3B

extern DallasTemperature tempSensor;

extern volatile unsigned long pulseCount;
extern volatile unsigned long lastPulseTime;

extern float filteredRPM;
extern float offsetVoltage;

// =================================================
// MPU6050 INITIALIZATION
// =================================================
inline bool initMPU6050()
{
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(MPU6050_PWR_MGMT_1);
    Wire.write(0x00);

    if (Wire.endTransmission() != 0)
        return false;

    delay(100);

    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(MPU6050_SMPLRT_DIV);
    Wire.write(0x04);
    if (Wire.endTransmission() != 0)
        return false;

    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(MPU6050_CONFIG);
    Wire.write(0x03);
    if (Wire.endTransmission() != 0)
        return false;

    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(MPU6050_ACCEL_CONFIG);
    Wire.write(0x00);
    if (Wire.endTransmission() != 0)
        return false;

    return true;
}

// =================================================
// READ MPU6050 ACCELERATION
// =================================================
inline bool readMPUAcceleration(float &ax, float &ay, float &az)
{
    Wire.beginTransmission(MPU6050_ADDR);
    Wire.write(MPU6050_ACCEL_XOUT_H);

    if (Wire.endTransmission(false) != 0)
        return false;

    const uint8_t received =
        Wire.requestFrom(MPU6050_ADDR, (uint8_t)6, (uint8_t)true);

    if (received != 6)
        return false;

    const int16_t rawAx =
        (int16_t)(((uint16_t)Wire.read() << 8) | Wire.read());

    const int16_t rawAy =
        (int16_t)(((uint16_t)Wire.read() << 8) | Wire.read());

    const int16_t rawAz =
        (int16_t)(((uint16_t)Wire.read() << 8) | Wire.read());

    // ±2g => 16384 LSB/g.
    ax = (rawAx / 16384.0f) * 9.80665f;
    ay = (rawAy / 16384.0f) * 9.80665f;
    az = (rawAz / 16384.0f) * 9.80665f;

    return true;
}

// =================================================
// IR RPM INTERRUPT
// =================================================
void IRAM_ATTR countPulse()
{
    const unsigned long now = micros();

    if ((unsigned long)(now - lastPulseTime) > IR_DEBOUNCE_US)
    {
        pulseCount++;
        lastPulseTime = now;
    }
}

// =================================================
// RPM
// =================================================
inline float readRPM()
{
    static unsigned long lastTime = 0;
    static float stableRPM = 0.0f;

    const unsigned long now = millis();
    const unsigned long elapsed = now - lastTime;

    // Measure over at least 500 ms
    if (elapsed < 500)
        return stableRPM;

    noInterrupts();
    const unsigned long count = pulseCount;
    pulseCount = 0;
    interrupts();

    lastTime = now;

    if (count == 0)
    {
        if (elapsed >= 1000)
            stableRPM = 0.0f;

        return stableRPM;
    }

    const float rawRPM =
        (count * 60000.0f) /
        (elapsed * (float)PULSES_PER_REVOLUTION);

    stableRPM =
        (0.8f * stableRPM) +
        (0.2f * rawRPM);

    if (stableRPM > 10000.0f)
        stableRPM = 10000.0f;

    return stableRPM;
}
// =================================================
// VIBRATION
// =================================================
inline void readVibration(
    float &vibMean,
    float &vibRMS,
    float &vibStdDev)
{
    float sum = 0.0f;
    float sumSq = 0.0f;
    int validSamples = 0;

    for (int i = 0; i < VIBRATION_SAMPLES; i++)
    {
        float ax, ay, az;

        if (readMPUAcceleration(ax, ay, az))
        {
            // Total acceleration magnitude.
            const float magnitude =
                sqrtf(ax * ax + ay * ay + az * az);

#if SUBTRACT_GRAVITY
            const float vibration =
                magnitude - 9.80665f;
#else
            const float vibration = magnitude;
#endif

            sum += vibration;
            sumSq += vibration * vibration;
            validSamples++;
        }

        delay(VIBRATION_SAMPLE_DELAY_MS);
    }

    if (validSamples == 0)
    {
        vibMean = 0.0f;
        vibRMS = 0.0f;
        vibStdDev = 0.0f;
        return;
    }

    vibMean = sum / validSamples;
    vibRMS = sqrtf(sumSq / validSamples);

    float variance =
        (sumSq / validSamples) -
        (vibMean * vibMean);

    if (variance < 0.0f)
        variance = 0.0f;

    vibStdDev = sqrtf(variance);
}

// =================================================
// CURRENT - ACS712
// =================================================


inline void readCurrent(
    float &currentMean,
    float &currentRMS,
    float &currentStdDev)
{
    int validSamples = 0;

    float currentSum = 0.0f;
    float currentSumSquares = 0.0f;

    for (int i = 0; i < CURRENT_SAMPLES; i++)
    {
        // Calibrated ESP32 ADC voltage in millivolts
        const uint32_t adcMilliVolts =
            analogReadMilliVolts(CURRENT_PIN);

        // Convert millivolts to volts
        const float adcVoltage =
            adcMilliVolts / 1000.0f;

        // Compensate for the 20k / 10k divider
        const float sensorVoltage =
            adcVoltage / ACS712_DIVIDER_RATIO;

        // Calculate current in amperes
        float current =
            (sensorVoltage - offsetVoltage) /
            ACS712_SENSITIVITY;

        // Current magnitude
        current = fabsf(current);

        // Remove small noise
        if (current < 0.05f)
            current = 0.0f;

        currentSum += current;
        currentSumSquares += current * current;

        validSamples++;

        delayMicroseconds(100);
    }

    if (validSamples == 0)
    {
        currentMean = 0.0f;
        currentRMS = 0.0f;
        currentStdDev = 0.0f;
        return;
    }

    currentMean =
        currentSum / validSamples;

    currentRMS =
        sqrtf(currentSumSquares / validSamples);

    float variance =
        (currentSumSquares / validSamples) -
        (currentMean * currentMean);

    if (variance < 0.0f)
        variance = 0.0f;

    currentStdDev = sqrtf(variance);
}

#endif
