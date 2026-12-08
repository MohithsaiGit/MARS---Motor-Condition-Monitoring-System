
#ifndef ALERTS_H
#define ALERTS_H

#include "config.h"

inline bool checkWarningState(float motorHealth)
{
    return motorHealth >= 0.0f &&
           motorHealth < HEALTH_WARNING_LEVEL;
}

inline void updateAlerts(const String &fault, bool warningState)
{
    // Turn off all outputs before setting the current status.
    digitalWrite(LED_NORMAL, LOW);
    digitalWrite(LED_WARNING, LOW);
    digitalWrite(LED_FAULT, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    if (fault == "STARTING")
    {
        return;
    }
    else if (fault == "STOPPED")
    {
        digitalWrite(LED_FAULT, HIGH);
        digitalWrite(BUZZER_PIN, HIGH);
    }
    else if (fault == "NORMAL")
    {
        // NORMAL is always green.
        digitalWrite(LED_NORMAL, HIGH);
    }
    else if (fault == "OVERLOAD" || fault == "IMBALANCE")
    {
        digitalWrite(LED_WARNING, HIGH);
    }
    else if (fault == "OVERHEAT")
    {
        digitalWrite(LED_FAULT, HIGH);
        digitalWrite(BUZZER_PIN, HIGH);
    }
}

#endif
