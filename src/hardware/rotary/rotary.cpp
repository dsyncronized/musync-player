/* Credit goes to:
    MoThunderz for the rotary encoder implementation
*/

#include "rotary.h"

#include "config/config.h"

#include <Arduino.h>
#include <cstdint>
#include <freertos/FreeRTOS.h>
#include <freertos/timers.h>
#include <stdint.h>

TimerHandle_t buttonHoldTimerHandle;
void longPressCallback(TimerHandle_t timer);
void doublePressCallback(TimerHandle_t timer);

static unsigned long _lastIncReadTime = micros();
static unsigned long _lastDecReadTime = micros();
static unsigned long _pauseLength = 25000UL;
static int _fastIncrement = 4;

volatile int16_t rotaryDelta = 0;
int pressCount = 0;
volatile bool buttonActive = false;

volatile bool buttonLongPress = false;
volatile bool buttonShortPress = false;
volatile bool buttonTriplePress = false;

static unsigned long longPressTime = 250;
static unsigned long doublePressTime = 150;

volatile bool longPressTriggered = false;
volatile bool buttonDoublePress = false;
volatile bool waitingForDoublePress = false;

TimerHandle_t doublePressTimerHandle;

bool initializeRotaryEncoder() {
#ifdef UI_EMULATOR
  return true;
#else
  pinMode(encoder0PinA, INPUT_PULLUP);
  pinMode(encoder0PinB, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(encoder0PinA), readEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(encoder0PinB), readEncoder, CHANGE);

  pinMode(encoder0Switch, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(encoder0Switch), readSwitch, CHANGE);

  buttonHoldTimerHandle =
      xTimerCreate("LongPress", pdMS_TO_TICKS(longPressTime), pdFALSE, NULL,
                   longPressCallback);
  doublePressTimerHandle =
      xTimerCreate("DoublePress", pdMS_TO_TICKS(doublePressTime), pdFALSE, NULL,
                   doublePressCallback);

  if (buttonHoldTimerHandle == NULL || doublePressTimerHandle == NULL) {
    Serial.println("Failed to create rotary encoder timers");

    if (buttonHoldTimerHandle != NULL) {
      xTimerDelete(buttonHoldTimerHandle, 0);
      buttonHoldTimerHandle = NULL;
    }
    if (doublePressTimerHandle != NULL) {
      xTimerDelete(doublePressTimerHandle, 0);
      doublePressTimerHandle = NULL;
    }
    return false;
  }
  return true;
#endif
}

void serviceEmulatorInput() {
#ifdef UI_EMULATOR
  static char line[24];
  static uint8_t length = 0;
  while (Serial.available()) {
    char c = static_cast<char>(Serial.read());
    if (c != '\n' && c != '\r') {
      if (length < sizeof(line) - 1) line[length++] = c;
      continue;
    }
    line[length] = '\0';
    if (line[0] == 'R') {
      rotaryDelta = rotaryDelta + static_cast<int16_t>(atoi(line + 1));
    } else if (line[0] == 'B') {
      if (line[1] == 'S') buttonShortPress = true;
      else if (line[1] == 'L') buttonLongPress = true;
      else if (line[1] == 'D') buttonDoublePress = true;
      else if (line[1] == 'T') buttonTriplePress = true;
    }
    length = 0;
  }
#endif
}

void readEncoder() {
  static uint8_t old_AB = 3;
  static int8_t encval = 0;
  static const int8_t enc_states[] = {0,  -1, 1, 0, 1, 0, 0,  -1,
                                      -1, 0,  0, 1, 0, 1, -1, 0};

  old_AB <<= 2;
  if (digitalRead(encoder0PinA))
    old_AB |= 0x02; // Add current state of pin A
  if (digitalRead(encoder0PinB))
    old_AB |= 0x01; // Add current state of pin B

  encval += enc_states[(old_AB & 0x0f)];

  if (encval > 3) {
    int changevalue = 1;
    if ((micros() - _lastIncReadTime) < _pauseLength) {
      changevalue = _fastIncrement * changevalue;
    }
    _lastIncReadTime = micros();
    rotaryDelta = rotaryDelta + changevalue;
    encval = 0;
  } else if (encval < -3) {
    int changevalue = -1;
    if ((micros() - _lastDecReadTime) < _pauseLength) {
      changevalue = _fastIncrement * changevalue;
    }
    _lastDecReadTime = micros();
    rotaryDelta = rotaryDelta + changevalue;
    encval = 0;
  }
}

void longPressCallback(TimerHandle_t) {
  if (buttonActive && !longPressTriggered) {
    buttonLongPress = true;
    longPressTriggered = true;
  }
}

void doublePressCallback(TimerHandle_t) {
  if (waitingForDoublePress) {
    if (pressCount == 1) {
      buttonShortPress = true;
    } else if (pressCount == 2) {
      buttonDoublePress = true;
    } else if (pressCount == 3) {
      buttonTriplePress = true;
    }

    pressCount = 0;
    waitingForDoublePress = false;
  }
}

void IRAM_ATTR readSwitch() {
  BaseType_t higherPriorityTaskWoken = pdFALSE;

  if (digitalRead(encoder0Switch) == LOW) {
    if (!buttonActive) {
      buttonActive = true;
      buttonLongPress = false;
      longPressTriggered = false;

      if (waitingForDoublePress) {
        xTimerStopFromISR(doublePressTimerHandle, &higherPriorityTaskWoken);
      }

      xTimerStartFromISR(buttonHoldTimerHandle, &higherPriorityTaskWoken);
    }
  } else {
    if (buttonActive) {
      if (!longPressTriggered) {
        pressCount++;
        waitingForDoublePress = true;
        xTimerStopFromISR(doublePressTimerHandle, &higherPriorityTaskWoken);
        xTimerStartFromISR(doublePressTimerHandle, &higherPriorityTaskWoken);
      }

      buttonActive = false;
      buttonLongPress = false;
      longPressTriggered = false;
      xTimerStopFromISR(buttonHoldTimerHandle, &higherPriorityTaskWoken);
    }
  }

  if (higherPriorityTaskWoken) {
    portYIELD_FROM_ISR();
  }
}
