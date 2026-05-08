#include <avr/sleep.h>
#include <avr/interrupt.h>
#include "TinyPower.h"

void TinyPower_sleep(void) {

  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
  sleep_enable();

  sei();
  sleep_cpu();

  sleep_disable();
}