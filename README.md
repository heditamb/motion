# Motion

Een slimme tool die je trainingen meet. 


## Concept

Motion is een klein kastje dat je trainingen meet. Bij oefeningen waarbij je naar beneden en terug naar boven gaat, zal Motion telkens de afstand tot je lichaam meten. Zo telt het je reps en checkt het of je diep genoeg gaat. Bij een plank meet het hoe lang je volhoudt en of je heupen niet zakken. Dit is ideaal voor mensen die graag thuis willen sporten en hun workouts zo goed mogelijk willen doen en meten zonder daarvoor iemand anders nodig te hebben. Ook kan Motion handig zijn voor mensen die door ziekte niet naar de gym kunnen, maar actief willen blijven. Motion controleert dan hun houding en tempo, zodat ze niet zonder feedback trainen. Op het dashboard zie je je reps, tempo en wanneer je moe wordt. Er wordt ook gemeten of je kamer niet te warm is om te trainen. Je kan zelf je doelen en eigen oefeningen instellen.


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


## Proces & reflectie

**Plan en wat er gebeurde**
Bij het bekijken van deze opdracht had ik de deadline al meteen in mijn agenda gezet. Helaas had ik toen wel over het hoofd gezien dat je er meerdere weken moest voorzien, dus had ik een planning gemaakt met de resterende dagen die er nog waren. Dagelijks heb ik uren besteed om dit tot een goed einde te kunnen brengen. 
Het was even zoeken om een leuk concept te bedenken, maar uiteindelijk ben ik wel tot een idee gekomen dat mijn naasten en ik praktisch zouden vinden. 
Aangezien ik mijn Arduino-kit niet altijd bij me had, moest ik met nep-data werken om toch verder te kunnen met mijn project en zo min mogelijk achterstand op te bouwen.

**Grootste probleem en oplossing**
Mijn grootste probleem was DHT11. Bij het maken van mijn opstelling gaf dit telkens 'nan', ik had alle draden, stroomrijen en een andere pin getest, maar de sensor was helaas kapot. Daarom heb ik het vervangen met de thermistor, wat ook meteen mijn analoge sensor met raw waarde werd. 
Ook gaf de ultrasoon soms foute metingen en dubbele reps, dit heb ik kunnen oplossen door een filter en een minimum tijd toe te voegen tussen de reps.

**Wat ik anders zou doen**
Ik zou meer tijd voorzien en het werk over een aantal weken verspreiden om tijdsnood te vermijden.

**Beperkingen en toekomst**
De grootste beperking is dat Motion via een USB-kabel verbonden moet worden aan je laptop. Het zou in de toekomst een leuk idee zijn om dit overal te kunnen gebruiken, zonder dat je telkens moet verbinden via de USB-kabel.


## Hoe runnen

**Arduino**

1. Open `arduino/motion/motion.ino` in de Arduino IDE.
2. Kies Tools → Board → Arduino Uno en de juiste COM-poort.
3. Upload de code.

**Node-RED**

1. Installeer Node.js en Node-RED (`npm install -g node-red`).
2. Installeer via Manage palette: `node-red-dashboard` en `node-red-node-serialport`.
3. Start Node-RED met `node-red` en open `http://localhost:1880`.
4. Importeer `node-red/flows.json` (Klik op de drie strepen bovenaan, vervolgens op 'Import').
5. Stel in de serial-nodes de COM-poort van je Arduino in (bij mij COM3), baud rate 9600.
6. Deploy en open het dashboard op `http://localhost:1880/ui`.

Sluit de Serial Monitor van de Arduino IDE, anders kan Node-RED de poort niet gebruiken.


## Bronnen

- Slides Computer Toolkit: Arduino en Node-RED (lessen 7–9), Regex (les 2), HTML/CSS (les 3–5)
- docs.arduino.cc: Blink Without Delay (millis), pulseIn()
- learn.adafruit.com: Thermistor
- Claude AI: gebruikt bij te leren, vragen te stellen en om code te laten controleren. 