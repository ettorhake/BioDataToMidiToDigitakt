/*------------
MIDI_PsychoGalvanometer v027 - VERSION DIGITAKT MK1
Basé sur le code original MIDIsprout v021 mais entièrement adapté pour Elektron Digitakt MK1
Accepts pulse inputs from a Galvanic Conductance sensor consisting of a 555 timer 
set as an astablemultivibrator and two electrodes. 
Through sampling pulse widths and identifying fluctuations, MIDI note messages 
are generated and intelligently distributed across the 8 MIDI channels of the Digitakt.
Channel selection is based on detection sensitivity for diverse sound layering.

Adaptations pour Digitakt MK1:
- Répartition intelligente sur 8 canaux MIDI selon intensité de détection
- CC 82 (Filter Cutoff) pour contrôle expressif
- Vélocités optimisées pour échantillonnage
- Contrôle de sensibilité en temps réel avec potentiomètre
- Debug mode pour calibrage

Based on original MIDIsprout.com code v021
-------------*/

#include <LEDFader.h> //manage LEDs without delay() jgillick/arduino-LEDFader https://github.com/jgillick/arduino-LEDFader.git

//******************************
// GAMMES MUSICALES POUR DIGITAKT MK1
// Optimisées pour échantillonnage et synthèse
int scaleChromatic[] = {12,1,2,3,4,5,6,7,8,9,10,11,12}; // Toutes les notes
int scaleMajor[] = {7,1, 3, 5, 6, 8, 10, 12};
int scaleDiaMinor[] = {7,1, 3, 4, 6, 8, 9, 11};
int scaleMinor[] = {7,1, 3, 4, 6, 8, 9, 11};
int scaleIndian[] = {7,1, 2, 2, 5, 6, 9, 11};
int scalePentatonic[] = {5,1, 3, 5, 8, 10};
int *scaleSelect = scalePentatonic; // Gamme par défaut : Pentatonique (plus musicale)
int root = 0; // Transpose root
//*******************************

const byte interruptPin = INT0; //galvanometer input
const byte knobPin = A0; //knob analog input - CONTRÔLE SENSIBILITÉ
const byte buttonPin = A1; //button for reset sensitivity

const byte samplesize = 15; //set sample array size (augmenté pour plus de stabilité)
const byte analysize = samplesize - 1;  //trim for analysis array

// *** CONFIGURATION DIGITAKT MK1 ***
const byte polyphony = 8; //8 voix pour 8 pistes Digitakt
const byte digitaktChannels = 8; // 8 canaux MIDI (1-8)
int noteMin = 36; // C2 - Note minimum pour samples de batterie
int noteMax = 96; // C7 - Note maximum pour mélodies
byte controlNumber = 82; // CC 82 = Filter Cutoff (standard MIDI)
byte velocityCC = 4;     // CC 4 = Vélocité pour caractère supplémentaire
byte controlVoltage = 0; //pas de CV pour Digitakt (MIDI seulement)
long batteryLimit = 3000; //voltage check minimum
byte checkBat = 1;

// *** SYSTÈME DE RÉPARTITION CANAUX DIGITAKT - MULTI-CAPTEURS ***
// Répartition intelligente selon l'intensité de détection (delta)

// Mode 0: CORPS HUMAIN - Seuils calibrés pour biodata humaine (delta 192-20168)
int channelRangesHuman[8] = {5000, 2000, 1200, 800, 600, 450, 350, 250}; // Répartition calibrée corps humain

// Mode 1: PLANTES - Seuils ultra-serrés pour forcer tous les canaux (deltas 4-12)
int channelRangesPlant[8] = {18, 15, 12, 10, 8, 6, 5, 4}; // Distribution basée sur plage réelle 4-20+

// Pointeur vers les ranges actifs (sera défini selon detectionMode)
int *channelRanges;

volatile unsigned long microseconds; //sampling timer
volatile byte index = 0;
volatile unsigned long samples[samplesize];

// *** PARAMÈTRES SENSIBILITÉ OPTIMISÉS DONNÉES RÉELLES ***
float threshold = 1.0;   // Seuil ajusté pour samplesize = 15 (plus sensible)
float threshMin = 1.8;   // Moins sensible (ajusté)
float threshMax = 0.6;   // Très sensible (ajusté)
float knobMin = 1;
float knobMax = 1023;

unsigned long previousMillis = 0;
unsigned long currentMillis = 1;
unsigned long batteryCheck = 0; //battery check delay timer
 
#define LED_NUM 6
LEDFader leds[LED_NUM] = { // 6 LEDs 
  LEDFader(3),
  LEDFader(5),
  LEDFader(6),
  LEDFader(9),
  LEDFader(10),
  LEDFader(11)  
};
int ledNums[LED_NUM] = {3,5,6,9,10,11};
byte controlLED = 5; //array index of control LED
byte noteLEDs = 1;  //performs lightshow set at noteOn event

typedef struct _MIDImessage { //build structure for Note and Control MIDImessages
  unsigned int type;
  int value;
  int velocity;
  long duration;
  long period;
  int channel;
} 
MIDImessage;
MIDImessage noteArray[polyphony]; //manage MIDImessage data as an array with size polyphony
int noteIndex = 0;
MIDImessage controlMessage; //manage CC 82 (Filter Cutoff) control message

// *** VARIABLES DE CONFIGURATION DIRECTE ***
byte debugMode = 0; // 1 = debug actif, 0 = MIDI actif
byte ccMode = 1; // 0 = CC sur même canal que note, 1 = CC sur tous les canaux
byte velocityMode = 0; // 0 = vélocité fixe (85), 1 = vélocité dynamique (basée sur delta)
byte detectionMode = 1; // 0 = CORPS HUMAIN, 1 = PLANTES

// *** VARIABLES GLOBALES POUR LEDS ***
int currentDelta = 0; // Delta actuel pour affichage LEDs temps réel
unsigned long lastTriggerTime = 0;
int lastTriggeredChannel = 0;
bool showingSensitivity = false;
unsigned long sensitivityShowTime = 0;

// *** CONFIGURATION FACILE - MODIFIEZ CES VALEURS SELON VOS BESOINS ***
// debugMode: 0 = MIDI actif, 1 = debug série pour calibrage
// ccMode: 0 = CC sur canal de la note uniquement, 1 = CC diffusé sur tous les canaux
// velocityMode: 0 = vélocité fixe 85 (audible partout), 1 = vélocité variable selon signal
// detectionMode: 0 = CORPS HUMAIN (ranges 5000-250), 1 = PLANTES (ranges à calibrer)

void setup()
{
  pinMode(knobPin, INPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  
  randomSeed(analogRead(0)); //seed
  
  // *** CONFIGURATION MODE DÉTECTION ***
  if(detectionMode == 0) {
    channelRanges = channelRangesHuman; // Mode CORPS HUMAIN
  } else {
    channelRanges = channelRangesPlant; // Mode PLANTES
  }
  
  // *** MODE DEBUG OU MIDI ***
  if(debugMode) {
    Serial.begin(9600);  // Mode debug
    Serial.println("=== DIGITAKT MK1 BIODATA SONIFICATION v027 ===");
    Serial.println("MODE DEBUG - Moniteur série 9600 baud");
    Serial.println("Canaux: 8 (distribution selon intensité)");
    Serial.print("Mode détection: ");
    Serial.println(detectionMode == 0 ? "CORPS HUMAIN" : "PLANTES");
    Serial.println("CC 82: Filter Cutoff | CC 4: Vélocité");
    Serial.println("=============================================");
  } else {
    Serial.begin(31250);  // Mode MIDI pour Digitakt
  }
  
  controlMessage.value = 64;  // CC 82 initial au centre
  //MIDIpanic(); //don't panic unless necessary
  checkBattery(); // shut off lightshow if power is too low
  if(noteLEDs) bootLightshow(); //light show on boot
  attachInterrupt(interruptPin, sample, RISING);  //begin sampling from interrupt
}

void loop()
{
  currentMillis = millis();   //manage time
  checkBattery(); //on low power, shutoff lightShow, continue MIDI operation
  checkKnob(); //continuous threshold adjustment
  checkButton(); //reset sensitivity button
  updateActivityLEDs(); //affichage temps réel de l'activité biodata
  
  if(index >= samplesize) { analyzeSample(); }  //if samples array full, call sample analysis   
  checkNote();  //turn off expired notes 
  checkControl();  //update control value
  checkLED();  //LED management without delay()
  previousMillis = currentMillis;   //manage time
}

// *** FONCTION SÉLECTION CANAL DIGITAKT ***
// DISTRIBUTION INTELLIGENTE basée sur les VRAIES valeurs observées du capteur
int selectDigitaktChannel(int delta) {
  if(detectionMode == 1) {  // Mode PLANTES - Distribution intelligente selon valeurs réelles
    static int lastChannel = 0; // Pour éviter répétitions
    
    // *** PLAGES CALCULÉES à partir des données LOG réelles ***
    // Delta observés: 4, 8 (majorité), 12, 16 (rare)
    // Répartition équitable forcée sur 8 canaux
    
    int selectedChannel;
    
    if(delta <= 4) {
      // Delta 4 : Canaux 1 et 2 (très faibles signaux)
      selectedChannel = (delta % 2 == 0) ? 1 : 2;
    }
    else if(delta <= 6) {
      // Delta 5-6 : Canaux 3 et 4 (signaux faibles)  
      selectedChannel = (delta % 2 == 0) ? 3 : 4;
    }
    else if(delta <= 8) {
      // Delta 7-8 : Canaux 1,3,5,7 (répartition cyclique des signaux normaux)
      // C'est la majorité des cas - on étale sur canaux impairs
      static int delta8Counter = 0;
      delta8Counter++;
      int channels8[] = {1, 3, 5, 7}; // Canaux impairs
      selectedChannel = channels8[delta8Counter % 4];
    }
    else if(delta <= 10) {
      // Delta 9-10 : Canaux 2 et 6 (signaux moyens-forts)
      selectedChannel = (delta % 2 == 0) ? 2 : 6;
    }
    else if(delta <= 12) {
      // Delta 11-12 : Canaux 2,4,6,8 (répartition cyclique des signaux forts)
      static int delta12Counter = 0;
      delta12Counter++;
      int channels12[] = {2, 4, 6, 8}; // Canaux pairs
      selectedChannel = channels12[delta12Counter % 4];
    }
    else if(delta <= 16) {
      // Delta 13-16 : Canaux 7 et 8 (signaux très forts - rares)
      selectedChannel = (delta % 2 == 0) ? 7 : 8;
    }
    else {
      // Delta >16 : Canal 8 (signaux exceptionnels)
      selectedChannel = 8;
    }
    
    // *** ANTI-RÉPÉTITION : Éviter le même canal consécutif ***
    if(selectedChannel == lastChannel) {
      selectedChannel = (selectedChannel % 8) + 1; // Canal suivant
    }
    lastChannel = selectedChannel;
    
    if(debugMode) {
      Serial.print("DELTA=");
      Serial.print(delta);
      Serial.print(" [PLANTE-ÉQUILIBRÉ] -> CANAL ");
      Serial.println(selectedChannel);
    }
    
    return selectedChannel;
  } 
  else {  // Mode HUMAIN - logique normale
    for(int i = 0; i < 8; i++) {
      if(delta >= channelRanges[i]) {
        if(debugMode) {
          Serial.print("DELTA=");
          Serial.print(delta);
          Serial.print(" [HUMAIN] -> CANAL ");
          Serial.println(i + 1);
        }
        return i + 1;
      }
    }
    return 8; // Fallback
  }
}

void setNote(int value, int velocity, long duration, int notechannel)
{
  //find available note in array (velocity = 0)
  for(int i=0; i<polyphony; i++){
    if(!noteArray[i].velocity){
      //if velocity is 0, replace note in array
      noteArray[i].type = 144; //note on
      noteArray[i].value = value;
      noteArray[i].velocity = velocity;
      noteArray[i].duration = currentMillis + duration;
      noteArray[i].channel = notechannel;
      
      // Envoi MIDI sur canal Digitakt spécifique
      if(!debugMode) {
        midiSerial(144, notechannel, value, velocity);
      }

      // LED feedback géré par triggerChannelLEDs() dans analyzeSample()
      
      break;
    }
  }
}

void setControl(int type, int value, int velocity, long duration)
{
  controlMessage.type = type;
  controlMessage.value = value;
  controlMessage.velocity = velocity;
  controlMessage.period = duration;
  controlMessage.duration = currentMillis + duration; //schedule for update cycle
}

void checkControl()
{
  //smooth slide transition for CC 82
  signed int distance = controlMessage.velocity - controlMessage.value; 
  if(distance != 0) {
    if(currentMillis > controlMessage.duration) {
      controlMessage.duration = currentMillis + controlMessage.period;
      //update value
      if(distance > 0) { 
        controlMessage.value += 1; 
      } else { 
        controlMessage.value -= 1; 
      }
      
      // Limiter CC 82 entre 0 et 127
      if(controlMessage.value > 127) controlMessage.value = 127;
      if(controlMessage.value < 0) controlMessage.value = 0;
      
      // Envoi CC 82 (Filter Cutoff) sur canal 1 Digitakt
      if(!debugMode) {
        midiSerial(176, 1, controlNumber, controlMessage.value); 
      }
    }
  }
}

void checkNote()
{
  for (int i = 0; i < polyphony; i++) {
    if(noteArray[i].velocity) {
      if (noteArray[i].duration <= currentMillis) {
        //send noteOff for all notes with expired duration    
        if(!debugMode) {
          midiSerial(144, noteArray[i].channel, noteArray[i].value, 0);
        }
        noteArray[i].velocity = 0;
        if(noteLEDs == 1) rampDown(i, 0, 150);
      }
    }
  }
}

void MIDIpanic()
{
  // Clear toutes les notes sur les 8 canaux Digitakt
  for(byte i=1; i<128; i++) {
    for(byte k=1; k<=8; k++) {
      if(!debugMode) {
        midiSerial(144, k, i, 0);
        delay(1); //don't choke on note offs
      }
    }
  }
}

void midiSerial(int type, int channel, int data1, int data2) {
  if(debugMode) return; // Pas de MIDI en mode debug
  
  cli(); //disable interrupts
  // Note type = 144, Control type = 176  
  data1 &= 0x7F;  //remove MSBs
  data2 &= 0x7F;  
  
  // Validation des paramètres MIDI
  if(channel < 1 || channel > 16) {
    sei(); //re-enable interrupts
    return; // Canal MIDI invalide
  }
  
  byte statusbyte = (type | ((channel-1) & 0x0F));
  
  Serial.write(statusbyte);
  Serial.write(data1);
  Serial.write(data2);
  Serial.flush(); // Forcer l'envoi immédiat des données MIDI
  sei(); //enable interrupts
}

void checkKnob() {
  static unsigned long lastKnobCheck = 0;
  static int lastKnobValue = -1;
  
  if(currentMillis - lastKnobCheck > 50) { // Check every 50ms
    int knobValue = analogRead(knobPin);
    
    // Détecter si le knob a bougé (seuil de 10 pour éviter le bruit)
    if(abs(knobValue - lastKnobValue) > 10) {
      // Le knob bouge : afficher la sensibilité
      showingSensitivity = true;
      sensitivityShowTime = currentMillis;
      
      // Mapper le knob sur les LEDs pour indication visuelle
      int numLedsOn = map(knobValue, 0, 1023, 1, LED_NUM);
      numLedsOn = constrain(numLedsOn, 1, LED_NUM);
      
      // Afficher niveau sensibilité sur LEDs
      for(int i = 0; i < LED_NUM; i++) {
        if(i < numLedsOn) {
          int ledBrightness = map(i, 0, numLedsOn-1, 100, 200);
          leds[i].fade(ledBrightness, 100); // Flash niveau sensibilité
        } else {
          leds[i].fade(0, 50);
        }
      }
      
      lastKnobValue = knobValue;
      
      if(debugMode) {
        Serial.print("*** SENSIBILITÉ KNOB: ");
        Serial.print(knobValue);
        Serial.print(" LEDs: ");
        Serial.println(numLedsOn);
      }
    }
    
    // Zone de coupure pour les 5% inférieurs (très peu sensible)
    if(knobValue < 50) {
      threshold = 15.0; // Seuil très élevé = peu de détections
    } else {
      // Mappage inversé : droite = plus sensible
      threshold = mapfloat(knobValue, 50, 1023, threshMin, threshMax);
    }
    
    // Arrêter l'affichage sensibilité après 2 secondes sans mouvement
    if(showingSensitivity && (currentMillis - sensitivityShowTime > 2000)) {
      showingSensitivity = false;
      
      // Éteindre doucement les LEDs pour retour à l'activité biodata
      for(int i = 0; i < LED_NUM; i++) {
        leds[i].fade(0, 200);
      }
      
      if(debugMode) {
        Serial.println("*** RETOUR AFFICHAGE ACTIVITÉ BIODATA ***");
      }
    }
    
    lastKnobCheck = currentMillis;
  }
}

// *** FONCTION : Affichage activité biodata déclenchée par les notes MIDI ***
void updateActivityLEDs() {
  static unsigned long lastFade = 0;
  
  // Si on affiche la sensibilité, pas d'activité biodata
  if(showingSensitivity) return;
  
  // Fade graduel des LEDs après trigger (toutes les 50ms)
  if(currentMillis - lastFade > 50) {
    // Éteindre progressivement toutes les LEDs si pas de trigger récent
    if(currentMillis - lastTriggerTime > 200) {
      for(int i = 0; i < LED_NUM; i++) {
        leds[i].fade(0, 150); // Fade lent
      }
    }
    lastFade = currentMillis;
  }
}

// *** FONCTION : Déclencher LEDs lors d'un trigger MIDI ***
void triggerChannelLEDs(int channelMidi, int delta) {
  if(showingSensitivity) return; // Pas d'activité si on montre la sensibilité
  
  lastTriggerTime = currentMillis;
  lastTriggeredChannel = channelMidi;
  
  // Mapper le canal MIDI (1-8) sur les 6 LEDs disponibles
  // Canaux 1-2 → LED 0, Canaux 3-4 → LED 1, etc.
  int ledIndex = map(channelMidi, 1, 8, 0, LED_NUM-1);
  ledIndex = constrain(ledIndex, 0, LED_NUM-1);
  
  // Calculer intensité selon le delta et le mode détection
  int intensity;
  if(detectionMode == 0) {
    // Mode HUMAIN : delta 200-8000
    intensity = map(constrain(delta, 200, 8000), 200, 8000, 80, 255);
  } else {
    // Mode PLANTES : delta 4-12
    intensity = map(constrain(delta, 4, 12), 4, 12, 80, 255);
  }
  intensity = constrain(intensity, 80, 255);
  
  // Effet d'étagement : allumer LEDs progressivement selon l'intensité
  int numLedsToLight = map(intensity, 80, 255, 1, LED_NUM);
  numLedsToLight = constrain(numLedsToLight, 1, LED_NUM);
  
  // Allumer les LEDs avec intensité dégradée
  for(int i = 0; i < LED_NUM; i++) {
    if(i < numLedsToLight) {
      int ledIntensity = map(i, 0, numLedsToLight-1, intensity/2, intensity);
      leds[i].fade(ledIntensity, 30); // Allumage rapide
    } else {
      leds[i].fade(0, 50); // Extinction rapide des autres
    }
  }
  
  if(debugMode) {
    Serial.print("LED TRIGGER - Canal:");
    Serial.print(channelMidi);
    Serial.print(" Delta:");
    Serial.print(delta);
    Serial.print(" LEDs allumées:");
    Serial.println(numLedsToLight);
  }
}

void checkButton() {
  static byte lastButtonState = HIGH;
  static unsigned long lastDebounceTime = 0;
  byte buttonState = digitalRead(buttonPin);
  
  if(buttonState != lastButtonState) {
    lastDebounceTime = currentMillis;
  }
  
  if((currentMillis - lastDebounceTime) > 50) { // 50ms debounce
    if(buttonState == LOW && lastButtonState == HIGH) {
      // *** BOUTON PRESSÉ : Reset sensibilité uniquement ***
      threshold = 1.0; // Reset à la valeur par défaut
      
      if(debugMode) {
        Serial.println("*** RESET SENSIBILITÉ à 1.0 ***");
      }
      
      // Flash LEDs confirmation
      for(byte j=0; j<LED_NUM; j++) { 
        leds[j].fade(255, 50); 
        delay(30);
        leds[j].fade(0, 50); 
      }
    }
  }
  
  lastButtonState = buttonState;
}

void rampUp(int ledPin, int value, int time) {
  LEDFader *led = &leds[ledPin];
  led->fade(value, time); 
}

void rampDown(int ledPin, int value, int time) {     
  LEDFader *led = &leds[ledPin];
  led->fade(value, time);
}

void checkLED(){
  //iterate through LED array and call update  
  for (byte i = 0; i < LED_NUM; i++) {
    LEDFader *led = &leds[i];
    led->update();    
  }
}

long readVcc() {
  long result;
  // Read 1.1V reference against AVcc
  ADMUX = _BV(REFS0) | _BV(MUX3) | _BV(MUX2) | _BV(MUX1);
  delay(2); // Wait for Vref to settle
  ADCSRA |= _BV(ADSC); // Convert
  while (bit_is_set(ADCSRA,ADSC));
  result = ADCL;
  result |= ADCH<<8;
  result = 1126400L / result; // Back-calculate AVcc in mV
  return result;
}

void checkBattery(){
  if(batteryCheck < currentMillis){
    batteryCheck = currentMillis+10000; //check every 10 seconds
   
    if(readVcc() < batteryLimit) {   
      if(checkBat) { // First battery failure
        for(byte j=0; j<LED_NUM; j++) { 
          leds[j].stop_fade(); 
          leds[j].set_value(0); 
        }  
        noteLEDs = 0;  // Shut off lightshow to save power
        checkBat = 0;
        
        if(debugMode) {
          Serial.println("!!! BATTERIE FAIBLE - LEDs désactivées !!!");
        }
      }
    } 
  }
}

void bootLightshow(){
  // Light show on boot 
  for (byte i = 0; i < LED_NUM; i++) {
    LEDFader *led = &leds[i];
    led->fade(200, 100); 
    delay(100);
    led->fade(0, 100);  
    delay(50);
  }
}

// Provide float map function
float mapfloat(float x, float in_min, float in_max, float out_min, float out_max)
{
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

//interrupt timing sample array
void sample()
{
  if(index < samplesize) {
    samples[index] = micros() - microseconds;
    microseconds = samples[index] + microseconds; //rebuild micros() value w/o recalling micros()
    index += 1;
  }
}

void analyzeSample()
{
  //analysis variables
  unsigned long averg = 0;
  unsigned long maxim = 0;
  unsigned long minim = 100000;
  float stdevi = 0;
  unsigned long delta = 0;
  byte change = 0;

  if (index == samplesize) { //array is full
    unsigned long sampanalysis[analysize];
    for (byte i=0; i<analysize; i++){ 
      sampanalysis[i] = samples[i+1];  //load analysis table (skip first element)
      //calculate manually to save memory
      if(sampanalysis[i] > maxim) { maxim = sampanalysis[i]; }
      if(sampanalysis[i] < minim) { minim = sampanalysis[i]; }
      averg += sampanalysis[i];
      stdevi += sampanalysis[i] * sampanalysis[i];  //prep stdevi
    }

    //manual calculation to save memory
    averg = averg/analysize;
    stdevi = sqrt(stdevi / analysize - averg * averg); //calculate stdevi
    if (stdevi < 1 || isnan(stdevi)) { stdevi = 1.0; } //protection contre NaN et min stdevi
    delta = maxim - minim; 
    currentDelta = delta; // Mise à jour pour les LEDs
    
    // *** DEBUG - Affichage des valeurs brutes ***
    if(debugMode) {
      Serial.print("Avg:");
      Serial.print(averg);
      Serial.print(" Max:");
      Serial.print(maxim);
      Serial.print(" Min:");
      Serial.print(minim);
      Serial.print(" StdDev:");
      Serial.print(stdevi);
      Serial.print(" Delta:");
      Serial.print(delta);
      Serial.print(" Seuil:");
      Serial.print(stdevi * threshold);
    }
    
    // *** DÉTECTION DE CHANGEMENT BIODATA ***
    // Système anti-saturation avec limitation temporelle et protection NaN
    static unsigned long lastTrigger = 0;
    unsigned long timeSinceLastTrigger = currentMillis - lastTrigger;
    float seuil = stdevi * threshold;
    
    // Protection contre les valeurs NaN dans le calcul de seuil
    if (isnan(seuil)) {
      seuil = 1000; // Seuil de secours si calcul impossible
    }
    
    if ((delta > seuil) && (timeSinceLastTrigger > 100)) { // 100ms minimum entre triggers pour éviter saturation
      change = 1;
      lastTrigger = currentMillis;
      
      if(debugMode) {
        Serial.println(" -> DÉCLENCHEMENT!");
      }
    } else {
      if(debugMode) {
        Serial.println(" -> pas de déclenchement");
      }
    }
    
    if(change) { // *** GÉNÉRATION NOTE ET CONTRÔLE ***
      int dur = 150+(map(delta%127,1,127,100,2500)); //note duration
      int ramp = 3 + (dur%100); //control slide rate
      
      // *** SÉLECTION INTELLIGENTE DU CANAL DIGITAKT ***
      int digitaktChannel = selectDigitaktChannel(delta);
      
      // Set note based on average
      int setnote = map(averg%127, 1, 127, noteMin, noteMax);
      setnote = scaleNote(setnote, scaleSelect, root);  //apply musical scale
      
      // *** GESTION VÉLOCITÉ CONFIGURABLE ***
      int velocity;
      if(velocityMode == 0) {
        // Mode 0: Vélocité fixe pour audibilité uniforme
        velocity = 85; // Valeur fixe audible sur tous les canaux
      } else {
        // Mode 1: Vélocité dynamique adaptée selon le mode détection
        if(detectionMode == 0) {
          // Mode HUMAIN : delta élevé, diviser par 80
          velocity = constrain(delta / 80, 1, 127);
        } else {
          // Mode PLANTES : delta 4-12, multiplier par 9
          velocity = constrain(delta * 9, 36, 127);
        }
      }
      
      // Envoi note sur canal Digitakt sélectionné
      setNote(setnote, velocity, dur, digitaktChannel);
      
      // *** DÉCLENCHER LEDS ACTIVITÉ BIODATA ***
      triggerChannelLEDs(digitaktChannel, delta);
      
      // *** DEBUG TEMPORAIRE MODE MIDI - Flash LED pour confirmer trigger ***
      if(!debugMode && noteLEDs) {
        // En mode MIDI, faire flasher une LED pour confirmer l'activité
        leds[0].fade(255, 20); // Flash rapide LED 0
        delay(1);
        leds[0].fade(0, 50);
      }
  
      // *** CONTRÔLE CC 82 (FILTER CUTOFF) ***
      // CC 82 basé sur delta, adapté selon le mode détection
      int targetFilter;
      if(detectionMode == 0) {
        // Mode HUMAIN : delta 200-5000
        targetFilter = map(constrain(delta, 200, 5000), 200, 5000, 10, 127);
      } else {
        // Mode PLANTES : delta 4-12
        targetFilter = map(constrain(delta, 4, 12), 4, 12, 10, 127);
      }
      
      // Envoi CC selon le mode sélectionné
      if(!debugMode) {
        if(ccMode == 0) {
          // Mode 0: CC sur le même canal que la note
          midiSerial(176, digitaktChannel, controlNumber, targetFilter);
        } else {
          // Mode 1: CC sur tous les canaux
          for(int ch = 1; ch <= 8; ch++) {
            midiSerial(176, ch, controlNumber, targetFilter);
          }
        }
        
        // *** CONTRÔLE CC 4 (VÉLOCITÉ) - CARACTÈRE SUPPLÉMENTAIRE ***
        // Envoie la vélocité de la note sur CC 4 du canal correspondant
        midiSerial(176, digitaktChannel, velocityCC, velocity);
      }
      
      if(debugMode) {
        Serial.print("NOTE: ");
        Serial.print(setnote);
        Serial.print(" VEL: ");
        Serial.print(velocity);
        Serial.print(velocityMode ? " (DYN)" : " (FIX)");
        Serial.print(" DUR: ");
        Serial.print(dur);
        Serial.print(" [");
        Serial.print(detectionMode == 0 ? "HUMAIN" : "PLANTE");
        Serial.print("] CC82: ");
        Serial.print(targetFilter);
        Serial.print(" CC4: ");
        Serial.println(velocity);
      }
    }
    
    //reset array for next sample
    index = 0;
  }
}

int scaleSearch(int note, int scale[], int scalesize) {
  for(byte i=1; i<scalesize; i++) {
    if(note == scale[i]) { 
      return note; 
    }
    else { 
      if(note < scale[i]) { 
        return scale[i]; 
      } 
    }
  }
  return 6; //give arbitrary value rather than fail
}

int scaleNote(int note, int scale[], int root) {
  //input note mod 12 for scaling, note/12 octave
  //search array for nearest note, return scaled*octave
  int scaled = note%12;
  int octave = note/12;
  int scalesize = (scale[0]);
  //search entire array and return closest scaled note
  scaled = scaleSearch(scaled, scale, scalesize);
  scaled = (scaled + (12 * octave)) + root; //apply octave and root
  return scaled;
}

// *** VERSION DIGITAKT MK1 v027 - CONFIGURATION FINALE ***
// - Basé sur le code original MIDIsprout v021
// - Adaptation complète pour Elektron Digitakt MK1
// - Répartition intelligente sur 8 canaux MIDI selon intensité
// - Mode DEBUG/MIDI commutable (variable debugMode)
// - CC 82 = Filter Cutoff sur canal 1
// - Gamme Chromatique par défaut (toutes les notes)
// - Range notes 36-96 (C2-C7, optimal pour Digitakt)
// - Contrôle sensibilité potentiomètre A0 + bouton reset A1
// - Seuils calibrés pour capteur biodata humain
// - Vélocités 70-127 optimisées pour échantillonnage
// - Limitation temporelle anti-saturation (50ms entre triggers)
//
// UTILISATION:
// - debugMode = 1 : Monitor série 9600 baud pour calibrage
// - debugMode = 0 : MIDI 31250 baud pour Digitakt
// - Potentiomètre A0 : Sensibilité (droite = plus sensible)
// - Bouton A1 : Reset sensibilité à valeur par défaut
// - LEDs : Indicateur niveau sensibilité + feedback canal actif
