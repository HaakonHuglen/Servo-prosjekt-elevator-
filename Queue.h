#pragma once
#include <Arduino.h>
#include "Config.h"

// Planlegger som velger neste etasje (REQ16).
// Holder tre typer forespørsler pr. etasje: inside, hall_up, hall_down.
class Queue {
public:
  Queue();

  void queue_setup(); // (tom init – finnes for symmetri/utvidelser)

  // legg til forespørsler
  void add_inside(int floor);
  void add_hall_up(int floor);
  void add_hall_down(int floor);

    // Velg neste mål i henhold til REQ16.
  // Oppdaterer 'direction' ved behov. Returnerer -1 hvis ingen forespørsel.
  int  queue(int current_floor, Dir &direction);

  // Fjern forespørsler på gitt etasje (kalles når døren står helt åpen)
  void clear_at(int floor);

  // Status/spørsmål
  bool any_above(int floor) const; // finnes noe over?
  bool any_below(int floor) const; // finnes noe under?
  bool any_requests() const;      // finnes noe i det hele tatt?

  int target_floor; // sist valgte mål (valgfri tilstand)

private:
  // Map MIN_FLOOR..MAX_FLOOR -> 0..N-1
  int idx(int floor) const { return floor - MIN_FLOOR; }

    // Forespørsler pr. etasje
  bool inside[MAX_FLOOR - MIN_FLOOR + 1];
  bool hall_up[MAX_FLOOR - MIN_FLOOR + 1];
  bool hall_down[MAX_FLOOR - MIN_FLOOR + 1];

  // Velg neste i gitt retning (SCAN-prinsipp)
  int pick_in_direction(int current_floor, Dir dir) const;
};
