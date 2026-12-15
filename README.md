# Motion

Een slimme tool die je trainingen meet. 


## Concept

Motion is een klein kastje dat je trainingen meet. Bij oefeningen waarbij je naar beneden en terug naar boven gaat, zal Motion telkens de afstand tot je lichaam meten. Zo telt het je reps en checkt het of je diep genoeg gaat. Bij een plank meet het hoe lang je volhoudt en of je heupen niet zakken. Dit is ideaal voor mensen die graag thuis willen sporten en hun workouts zo goed mogelijk willen doen en meten zonder daarvoor iemand anders nodig te hebben. Op het dashboard zie je je reps, tempo, rusttijd en wanneer je moe wordt. Er wordt ook gemeten of je kamer niet te warm of te vochtig is om te trainen. Je kan zelf je doelen en rusttijden instellen. Ook kan je je eigen oefeningen toevoegen.


## Tier

Tier 2 gekozen.

### Tier 1
- [x] Creatief concept: Motion, een slimme tool die je trainingen meet 
- [x] 2 sensoren: ultrasoon (HC-SR04) en thermistor
- [x] Output die reageert: buzzer met verschillende geluiden
- [x] Arduino stuurt data via serial (JSON)
- [x] Node-RED valideert berichten met regex, foute berichten worden genegeerd
- [x] Dashboard: gauges en grafieken voor afstand en temperatuur
- [x] Live statistieken: min, max en gemiddelde temperatuur
- [x] Alert: melding boven 26 °C
- [x] Analoge sensor: thermistor raw (0–1023) naast °C
- [x] Arduino-code met functies en commentaar

### Tier 2
- [x] 3 inputs: ultrasoon, thermistor en drukknop
- [x] Tweerichtingscommunicatie: knoppen (modus, reset) en sliders sturen commando's naar de Arduino
- [x] Drempels instelbaar via sliders (lage grens, hoge grens, heupen-grens, doel)
- [x] Extra statistieken: voortschrijdend gemiddelde, tempo per rep met trendpijl, aantal keer heupen gezakt, sensorfouten & resetknop
- [x] 3 tabs: Training, Statistieken, Instellingen
- [x] Eigen HTML/CSS in een template-node (Motion-kaart)


## Opstelling

![Opstelling van boven](docs/opstelling_boven.jpeg)
![Opstelling met dashboard](docs/opstelling_dashboard.jpeg)
![Aansluitschema](docs/wiring_diagram.jpeg)


## Live statistieken

- **Min, max en gemiddelde temperatuur (30 s)** – De laagste, hoogste en gemiddelde temperatuur van de laatste 30 seconden worden getoond zodat men kan zien of de kamer geschikt is om te trainen.  
- **Alert boven 26 °C** – Een melding op het dashboard wanneer het te warm wordt, want bij warmte word je sneller moe en moet je je verkoelen.
- **Tempo per rep en gemiddeld tempo** – Hoeveel seconden er tussen twee reps zit. Ook het gemiddelde van de laatste 5 wordt getoond, zodat je ziet hoe snel je traint en of er een constant tempo is.
- **Trendpijl** – Vergelijkt je laatste rep met je gemiddelde en toont of je stabiel, sneller of trager gaat. Het laatste is namelijk een teken om even te pauzeren of stoppen met trainen.
- **Heupen gezakt** – Hoe vaak je heupen zakten tijdens je plank, zo kan je je houding verbeteren en rugpijn voorkomen.
- **Sensorfouten** – Het aantal foute metingen van de ultrasoon die genegeerd werden, dit toont de betrouwbaarheid van de meting aan. Als het aantal snel stijgt, ligt de sensor waarschijnlijk niet goed.

Ik koos voor een donker thema met paars als hoofdkleur, want op een donkere achtergrond is dat goed leesbaar. Verder gebruik ik groen en rood enkel voor de houding, zodat ze een duidelijke betekenis hebben.

