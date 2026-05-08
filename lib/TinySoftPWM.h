#ifndef TINY_SOFT_PWM_H
#define TINY_SOFT_PWM_H

#include <stdint.h>

// Inicializa o PWM 38kHz no pino IR
void TinySoftPWM_begin(void);

// Desliga o PWM
void TinySoftPWM_end(void);

// Envia frame Samsung RAW 32 bits
void TinySoftPWM_sendSamsungRaw32(uint32_t rawData);

#endif