#include <Arduino.h>
#include <TinyWake.h>
#include <TinySoftPWM.h>
#include <TinyPower.h>

#define DEBUG_LED   0
#define BUTTON_PIN  3

// --- Comandos Samsung (Base 32-bits) ---
#define CMD_POWER      0x19E60707UL  // Ação 1
#define CMD_VOL_UP     0xE0E0E01FUL  // Ação 2
#define CMD_MUTE       0xE0E0F00FUL  // Ação 3 (Aleatória: Mudo)
#define CMD_STOP_FRAME 0xFD020707UL  // Frame de finalização comum Samsung

#define LONG_PRESS_TIME    800
#define MULTICLICK_GAP     400
#define DEBOUNCE_TIME      30

bool buttonPressed() {
  return digitalRead(BUTTON_PIN) == LOW;
}

void blinkDebug(uint8_t times, int duration) {
  for (uint8_t i = 0; i < times; i++) {
    digitalWrite(DEBUG_LED, HIGH);
    delay(duration);
    digitalWrite(DEBUG_LED, LOW);
    if (i < times - 1) delay(duration);
  }
}

// Função que envia o comando 3 vezes (Rajada) para garantir que a TV receba
void sendIRBurst(uint32_t command, uint8_t blinks) {
  blinkDebug(blinks, 80);
  
  TinySoftPWM_begin();
  
  // Envia 2 vezes o comando principal
  TinySoftPWM_sendSamsungRaw32(command);
  delay(45);
  TinySoftPWM_sendSamsungRaw32(command);
  delay(45);
  
  // Envia o frame de finalização/fechamento
  TinySoftPWM_sendSamsungRaw32(CMD_STOP_FRAME);
  
  TinySoftPWM_end();
}

void enterSleep() {
  GIMSK |= (1 << PCIE);
  TinyPower_sleep();
  GIMSK &= ~(1 << PCIE);
}

void setup() {
  pinMode(DEBUG_LED, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  TinyWake_init();
  
  // Teste de velocidade (Flash rápido = 8MHz)
  blinkDebug(5, 20); 
}

void loop() {
  enterSleep();
  delay(DEBOUNCE_TIME);

  unsigned long pressStart = millis();

  // O clique que acordou
  while (buttonPressed()) {
    if (millis() - pressStart >= LONG_PRESS_TIME) {
      // AÇÃO 3: SEGURAR (Mute em rajada)
      sendIRBurst(CMD_MUTE, 3);
      while (buttonPressed()) delay(5);
      delay(DEBOUNCE_TIME);
      return;
    }
    delay(5);
  }

  delay(DEBOUNCE_TIME);

  // Espera segundo clique
  unsigned long secondWindow = millis();
  while (millis() - secondWindow < MULTICLICK_GAP) {
    if (buttonPressed()) {
      delay(DEBOUNCE_TIME);
      while (buttonPressed()) delay(5);
      delay(DEBOUNCE_TIME);
      
      // AÇÃO 2: CLIQUE DUPLO (Volume Up em rajada)
      sendIRBurst(CMD_VOL_UP, 2);
      return;
    }
    delay(5);
  }

  // AÇÃO 1: CLIQUE ÚNICO (Power em rajada)
  sendIRBurst(CMD_POWER, 1);
}
