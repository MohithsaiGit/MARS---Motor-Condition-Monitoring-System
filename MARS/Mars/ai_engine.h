#ifndef AI_ENGINE_H
#define AI_ENGINE_H

#include "config.h"
#include "motor_model.h"

extern Eloquent::ML::Port::DecisionTree model;
extern int abnormalCount;

// Keep the trained Decision Tree available for diagnostic output.
// Feature order: vibRMS, vibMean, vibStdDev, currentRMS,
// currentMean, currentStdDev, RPM, temperature.
inline int runAI(const float features[8])
{
    return model.predict(const_cast<float *>(features));
}

// Original trained model class mapping.
inline String classifyFault(int aiPrediction)
{
    switch (aiPrediction)
    {
        case 0: return "NORMAL";
        case 1: return "OVERLOAD";
        case 2: return "OVERHEAT";
        case 3: return "IMBALANCE";
        default: return "UNKNOWN";
    }
}

// Final status is governed by the requested physical thresholds.
// Priority: STOPPED > OVERHEAT > IMBALANCE > OVERLOAD > NORMAL.
// These are prototype thresholds; validate them against the real motor.
#define MARS_IMBALANCE_VIB_RMS 14.0f
#define MARS_OVERHEAT_TEMP_C   36.0f
#define MARS_OVERLOAD_CURRENT_A 1.5f

inline String updateFaultState(
    int aiPrediction,
    float rpm,
    float vibRMS,
    float tempC,
    float currentRMS)
{
    static String confirmedFault = "NORMAL";
    static String candidateFault = "NORMAL";
    static int candidateCount = 0;

    String detectedFault;

    // RPM threshold avoids relying on an exact zero from the IR sensor.
    if (rpm < RPM_MIN_VALID)
    {
        confirmedFault = "STOPPED";
        candidateFault = "STOPPED";
        candidateCount = 0;
        abnormalCount = 0;
        return "STOPPED";
    }

    // Each fault is primarily tied to its relevant physical measurement.
    if (tempC > MARS_OVERHEAT_TEMP_C)
    {
        detectedFault = "OVERHEAT";
    }
    else if (vibRMS > MARS_IMBALANCE_VIB_RMS)
    {
        detectedFault = "IMBALANCE";
    }
    else if (currentRMS > MARS_OVERLOAD_CURRENT_A)
    {
        detectedFault = "OVERLOAD";
    }
    else
    {
        // Ignore model OVERHEAT/IMBALANCE outputs when their physical
        // thresholds are not met. Keep raw prediction for diagnostics.
        detectedFault = "NORMAL";
    }

    if (detectedFault != candidateFault)
    {
        candidateFault = detectedFault;
        candidateCount = 1;
    }
    else if (candidateCount < ABNORMAL_CONFIRM_COUNT)
    {
        candidateCount++;
    }

    const int requiredCount =
        (detectedFault == "NORMAL") ? NORMAL_CONFIRM_COUNT
                                     : ABNORMAL_CONFIRM_COUNT;

    if (candidateCount >= requiredCount)
    {
        confirmedFault = detectedFault;
    }

    abnormalCount =
        (confirmedFault == "NORMAL" || confirmedFault == "STOPPED")
            ? 0 : candidateCount;

    return confirmedFault;
}

#endif
