#ifndef FEATURES_H
#define FEATURES_H

// =================================================
// MOTOR FEATURE STRUCTURE
// Order must match the trained ML dataset.
// =================================================
struct MotorFeatures
{
    float vibRMS;       // feature 0
    float vibMean;      // feature 1
    float vibStdDev;    // feature 2

    float currentRMS;   // feature 3
    float currentMean;  // feature 4
    float currentStdDev;// feature 5

    float rpm;          // feature 6
    float temperature;  // feature 7
};

// =================================================
// BUILD FEATURE ARRAY
// =================================================
inline void buildFeatureArray(
    const MotorFeatures &f,
    float features[8])
{
    features[0] = f.vibRMS;
    features[1] = f.vibMean;
    features[2] = f.vibStdDev;

    features[3] = f.currentRMS;
    features[4] = f.currentMean;
    features[5] = f.currentStdDev;

    features[6] = f.rpm;
    features[7] = f.temperature;
}

#endif
