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

bool Harmona::isPlaying() const {
  return _playing;
}

void Harmona::play(const ToneStep* seq, uint8_t len) {
  off();
  _seq = seq;
  _len = len;
  _idx = 0;
  _playing = true;
  _toneOn = false;
  _ts = millis();
}

void Harmona::update() {
  if (!_playing || !_seq)
    return;

  unsigned long now = millis();
  const ToneStep& s = _seq[_idx];

  if (_toneOn) {

    if (now - _ts >= s.on) {
      off();
      _toneOn = false;
      _ts = now;
    }
  } else {

    if (now - _ts >= s.off) {
      _idx++;
      if (_idx >= _len) {
        _playing = false;
        off();
      } else {
        tone(_seq[_idx].freq);
        _toneOn = true;
        _ts = now;
      }
    }
  }
}

void Harmona::success() {
  static const ToneStep seq[] = {
    {392, 150, 40},
    {523, 150, 40},
    {659, 150, 40},
    {784, 200, 0},
  };
  play(seq, sizeof(seq) / sizeof(seq[0]));
}

void Harmona::failed() {
  static const ToneStep seq[] = {
    {784, 150, 40},
    {659, 150, 40},
    {523, 150, 40},
    {392, 200, 0},
  };
  play(seq, sizeof(seq) / sizeof(seq[0]));
}

void Harmona::failedLong() {
  static const ToneStep seq[] = {
    {800, 200, 40},
    {600, 220, 40},
    {450, 260, 60},
    {300, 400, 0},
  };
  play(seq, sizeof(seq) / sizeof(seq[0]));
}

void Harmona::start() {
  static const ToneStep seq[] = {
    {392, 120, 40},
    {523, 120, 40},
    {784, 180, 0},
  };
  play(seq, sizeof(seq) / sizeof(seq[0]));
}

void Harmona::go() {
  static const ToneStep seq[] = {
    {1200, 80, 30},
    {1600, 120, 0},
  };
  play(seq, sizeof(seq) / sizeof(seq[0]));
}

void Harmona::victory() {
  static const ToneStep seq[] = {
    {523, 180, 40},
    {659, 180, 40},
    {784, 180, 40},
    {1047, 250, 0},
  };
  play(seq, sizeof(seq) / sizeof(seq[0]));
}

void Harmona::victoryLong() {
  static const ToneStep seq[] = {
    {523, 180, 40},
    {659, 180, 40},
    {784, 180, 40},
    {988, 220, 60},
    {1047, 220, 60},
    {1319, 320, 0},
  };
  play(seq, sizeof(seq) / sizeof(seq[0]));
}
