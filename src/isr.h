/**
 * @file isr.h
 *
 * @brief Timer - ISR for PID calculation and heater relay output
 *
 */

#pragma once

#include "hardware/Relay.h"

extern double pidOutput;

unsigned int isrCounter = 0;  // counter for ISR
unsigned int isrWatchdog = 0; // test to verify ISR active
unsigned long windowStartTime;
unsigned int windowSize = 1000;

// Steam pump pulsing, controlled by loopSteamPulse() in main.cpp
volatile bool steamPulseActive = false;
volatile unsigned int steamPulseOnMs = 0;
volatile unsigned int steamPulsePeriodMs = 0;
unsigned int steamPulseCounter = 0;

void IRAM_ATTR onTimer() {
    if (pidOutput <= isrCounter) {
        heaterRelay->off();
    }
    else {
        heaterRelay->on();
    }

    if (steamPulseActive) {
        if (steamPulseCounter < steamPulseOnMs) {
            pumpRelay->on();
        }
        else {
            pumpRelay->off();
        }

        steamPulseCounter += 10;

        if (steamPulseCounter >= steamPulsePeriodMs) {
            steamPulseCounter = 0;
        }
    }

    isrWatchdog++;
    isrCounter += 10; // += 10 because one tick = 10ms

    // set PID output as relay commands
    if (isrCounter >= windowSize) {
        isrCounter = 0;
    }
}

/**
 * @brief Initialize hardware timers
 */
void initTimer1() {
    timer = timerBegin(0, 80, true);
    timerAttachInterrupt(timer, &onTimer, true);
    timerAlarmWrite(timer, 10000, true); // set to automatically restart
}

void enableTimer1() {
    timerAlarmEnable(timer);
}

void disableTimer1() {
    timerAlarmDisable(timer);
}

bool isTimer1Enabled() {
    return timerAlarmEnabled(timer);
}