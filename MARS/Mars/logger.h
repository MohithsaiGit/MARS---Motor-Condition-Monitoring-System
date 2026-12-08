#ifndef LOGGER_H
#define LOGGER_H

#include "config.h"


// ============================================================
// LOGGER MODE
// ============================================================
int loggerMode = LOG_INFO;


// ============================================================
// INITIALIZE LOGGER
// ============================================================
void initLogger()
{
    Serial.begin(115200);

    delay(500);

    Serial.println();
    Serial.println("=================================");
    Serial.println("      MOTOR MIND AI LOGGER");
    Serial.println("=================================");

    Serial.println("Commands:");
    Serial.println("d = DEBUG");
    Serial.println("i = INFO");
    Serial.println("c = DATASET");

    Serial.println("=================================");
}


// ============================================================
// CHECK SERIAL COMMAND
// ============================================================
void checkLoggerCommand()
{
    if (Serial.available())
    {
        char command = Serial.read();

        if (command == 'd')
        {
            loggerMode = LOG_DEBUG;
            Serial.println("Logger: DEBUG");
        }

        else if (command == 'i')
        {
            loggerMode = LOG_INFO;
            Serial.println("Logger: INFO");
        }

        else if (command == 'c')
        {
            loggerMode = LOG_DATASET;
            Serial.println("Logger: DATASET");
        }
    }
}


// ============================================================
// DEBUG LOG
// ============================================================
void logDebug(
    float vibRMS,
    float vibMean,
    float vibStdDev,
    float currentRMS,
    float currentMean,
    float currentStdDev,
    float rpm,
    float temperature,
    int prediction,
    String fault,
    float health
)
{
    if (loggerMode != LOG_DEBUG)
        return;

    Serial.println("----------- DEBUG -----------");

    Serial.print("Vib RMS: ");
    Serial.println(vibRMS, 4);

    Serial.print("Vib Mean: ");
    Serial.println(vibMean, 4);

    Serial.print("Vib StdDev: ");
    Serial.println(vibStdDev, 4);

    Serial.print("Current RMS: ");
    Serial.println(currentRMS, 4);

    Serial.print("Current Mean: ");
    Serial.println(currentMean, 4);

    Serial.print("Current StdDev: ");
    Serial.println(currentStdDev, 4);

    Serial.print("RPM: ");
    Serial.println(rpm, 2);

    Serial.print("Temperature: ");
    Serial.println(temperature, 2);

    Serial.print("AI Prediction: ");
    Serial.println(prediction);

    Serial.print("Fault: ");
    Serial.println(fault);

    Serial.print("Health: ");
    Serial.println(health, 2);

    Serial.println("-----------------------------");
}


// ============================================================
// INFO LOG
// ============================================================
void logInfo(
    float rpm,
    float temperature,
    float health,
    String fault
)
{
    if (loggerMode != LOG_INFO)
        return;

    Serial.print("RPM: ");
    Serial.print(rpm, 1);

    Serial.print(" | Temp: ");
    Serial.print(temperature, 1);

    Serial.print(" | Health: ");
    Serial.print(health, 1);

    Serial.print(" | Status: ");
    Serial.println(fault);
}


// ============================================================
// DATASET LOG
// ============================================================
void logDataset(
    unsigned long timestamp,
    float vibRMS,
    float vibMean,
    float vibStdDev,
    float currentRMS,
    float currentMean,
    float currentStdDev,
    float rpm,
    float temperature,
    int prediction,
    String fault
)
{
    if (loggerMode != LOG_DATASET)
        return;

    Serial.print(timestamp);
    Serial.print(",");

    Serial.print(vibRMS, 4);
    Serial.print(",");

    Serial.print(vibMean, 4);
    Serial.print(",");

    Serial.print(vibStdDev, 4);
    Serial.print(",");

    Serial.print(currentRMS, 4);
    Serial.print(",");

    Serial.print(currentMean, 4);
    Serial.print(",");

    Serial.print(currentStdDev, 4);
    Serial.print(",");

    Serial.print(rpm, 2);
    Serial.print(",");

    Serial.print(temperature, 2);
    Serial.print(",");

    Serial.print(prediction);
    Serial.print(",");

    Serial.println(fault);
}

#endif