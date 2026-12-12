# Serre automatisée sur Arduino Micro

Projet de programmation embarquée fait en L3 SPI parcours Mécatronique (Université de Strasbourg, 2025/2026), encadré par M. François Schwartz.

La carte Arduino Micro surveille une petite serre : elle mesure la température intérieure et extérieure ainsi que l'humidité, puis elle commande le chauffage, le ventilateur et une électrovanne d'arrosage. Les valeurs s'affichent sur un écran OLED et sont envoyées au PC par la liaison série.

<p align="center"><img src="images/ecran_oled.jpg" width="550"></p>

## Fonctionnement

- **Base de temps de 1 s** avec le TIMER3 (prescaler 1024, `TCNT3 = 49911`, interruption overflow). Toutes les mesures et les décisions se font une fois par seconde.
- **Température** : deux LM35, un pour l'extérieur (A0) et un pour l'intérieur (A3).
- **Régulation en tout ou rien** avec une zone morte de ±1 °C autour de la consigne :
  - Tint < consigne - 1 : chauffage ON
  - Tint > consigne + 1 : ventilateur ON
  - entre les deux : rien n'est activé et la LED D0 s'allume
- **Humidité** : capteur capacitif sur A4, alimenté par un signal carré de 1 MHz généré par le TIMER1 en mode CTC sur D9 (`OCR1A = 7`).
- **Arrosage** : si l'humidité passe sous 20 %, l'électrovanne s'ouvre pendant 2 s.
- **Consigne réglable** avec le bouton Key0 (D7, par interruption) : +1 °C à chaque appui, de 18 à 28 °C puis retour à 18 °C.
- **Affichage** sur un OLED SSD1306 128x32 en I2C, et envoi des valeurs sur le moniteur série.

### Conversion de l'humidité

J'ai relevé la tension du capteur pour plusieurs taux d'humidité, puis j'ai approché la courbe sous MATLAB par une loi exponentielle :

```
H = 7301,4 * exp(-1,7104 * U)      (H en %, U en V, limité entre 0 et 100 %)
```

<p align="center"><img src="images/courbe_humidite.png" width="450"></p>

## Organisation du code

Le programme est découpé en plusieurs fichiers, un par fonction :

| Fichier | Rôle |
|---|---|
| `main/main.ino` | Programme principal : lecture, régulation, arrosage, affichage |
| `main/LM35.h / .cpp` | Classe pour lire un capteur LM35 (en binaire, en volts ou en °C/°F/K) |
| `main/CapteurHumidite.h / .cpp` | Lecture de la tension et calcul de l'humidité |
| `main/BaseTemps1s.h / .cpp` | Base de temps de 1 s avec le TIMER3 |
| `main/Signal1MHz.h / .cpp` | Signal carré de 1 MHz avec le TIMER1 |
| `main/AffichageOLED.h / .cpp` | Affichage des valeurs sur l'écran OLED |
| `tests/test_base_temps/` | Premier test de la base de temps (la LED D0 clignote chaque seconde) |

## Broches utilisées

| Broche | Élément |
|---|---|
| A0 | LM35 extérieur |
| A3 | LM35 intérieur |
| A4 | Capteur d'humidité |
| D4 | Électrovanne |
| D5 | Chauffage (résistance chauffante) |
| D6 | Ventilateur |
| D7 | Bouton Key0 |
| D9 | Signal 1 MHz (OC1A) |
| D11 | LED D0 |
| SDA / SCL | Écran OLED (adresse 0x3C) |

## Compiler et téléverser

1. Ouvrir `main/main.ino` dans l'Arduino IDE.
2. Installer les bibliothèques **Adafruit SSD1306** et **Adafruit GFX** depuis le gestionnaire de bibliothèques.
3. Choisir la carte **Arduino Micro** et téléverser.

Le code configure directement les registres du TIMER1 et du TIMER3 : il est fait pour l'ATmega32U4 (Arduino Micro).

## Tests et résultats

J'ai validé chaque partie séparément avant de tout assembler.

| Signal 1 MHz à l'oscilloscope | Régulation au moniteur série |
|---|---|
| <img src="images/oscillo_1mhz.jpg" width="300"> | <img src="images/moniteur_regulation.png" width="300"> |

<p align="center"><img src="images/carte.jpg" width="300"></p>

Le rapport complet (démarche, calculs des timers, tests) est dans [`docs/Rapport_serre_automatisee.pdf`](docs/Rapport_serre_automatisee.pdf).

## Améliorations possibles

- Remplacer le tout ou rien par un correcteur PID pour avoir une température plus stable.
- Contrôler l'humidité en temps réel après chaque ouverture de l'électrovanne.
- Ajouter un capteur de luminosité et un éclairage.
- Enregistrer l'historique des mesures (carte SD ou Wi-Fi).

## Remarque

La carte électronique utilisée est la carte du TP fournie par l'université. Le code et le rapport sont mon travail.

---
Mohammed EL OUAHABI · [LinkedIn](https://www.linkedin.com/in/mohammed-el-ouahabi)
