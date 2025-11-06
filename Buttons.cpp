#include "Buttons.h"

void Hall_buttons::hall_buttons_setup() {
  // Evt. sett opp pinner for opp/ned ute i hall (om du har)
}
int Hall_buttons::hall_buttons() {
  // Returner -1 hvis ingen, eller etasje (1..4). Retning kan du encode selv ved behov.
  return -1;
}

Elevator_buttons::Elevator_buttons(const uint8_t pins[4])
: button_1(pins[0]), button_2(pins[1]), button_3(pins[2]), button_4(pins[3]) {
  for (int i=0;i<4;++i) _pins[i]=pins[i];
}

void Elevator_buttons::elevator_buttons_setup() {
  for (int i=0;i<4;++i) pinMode(_pins[i], INPUT_PULLUP);
}

int Elevator_buttons::elevator_buttons() {
  // AKTIV HIGH:
  for (int f = 1; f <= 4; ++f) {
    int idx = f - 1;
    if (digitalRead(_pins[idx]) == HIGH) {
      delay(25);
      if (digitalRead(_pins[idx]) == HIGH)
        return f;
    }
  }
  return -1;
}

// =================== Emergency Button ===================
Emergency_button::Emergency_button(uint8_t pin)
: _pin(pin), _active(false), _last_level(HIGH), _last_ms(0) {}

void Emergency_button::emergency_setup() {
  // Antar knapp til GND med intern pull-up
  pinMode(_pin, INPUT_PULLUP);
  _last_level = digitalRead(_pin);
}

void Emergency_button::emergency_update() {
  bool level = digitalRead(_pin);
  unsigned long now = millis();

  // Enkel debounce (30 ms)
  if (now - _last_ms < 30) {
    _last_level = level;
    return;
  }

  // Toggling på FALLING edge (HIGH → LOW)
  if (_last_level == HIGH && level == LOW) {
    _active = !_active;
    _last_ms = now;
  }
  _last_level = level;
}

bool Emergency_button::is_active() const { return _active; }

