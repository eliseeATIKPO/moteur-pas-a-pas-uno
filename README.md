# Moteur pas à pas sur Arduino Uno, en C pur

Pilotage d'un moteur pas à pas 5 V avec un module ULN2003, programmé en C directement sur les registres de l'ATmega328P (`DDRB`, `PORTB`, `PIND`), sans bibliothèque Arduino ni IDE. Compilation avec `avr-gcc`, envoi avec `avrdude`.

Projet personnel, réalisé étape par étape pendant les vacances de décembre 2026 par Kokoutsè Elisée ATIKPO (cycle ingénieur FISE, Énergie et Génie Électrique, UTBM). Le dépôt s'enrichit à chaque étape.

## Montage

- Carte Arduino Uno (ATmega328P, quartz 16 MHz)
- Moteur pas à pas 5 V et module driver ULN2003
- Deux boutons poussoirs (étape 02)
- Plaque d'essai et fils

| Uno | Module ULN2003 |
|---|---|
| D8 (PB0) | IN1 |
| D9 (PB1) | IN2 |
| D10 (PB2) | IN3 |
| D11 (PB3) | IN4 |
| 5V | + |
| GND | − |

Boutons de l'étape 02 : bleu sur D2 (PD2, sens normal) et rouge sur D3 (PD3, sens inverse), chacun relié à GND, avec la résistance de rappel interne de l'ATmega328P activée dans le programme.

![Schéma de câblage](images/schema-cablage.png)

## Étapes

| Dossier | Contenu | Délai par phase |
|---|---|---|
| [`01-sequence-demi-pas`](01-sequence-demi-pas/main.c) | Séquence de 8 phases (demi-pas) écrite en dur dans `PORTB`. Le moteur tourne dans un seul sens. | 5 ms |
| [`02-fonction-et-boutons`](02-fonction-et-boutons/main.c) | Tableau des 8 phases, fonction `faire_un_pas(sens)` avec retour au début du tableau dans les deux sens, deux boutons (un par sens). | 1 ms |
| [`03-timer1-va-et-vient`](03-timer1-va-et-vient/main.c) | Le Timer1 inverse le sens toutes les secondes, par interruption. Les boutons ne sont pas utilisés. | 1 ms |

Chaque dossier contient un seul fichier `main.c` qui compile seul.

### Code

Étape 01 :

![Code de l'étape 01](images/code-01-sequence-demi-pas.png)

Étape 02 :

![Code de l'étape 02](images/code-02-fonction-et-boutons.png)

Étape 03 :

![Code de l'étape 03](images/code-03-timer1-va-et-vient.png)

Réglage du Timer1 : mode 12 (CTC, retour à 0 sur `ICR1`), prédiviseur N = 1024, `ICR1` = 15624, interruption `TIMER1_CAPT`. L'horloge de 16 MHz divisée par 1024 donne 15 625 coups par seconde. Le compteur part de 0, donc 15624 donne exactement 1 s.

## Compiler et envoyer à la carte

Dans le dossier d'une étape, avec la carte branchée (port `/dev/ttyUSB0` sous Linux) :

```
avr-gcc -mmcu=atmega328p -DF_CPU=16000000UL -Os -o main.elf main.c
avr-objcopy -O ihex -R .eeprom main.elf main.hex
avrdude -c arduino -p m328p -P /dev/ttyUSB0 -b 115200 -U flash:w:main.hex:i
```

Paquets Ubuntu utilisés : `gcc-avr`, `avr-libc`, `avrdude`.

## Résultats observés

- Étape 01 : le moteur tourne régulièrement dans un sens (essai du 22 décembre 2026).
- Étape 02 : les deux boutons commandent le moteur dans un sens ou dans l'autre (essai du 23 décembre 2026).
- Étape 03 : le moteur change de sens toutes les secondes (essai du 24 décembre 2026).

Photos du montage :

![Vue d'ensemble du montage](images/photo-1-vue-d-ensemble.jpg)

![Module ULN2003, une LED par phase](images/photo-2-module-uln2003.jpg)

![Moteur et boutons poussoirs](images/photo-3-moteur-et-boutons.jpg)

Vidéos :

- [Étape 01 : rotation dans un seul sens](images/demo-01-sequence.mp4)
- [Étape 02 : bouton bleu, sens normal, puis bouton rouge, sens inverse](images/demo-02-boutons.mp4)
- [Étape 03 : le Timer1 inverse le sens chaque seconde](images/demo-03-timer1.mp4)

## Limites actuelles

- Commande en boucle ouverte : aucun capteur, donc un pas perdu ne serait pas détecté.
- À 1 ms par phase, la vitesse n'est pas constante : sur la vidéo de l'étape 02, l'axe ralentit pendant un appui maintenu. Cause pas encore identifiée (pas perdus ou contact du bouton).
- Aucune mesure faite pour l'instant (vitesse maximale sans perte de pas, par exemple).
- Les rebonds des boutons ne sont pas traités : tant qu'un bouton est maintenu, le programme enchaîne des pas.
- La cadence repose sur `_delay_ms`, qui bloque le processeur.

## Suite prévue

Ces étapes ne sont pas encore réalisées :

- cadence des pas donnée par le Timer1 à la place de `_delay_ms`, avec les boutons pour le sens ;
- rampe de vitesse au démarrage et à l'arrêt ;
- commandes envoyées par la liaison série (UART) ;
- mesures (vitesse maximale sans perte de pas, erreur de position) et courbes.
