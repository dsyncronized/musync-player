/* Credit goes to:
    MoThunderz for the rotary encoder implementation
*/

#include "rotary.h"

#include "config/config.h"

#include <Arduino.h>
#include <cstdint>
#include <stdint.h>

static unsigned long _lastIncReadTime = micros();
static unsigned long _lastDecReadTime = micros();
static unsigned long _pauseLength = 25000UL;
static int _fastIncrement = 4;
static constexpr unsigned long buttonDebounceMs = 25;
static constexpr unsigned long longPressTimeMs = 250;
static constexpr unsigned long multiPressTimeMs = 150;
static bool switchRawState = HIGH;
static bool switchStableState = HIGH;
static unsigned long switchStateChangedAt = 0;
static unsigned long buttonPressedAt = 0;
static unsigned long lastButtonReleaseAt = 0;
static bool longPressTriggered = false;
static uint8_t pressCount = 0;

volatile int16_t rotaryDelta = 0;
volatile bool buttonActive = false;

volatile bool buttonLongPress = false;
volatile bool buttonShortPress = false;
volatile bool buttonTriplePress = false;

static volatile bool waitingForDoublePress = false;
volatile bool buttonDoublePress = false;

bool initializeRotaryEncoder() {
#ifdef UI_EMULATOR
  return true;
#else
  pinMode(encoder0PinA, INPUT_PULLUP);
  pinMode(encoder0PinB, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(encoder0PinA), readEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(encoder0PinB), readEncoder, CHANGE);

  pinMode(encoder0Switch, INPUT_PULLUP);
  switchRawState = digitalRead(encoder0Switch);
  switchStableState = switchRawState;
  switchStateChangedAt = millis();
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

void serviceRotaryButton() {
#ifdef UI_EMULATOR
  return;
#else
  const unsigned long now = millis();
  const bool rawState = digitalRead(encoder0Switch);

  if (rawState != switchRawState) {
    switchRawState = rawState;
    switchStateChangedAt = now;
  }

  if (switchRawState != switchStableState &&
      now - switchStateChangedAt >= buttonDebounceMs) {
    switchStableState = switchRawState;

    if (switchStableState == LOW) {
      buttonActive = true;
      buttonPressedAt = now;
      longPressTriggered = false;
      buttonLongPress = false;
    } else {
      buttonActive = false;
      buttonLongPress = false;
      if (!longPressTriggered) {
        ++pressCount;
        waitingForDoublePress = true;
        lastButtonReleaseAt = now;
      }
      longPressTriggered = false;
    }
  }

  if (buttonActive && !longPressTriggered &&
      now - buttonPressedAt >= longPressTimeMs) {
    buttonLongPress = true;
    longPressTriggered = true;
  }

  if (waitingForDoublePress && !buttonActive &&
      now - lastButtonReleaseAt >= multiPressTimeMs) {
    if (pressCount == 1) {
      buttonShortPress = true;
    } else if (pressCount == 2) {
      buttonDoublePress = true;
    } else if (pressCount >= 3) {
      buttonTriplePress = true;
    }
    pressCount = 0;
    waitingForDoublePress = false;
  }
#endif
}
