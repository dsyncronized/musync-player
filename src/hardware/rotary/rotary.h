#pragma once
#include <cstdint>

extern volatile int16_t rotaryDelta;
extern volatile bool buttonActive;
extern volatile bool buttonShortPress;
extern volatile bool buttonLongPress;
extern volatile bool buttonDoublePress;
extern volatile bool buttonTriplePress;
bool initializeRotaryEncoder();
void readEncoder();
void serviceRotaryButton();
void serviceEmulatorInput();
