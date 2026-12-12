/*
  Nom      : EL OUAHABI Mohammed
  Fichier  : Signal1MHz.cpp
  Fonction : generation 1 MHz
*/
#include "Arduino.h"
#include <avr/interrupt.h>
#include "Signal1MHz.h"

void initSignal1MHz()
{
  pinMode(9, OUTPUT);
  cli();
  TCCR1A = 0;
  TCCR1B = 0;
  TCCR1B |= (1 << WGM12);    // mode CTC
  TCCR1A |= (1 << COM1A0);   // signal carre sur D9 (OC1A)
  TCCR1B |= (1 << CS10);     // prescaler = 1
  OCR1A = 7;                 // 16 MHz / (2 x (1 + 7)) = 1 MHz
  sei();
}
