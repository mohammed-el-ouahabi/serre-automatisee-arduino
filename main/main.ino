/*
  Nom      : EL OUAHABI Mohammed
  Fichier  : main.ino
  Fonction : programme principal serre automatisee
  Carte    : Arduino Micro
*/
#include "LM35.h"
#include "Signal1MHz.h"
#include "BaseTemps1s.h"
#include "CapteurHumidite.h"
#include "AffichageOLED.h"

// ----------------------
// Broches
// ----------------------
const int key0  = 7;
const int valve = 4;
const int heat  = 5;
const int fan   = 6;
const int D0    = 11;

// ----------------------
// Capteurs
// ----------------------
LM35 Text(A0);
LM35 Tint(A3);
CapteurHumidite humidite(A4);

// ----------------------
// Variables globales
// ----------------------
volatile int consigne = 25;
int dureeValve = 0;
float consigneHum = 20.0;

// ----------------------
// Interruption bouton
// ----------------------
void key0ISR()
{
  consigne++;
  if (consigne > 28) consigne = 18;
}

// ----------------------
// Setup
// ----------------------
void setup()
{
  Serial.begin(9600);

  pinMode(key0, INPUT);
  pinMode(valve, OUTPUT);
  pinMode(heat, OUTPUT);
  pinMode(fan, OUTPUT);
  pinMode(D0, OUTPUT);

  digitalWrite(valve, LOW);
  analogWrite(heat, 0);
  analogWrite(fan, 0);
  digitalWrite(D0, LOW);

  attachInterrupt(digitalPinToInterrupt(key0), key0ISR, RISING);

  initSignal1MHz();
  initBaseTemps1s();
  initOLED();
}

// ----------------------
// Loop
// ----------------------
void loop()
{
  if (baseTempsEcoulee())
  {
    float Te = Text.getTemp_Degree(0);
    float Ti = Tint.getTemp_Degree(0);
    float U  = humidite.lireTension();
    float H  = humidite.lireHumidite();

    // --- Controle humidite ---
    if (H < consigneHum && dureeValve == 0)
    {
      dureeValve = 2;
      digitalWrite(valve, HIGH);
    }
    if (dureeValve > 0)
    {
      dureeValve--;
      if (dureeValve == 0) digitalWrite(valve, LOW);
    }

    // --- Regulation temperature (tout ou rien, zone morte +/- 1 C) ---
    bool heatOn = false;
    bool fanOn  = false;

    if (Ti < consigne - 1)
    {
      analogWrite(heat, 255); analogWrite(fan, 0);
      heatOn = true;
      digitalWrite(D0, LOW);
    }
    else if (Ti > consigne + 1)
    {
      analogWrite(heat, 0); analogWrite(fan, 255);
      fanOn = true;
      digitalWrite(D0, LOW);
    }
    else
    {
      analogWrite(heat, 0); analogWrite(fan, 0);
      digitalWrite(D0, HIGH);
    }

    // --- Affichage ---
    oledPrint(Te, Ti, H, consigne);

    Serial.print("Tint = ");   Serial.print(Ti); Serial.print(" C  ");
    Serial.print("U = ");      Serial.print(U);  Serial.print(" V  ");
    Serial.print("H = ");      Serial.print(H);  Serial.print(" %  ");
    Serial.print("VALVE = ");  Serial.print(digitalRead(valve) ? "ON" : "OFF");
    Serial.print("  HEAT = "); Serial.print(heatOn ? "ON" : "OFF");
    Serial.print("  FAN = ");  Serial.println(fanOn ? "ON" : "OFF");
  }
}
