/*
  Nom      : EL OUAHABI Mohammed
  Fichier  : BaseTemps1s.cpp
  Fonction : timer 1 seconde
*/
#include "Arduino.h"
#include <avr/interrupt.h>
#include "BaseTemps1s.h"

volatile bool top1s = false;

void initBaseTemps1s()
{
  cli();
  TCCR3A = 0;
  TCCR3B = 0;
  TCCR3B |= (1 << CS32) | (1 << CS30);   // prescaler 1024
  TCNT3 = 49911;                          // 65536 - 15625 -> 1 s
  TIMSK3 |= (1 << TOIE3);                 // interruption overflow
  sei();
}

bool baseTempsEcoulee()
{
  if (top1s) { top1s = false; return true; }
  return false;
}

ISR(TIMER3_OVF_vect)
{
  TCNT3 = 49911;
  top1s = true;
}
