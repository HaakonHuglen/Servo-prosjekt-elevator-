#pragma once
#include <Arduino.h>
#include "Config.h"

// Container for knappemoduler (som i diagrammet)
// Hall_buttons og Elevator_buttons som egne “moduler”
class Hall_buttons {
public:
  Hall_buttons() : outsidebuttons(0) {}
  void hall_buttons_setup();     // legg inn dine pinner her om du vil
  int  hall_buttons();           // returner etasje + retning (her: stub)
  int  outsidebuttons;           // placeholder (som i diagrammet)
};

class Elevator_buttons {
public:
  Elevator_buttons(const uint8_t pins[4]);
  void elevator_buttons_setup();
  int  elevator_buttons();       // -1 hvis ingen, ellers 1..4

  const int button_1;  // pinner som i diagrammet (const int)
  const int button_2;
  const int button_3;
  const int button_4;

private:
  uint8_t _pins[4];
};

class Buttons {
public:
  Buttons(const uint8_t pins_inside[4]) : elev(pins_inside) {}
  Hall_buttons hall;
  Elevator_buttons elev;
};

// =================== Emergency Button ===================
class Emergency_button {
public:
  explicit Emergency_button(uint8_t pin);
  void emergency_setup();
  void emergency_update();    // leser knapp og toggler tilstand
  bool is_active() const;     // true når emergency er aktiv
private:
  uint8_t _pin;
  bool    _active;
  bool    _last_level;
  unsigned long _last_ms;
};

