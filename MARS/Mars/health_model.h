#ifndef HEALTH_MODEL_H
#define HEALTH_MODEL_H

#include "config.h"

// Provisional health index, not a trained RUL/remaining-life model.
float previousHealth = 100.0f;

inline float calculateMotorHealth(
    float vibStdDev,
    float currentRMS,
    float temperature)
{
    // Vibration: the existing threshold represents the level at which
    // this component loses 30 points. Clamp protects against noisy values.
    const float vibThreshold = (VIBRATION_THRESHOLD > 0.01f)
        ? VIBRATION_THRESHOLD : 1.0f;
    float vibrationHealth = 100.0f -
        (fmaxf(0.0f, vibStdDev) / vibThreshold) * 30.0f;

    // Current: do not penalize current merely for being above 1.5 A by a
    // full 30 points per threshold ratio. Penalize only the amount above
    // the configured reference. This remains provisional until rated
    // motor current / healthy running RMS current is measured.
    const float currentReference = (CURRENT_THRESHOLD > 0.01f)
        ? CURRENT_THRESHOLD : 1.5f;
    float currentHealth = 100.0f -
        (fmaxf(0.0f, currentRMS - currentReference) / currentReference) * 30.0f;

    // Ambient/normal temperatures below 35 C should not reduce health.
    // Reach a 30-point penalty at TEMPERATURE_THRESHOLD (default 60 C).
    const float normalTempBaseline = 35.0f;
    const float tempSpan = (TEMPERATURE_THRESHOLD > normalTempBaseline + 1.0f)
        ? (TEMPERATURE_THRESHOLD - normalTempBaseline) : 25.0f;
    float temperatureHealth = 100.0f -
        (fmaxf(0.0f, temperature - normalTempBaseline) / tempSpan) * 30.0f;

    vibrationHealth = constrain(vibrationHealth, 0.0f, 100.0f);
    currentHealth = constrain(currentHealth, 0.0f, 100.0f);
    temperatureHealth = constrain(temperatureHealth, 0.0f, 100.0f);

    const float rawHealth =
        (0.35f * vibrationHealth) +
        (0.35f * currentHealth) +
        (0.30f * temperatureHealth);

    // Less lag than the old 70% previous-value weighting.
    float motorHealth = (0.60f * previousHealth) + (0.40f * rawHealth);
    motorHealth = constrain(motorHealth, 0.0f, 100.0f);
    previousHealth = motorHealth;
    return motorHealth;
}

inline float calculateServiceIndex(float motorHealth)
{
    // This is a health-derived index, NOT a time-to-failure estimate.
    if (motorHealth < 0.0f) return -1.0f;
    return constrain(motorHealth, 0.0f, 100.0f);
}

inline String maintenanceAdvice(float motorHealth)
{
    if (motorHealth < 0.0f) return "N/A - motor not running";
    if (motorHealth > 80.0f) return "Healthy";
    if (motorHealth > 50.0f) return "Service Soon";
    return "Immediate Maintenance Required";
}

#endif
