#include "Step_motor.h"
#include <SPI.h>
void dacWrite(uint16_t val){           // 0..4095
  digitalWrite(SS, LOW);
  SPI.transfer(0x30 | ((val>>8)&0x0F)); // MCP4922: ch A, buf, gain=1, active
  SPI.transfer(val & 0xFF);
  digitalWrite(SS, HIGH);
}

Step_motor::Step_motor(uint8_t enA, uint8_t phA, uint8_t enB, uint8_t phB, int steps_per_action)
: _enA(enA), _phA(phA), _enB(enB), _phB(phB), steps(steps_per_action) {}

void Step_motor::step_motor_setup() {
  pinMode(_enA, OUTPUT); pinMode(_phA, OUTPUT);
  pinMode(_enB, OUTPUT); pinMode(_phB, OUTPUT);
  digitalWrite(_enA, HIGH); digitalWrite(_enB, HIGH);
}
void Step_motor::opendoor()  { stepCCW(steps); }  
void Step_motor::closedoor() { stepCCW(steps);  }  


void Step_motor::stepCW(int s)  { sequence(s, true);  }
void Step_motor::stepCCW(int s) { sequence(s, false); }

void Step_motor::sequence(int s, bool cw) {
  // Slower is safer — øk step-pausen litt om nødvendig
  const int dly = 4000; // µs, juster ved behov

  for (int i = 0; i < s/4; ++i) {
    if (cw) {
      // FULL-STEP SEKVENS (CW):
      // 1)  A=+  B=-
      digitalWrite(_enA, HIGH); digitalWrite(_phA, HIGH);
      digitalWrite(_enB, HIGH); digitalWrite(_phB, LOW);   delayMicroseconds(dly);
      // 2)  A=-  B=-
      digitalWrite(_enA, HIGH); digitalWrite(_phA, LOW);
      digitalWrite(_enB, HIGH); digitalWrite(_phB, LOW);   delayMicroseconds(dly);
      // 3)  A=-  B=+
      digitalWrite(_enA, HIGH); digitalWrite(_phA, LOW);
      digitalWrite(_enB, HIGH); digitalWrite(_phB, HIGH);  delayMicroseconds(dly);
      // 4)  A=+  B=+
      digitalWrite(_enA, HIGH); digitalWrite(_phA, HIGH);
      digitalWrite(_enB, HIGH); digitalWrite(_phB, HIGH);  delayMicroseconds(dly);
    } else {
      // FULL-STEP SEKVENS (CCW): omvendt rekkefølge
      // 1)  A=+  B=+
      digitalWrite(_enA, HIGH); digitalWrite(_phA, HIGH);
      digitalWrite(_enB, HIGH); digitalWrite(_phB, HIGH);  delayMicroseconds(dly);
      // 2)  A=-  B=+
      digitalWrite(_enA, HIGH); digitalWrite(_phA, LOW);
      digitalWrite(_enB, HIGH); digitalWrite(_phB, HIGH);  delayMicroseconds(dly);
      // 3)  A=-  B=-
      digitalWrite(_enA, HIGH); digitalWrite(_phA, LOW);
      digitalWrite(_enB, HIGH); digitalWrite(_phB, LOW);   delayMicroseconds(dly);
      // 4)  A=+  B=-
      digitalWrite(_enA, HIGH); digitalWrite(_phA, HIGH);
      digitalWrite(_enB, HIGH); digitalWrite(_phB, LOW);   delayMicroseconds(dly);
    }
  }
}

