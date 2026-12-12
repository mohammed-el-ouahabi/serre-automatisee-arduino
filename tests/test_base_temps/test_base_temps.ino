/*
  Nom      : EL OUAHABI Mohammed
  Fonction : Base de temps de 1 seconde avec TIMER3 (premier test)
  Carte    : Arduino Micro
*/
#include <avr/interrupt.h>

const int LED_D0 = 11;
volatile bool top_1s = false;

void initTimer3_1s()
{
  cli();
  TCCR3A = 0;
  TCCR3B = 0;
  TCCR3B |= (1 << CS32) | (1 << CS30);   // prescaler 1024
  TCNT3 = 49911;                          // 1 seconde
  TIMSK3 |= (1 << TOIE3);                 // interruption overflow
  sei();
}

ISR(TIMER3_OVF_vect)
{
  TCNT3 = 49911;
  top_1s = true;
}

void setup()
{
  pinMode(LED_D0, OUTPUT);
  digitalWrite(LED_D0, LOW);
  Serial.begin(9600);
  initTimer3_1s();
}

void loop()
{
  if (top_1s)
  {
    top_1s = false;
    digitalWrite(LED_D0, !digitalRead(LED_D0));
    Serial.println("1 seconde");
  }
}
