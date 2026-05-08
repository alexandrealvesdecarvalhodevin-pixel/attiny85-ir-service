#include <Arduino.h>
#include <avr/io.h>
#include "TinySoftPWM.h"

#define IR_PIN PB1   // pino físico 6

// ================= LOW LEVEL =================

static inline void carrier_on(void) {
  TCCR1 |= (1 << COM1A1);
}

static inline void carrier_off(void) {
  TCCR1 &= ~(1 << COM1A1);
  PORTB &= ~(1 << IR_PIN);
}

// ================= TIMING =================

static void mark(uint16_t us) {
  carrier_on();
  delayMicroseconds(us);
}

static void space(uint16_t us) {
  carrier_off();
  delayMicroseconds(us);
}

// ================= INIT =================

void TinySoftPWM_begin(void) {

  DDRB |= (1 << IR_PIN);

  TCCR1 = 0;
  GTCCR = 0;

  TCCR1 |= (1 << PWM1A);   // Fast PWM
  TCCR1 |= (1 << CS10);    // prescaler 1 (8MHz)

  OCR1C = 210;   // 38kHz para 8MHz
  OCR1A = 70;    // ~33% duty

  carrier_off();
}

void TinySoftPWM_end(void) {
  carrier_off();
}

// ================= BIT SEND =================

// 32 bits LSB first
static void send32(uint32_t data) {

  for (uint8_t i = 0; i < 32; i++) {

    mark(560);

    if (data & 0x00000001UL)
      space(1690);
    else
      space(560);

    data >>= 1;   // LSB first
  }
}

// ================= RAW SAMSUNG =================

void TinySoftPWM_sendSamsungRaw32(uint32_t rawData) {

  mark(4500);
  space(4500);

  send32(rawData);

  mark(560);
  carrier_off();
}