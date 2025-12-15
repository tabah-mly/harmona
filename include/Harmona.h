#pragma once
#include <Arduino.h>

struct ToneStep {
  uint16_t freq;
  uint16_t on;
  uint16_t off;
};

class Harmona {
public:
  explicit Harmona(int pin);

  void begin();

  void tone(uint16_t freq);
  void off();

  void play(const ToneStep* seq, uint8_t len);
  void update();
  bool isPlaying() const;

  void success();
  void failed();
  void failedLong();
  void start();
  void go();
  void victory();
  void victoryLong();

private:
  int pin;

  const ToneStep* _seq = nullptr;
  uint8_t _len = 0;
  uint8_t _idx = 0;

  bool _playing = false;
  bool _toneOn = false;

  unsigned long _ts = 0;
};
