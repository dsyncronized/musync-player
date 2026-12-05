#pragma once
#include <Arduino.h>

class Settings {
public:
  int volume = 50;
  bool shuffle = false;

  void setVolume(int value) {
    volume = constrain(value, 0, 100);
  }
};

extern Settings settings;
