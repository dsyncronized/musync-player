#pragma once

extern volatile int counter;
extern volatile bool buttonShortPress;
extern volatile bool buttonLongPress;
extern volatile bool buttonDoublePress;
extern volatile bool buttonTriplePress;
void initializeRotaryEncoder();
void readEncoder();
void readSwitch();
