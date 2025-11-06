#pragma once
#include <Arduino.h>

class Step_motor {
public:
  Step_motor(uint8_t enA, uint8_t phA, uint8_t enB, uint8_t phB, int steps_per_action = 200);
  void step_motor_setup();
  void opendoor();
  void closedoor();
  int  steps;
  bool cw;
private:
  void stepCW(int steps);
  void stepCCW(int steps);
  void sequence(int steps, bool cw);
  uint8_t _enA,_phA,_enB,_phB;
};
