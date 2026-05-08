#include <avr/io.h>
#include <avr/interrupt.h>
#include "TinyWake.h"

#define WAKE_PIN PB3   // pino físico 2

void TinyWake_init(void) {

  DDRB  &= ~(1 << WAKE_PIN);  // entrada
  PORTB |=  (1 << WAKE_PIN);  // pull-up interno

  GIMSK |= (1 << PCIE);       // habilita PCINT
  PCMSK |= (1 << WAKE_PIN);   // habilita PB3

  sei();
}

ISR(PCINT0_vect) {
  // apenas acorda
}