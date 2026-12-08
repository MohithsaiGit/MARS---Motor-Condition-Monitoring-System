#ifndef IOT_BLYNK_H
#define IOT_BLYNK_H

#include "config.h"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

extern BlynkTimer timer;

extern float tempC;
extern float vibRMS;
extern float currentRMS;
extern float motorhealth;
extern float rpm;
extern float RUL;

extern bool normalLED;
extern bool warningLED;
extern bool faultLED;
extern bool buzzer;

extern String fault;
extern String maintenance;
extern bool alertSent;

inline void sendDataToBlynk()
{
    if (!Blynk.connected())
        return;

    Blynk.virtualWrite(V0, tempC);
    Blynk.virtualWrite(V1, vibRMS);
    Blynk.virtualWrite(V2, currentRMS);
    Blynk.virtualWrite(V3, motorhealth);
    Blynk.virtualWrite(V4, fault);
    Blynk.virtualWrite(V5, rpm);
    Blynk.virtualWrite(V6, normalLED);
    Blynk.virtualWrite(V7, warningLED);
    Blynk.virtualWrite(V8, faultLED);
    Blynk.virtualWrite(V9, buzzer);
    Blynk.virtualWrite(V10, RUL);
    Blynk.virtualWrite(V11, maintenance);
}

inline void checkMotorAlert(float health)
{
    if (!Blynk.connected())
        return;

    if (health >= 0.0f && health < HEALTH_CRITICAL_LEVEL && !alertSent)
    {
        Blynk.logEvent(
            "motor_fault",
            "Motor health critical! Maintenance required."
        );
        alertSent = true;
    }

    if (health > HEALTH_WARNING_LEVEL)
        alertSent = false;
}

// ============================================================
// NON-BLOCKING CONNECTION MANAGEMENT
// ============================================================
inline void manageWiFi()
{
    static unsigned long lastAttempt = 0;
    const unsigned long now = millis();

    if (WiFi.status() != WL_CONNECTED)
    {
        if (now - lastAttempt >= BLYNK_RECONNECT_INTERVAL_MS)
        {
            lastAttempt = now;

            WiFi.mode(WIFI_STA);
            WiFi.begin(WIFI_SSID, WIFI_PASS);

            Serial.println("WiFi connection attempt...");
        }
        return;
    }

    if (!Blynk.connected() &&
        now - lastAttempt >= BLYNK_RECONNECT_INTERVAL_MS)
    {
        lastAttempt = now;

        Serial.println("Blynk connection attempt...");
        Blynk.config(BLYNK_AUTH_TOKEN);

        if (Blynk.connect(1000))
            Serial.println("Blynk connected");
        else
            Serial.println("Blynk connection failed");
    }
}

#endif
