#include "Harmona.h"

#define CH 0
#define FQ 2000
#define RS 8

Harmona::Harmona(int p) : pin(p) {}

void Harmona::begin() {
  ledcSetup(CH, FQ, RS);
  ledcAttachPin(pin, CH);
}

void Harmona::tone(uint16_t freq) {
  ledcWriteTone(CH, freq);
}

void Harmona::off() {
  ledcWriteTone(CH, 0);
}

void Harmona::beep(uint16_t freq, uint16_t duration_on, uint16_t duration_off) {
  tone(freq);
  delay(duration_on);
  off();
  delay(duration_off);
}

void Harmona::success() {
  const uint16_t notes[][2] = {
    {392, 150},
    {523, 150},
    {659, 150},
    {784, 200},
  };
  for (const auto& n : notes) {
    beep(n[0], n[1]);
  }
}

void Harmona::failed() {
  const uint16_t notes[] = {784, 659, 523, 392};
  for (const uint16_t n : notes) {
    beep(n);
  }
}

void Harmona::start() {
  const uint16_t notes[][2] = {
    {392, 120},
    {523, 120},
    {784, 180},
  };
  for (const auto& n : notes) {
    beep(n[0], n[1]);
  }
}

void Harmona::victory() {
  const uint16_t notes[] = {523, 659, 784, 1047};
  for (const uint16_t n : notes) {
    beep(n, 180);
  }
}
