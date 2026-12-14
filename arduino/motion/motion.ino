#define TRIG_PIN 5    // via pin 5 signaal sturen nr ultrasoon
#define ECHO_PIN 6    // via pin 6 echo laten terugkomen
#define THERM_PIN A0  // thermistor geeft waarde van 0-1023 terug, drm analoge pin
#define BUZZER_PIN 3   // via pin 3 buzzer
#define BUTTON_PIN 4  // via pin 4 drukknop

const float R_FIXED   = 10000.0;  // vaste weerstand naast thermistor
const float R_NOMINAL = 10000.0;  // weerstand thermistor bij 25°C
const float T_NOMINAL = 25.0;     // beginpunt 
const float B_COEFF   = 3950.0;   // toont hoe sterk thermistor reageert op warmte

const unsigned long DIST_INTERVAL  = 100;    // elke 0,1s afstand meten
const unsigned long THERM_INTERVAL = 1000;   // elke seconde temperatuur
const unsigned long SEND_INTERVAL  = 200;    // elke 0,2s nr laptop sturen

unsigned long lastDistTime  = 0;    // remembered laatste x dat taak gebeurd 
unsigned long lastThermTime = 0;
unsigned long lastSendTime  = 0;

long distanceCm = 0;     // laatste gemeten afstand in cm
long prevReading = 0;    // vorige meting
int glitches = 0;      // # ignored foute metingen
int thermRaw = 0;       // ruwe getal v thermistor 0-1023
float temperature = 0;   // temp in °C

int mode = 0;   // 0 = push-ups

int pushLow  = 10;    // onder 10cm = beneden
int pushHigh = 25;    // boven 25cm = boven
int customLow  = 15;   // idem, voor eigen oefening
int customHigh = 40;
int plankMax = 50;     // dichter dan 50cm = plank
int sagLimit = 15;     // dichter dan 15cm = heupen te veel gezakt
int lastButtonState = HIGH;  // vorige toestand knop (HIGH = niet ingedrukt)
unsigned long lastButtonTime = 0;  // wnr laatst ingedrukt


int reps = 0;   // # herhalingen
int goal = 10; // doel # reps, aanpassen in dashboard
unsigned long lastRepTime = 0; // wnr vorige rep geteld
bool isDown = false;    // nu beneden of niet?


bool planking = false;            // plank?
unsigned long plankStart = 0;     // begin plank
unsigned long plankSeconds = 0;   // tijdsduur plank
bool hipsSag = false;             // zakken heupen? 

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(50);        // max 50ms wachten op command
  pinMode(TRIG_PIN, OUTPUT);    // trig stuurt signaal
  pinMode(ECHO_PIN, INPUT);     // echo ontvangt signaal
  pinMode(THERM_PIN, INPUT);    // thermistor wordt gelezen
  pinMode(BUZZER_PIN, OUTPUT);  // buzzer maakt geluid
  pinMode(BUTTON_PIN, INPUT_PULLUP); // knop met ingebouwde weerstand
  readThermistor();  
}

void loop() {
  unsigned long now = millis();   // geeft # ms sinds arduino aanstaat, opgeslagen in now
  
  readCommand();     // checken Node-RED

  readButton(now);  // knop checken

  if (now - lastDistTime >= DIST_INTERVAL) { 
    lastDistTime = now;
    
    long reading = readDistance();
    // pas aanvaarden als ong gelijk is met vorige
    if (reading >= 0 && abs(reading - prevReading) <= 30) {
      distanceCm = reading;
      updateExercise(now);
    } else {
      glitches++;
    }
    prevReading = reading;

  }  
  // als 100ms of meer voorbij is sinds vorige meting:
  // onthou current tijdstip, meet afstand, check welke oefening user doet

  if (now - lastThermTime >= THERM_INTERVAL) {
    lastThermTime = now;
    readThermistor();
  }
    // idem maar om de seconde vr temp

  if (now - lastSendTime >= SEND_INTERVAL) {
    lastSendTime = now;
    sendJson();
  }
  // om 0,2s nr laptop sturen

}

long readDistance() {   // leest afstand
  digitalWrite(TRIG_PIN, LOW);    // op low om rust te checken
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);   // high, ultrasoon stuurt geluid 
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);    // terug low

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); //meet hoelang geluid onderweg was (duur high)
                                                  // wacht max 30ms, anders nul
  if (duration == 0) {
    return -1;          // stuur -1 als niks ontvangen, return stopt
  }
  return (duration / 2) / 29.4;     // = afstand in cm
}

void readThermistor() {               // geeft niks terug
  thermRaw = analogRead(THERM_PIN);   // leest getal van 0-1023

  if (thermRaw <= 0 || thermRaw >= 1023) {
    return; 
  }
  // 0 of 1023 = draad los: meting overslaan

  float rTherm = R_FIXED * (1023.0 / thermRaw - 1.0); 
  // rekent ruw getal om nr weerstand 

  float tempK = 1.0 / (1.0 / (T_NOMINAL + 273.15) + log(rTherm / R_NOMINAL) / B_COEFF);
  // rekent weerstand om nr temp in kelvin mbv log
  temperature = tempK - 273.15;   
  // zet kelvin om nr celsius
}

void updateExercise(unsigned long now) {    
// checkt gekozen oef & voert functie uit
  if (distanceCm < 0) {   
    return;   // niks, foute meting
  }
  if (mode == 0) {         // = pushups
    countReps(pushLow, pushHigh, now);
  } else if (mode == 1) {  // = plank
    updatePlank(now);
  } else if (mode == 2) {  // custom oef
    countReps(customLow, customHigh, now);
  }
}


void countReps(int low, int high, unsigned long now) {
// telt rep eerst laag, dan hoog
  if (isDown == false && distanceCm <= low) {   // nr beneden gekomen
    isDown = true;
  } else if (isDown == true && distanceCm >= high) {  // terug boven
    isDown = false;
    if (now - lastRepTime >= 400) {
      reps++;   // +1 rep
      tone(BUZZER_PIN, 1500, 80);   // kort hoog piepje bij elke rep
      if (reps == goal) {
        tone(BUZZER_PIN, 2000, 600);   // lange hoge toon = doel bereikt
      }
      lastRepTime = now;
    }
  }
}

void updatePlank(unsigned long now) {   
// meet tijdsduur plank & of heupen zakken
  if (distanceCm <= plankMax) {   // in plank
    if (!planking) {              // plank net begonnen
      planking = true;
      plankStart = now;           // starttijd begint
    }
    plankSeconds = (now - plankStart) / 1000; // tijd in s

    if (distanceCm < sagLimit) {    // te laag, heupen zakken
      hipsSag = true;
      tone(BUZZER_PIN, 300, 200);   // laag geluid wnr heupen zakken
    } else {
      hipsSag = false;
    }
  } else {              // staat recht
    planking = false;
    hipsSag = false;
  }
}

// stuurt waarden in 1 regel nr laptop
void sendJson() {
  if (distanceCm < 0) {
    return;   // fout, stuurt dan niks
  }
  Serial.print("{\"dist\":");
  Serial.print(distanceCm);
  Serial.print(",\"raw\":");
  Serial.print(thermRaw);
  Serial.print(",\"temp\":");
  Serial.print(temperature, 1);
  Serial.print(",\"mode\":");
  Serial.print(mode);
  Serial.print(",\"reps\":");
  Serial.print(reps);
  Serial.print(",\"plank\":");
  Serial.print(plankSeconds);
  Serial.print(",\"sag\":");
  if (hipsSag == true) { 
    Serial.print(1);    // heupen zakken
  } else {
    Serial.print(0);    // goede posture
  }
  Serial.print(",\"glitch\":");
  Serial.print(glitches);
  Serial.println("}");
}


void readCommand() {
// leest node-RED commando & voert uit
  if (Serial.available() > 0) {                 // iets binnengekomen?
    String cmd = Serial.readStringUntil('\n');  // lees tot einde vd lijn
    cmd.trim();                                 // spaties & enters weg

    if (cmd.startsWith("MODE:")) {
      mode = cmd.substring(5).toInt();          // getal na "MODE:"
      resetExercise();
    } else if (cmd == "RESET") {
      resetExercise();
    } else if (cmd.startsWith("LOW:")) {
      if (mode == 2) {
        customLow = cmd.substring(4).toInt();
      } else {
        pushLow = cmd.substring(4).toInt();
      }
    } else if (cmd.startsWith("HIGH:")) {
      if (mode == 2) {
        customHigh = cmd.substring(5).toInt();
      } else {
        pushHigh = cmd.substring(5).toInt();
      }
    } else if (cmd.startsWith("SAG:")) {
      sagLimit = cmd.substring(4).toInt();
    } else if (cmd.startsWith("GOAL:")) {
      goal = cmd.substring(5).toInt();
    }
  }
}

void resetExercise() {
// zet alles v oef terug op 0
  reps = 0;
  isDown = false;
  planking = false;
  plankSeconds = 0;
  hipsSag = false;
  glitches = 0;
}

void readButton(unsigned long now) {
// wisselt modus als knop net is ingedrukt
  int state = digitalRead(BUTTON_PIN);  // LOW = ingedrukt

// net ingedrukt & niet binnen 200ms v vorige keer
  if (state == LOW && lastButtonState == HIGH && now - lastButtonTime > 200) {
    mode++;           // volgende modus
    if (mode > 2) {     
      mode = 0;       // na 2 terug nr 0
    }
    resetExercise();   // nieuwe oef, reset nr 0
    tone(BUZZER_PIN, 1000, 50);     // korte klik
    lastButtonTime = now;
  }
  lastButtonState = state;  // onthouden vr next time
}