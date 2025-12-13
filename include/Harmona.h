#pragma once
#include <Arduino.h>

class Harmona {
public:
  Harmona(int pin);

  void begin();
  void tone(uint16_t freq);
  void off();
  void beep(uint16_t freq, uint16_t duration_on = 200, uint16_t duration_off = 0);
  void success();
  void failed();
  void start();
  void victory();

private:
  int pin;
};
