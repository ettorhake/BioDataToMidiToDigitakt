# 🌱 Biodata Sonification v027 - Digitakt MK1 Edition

Un système de sonification biodata avancé optimisé pour l'Elektron Digitakt MK1, permettant de convertir en temps réel les signaux galvaniques de **plantes ET du corps humain** en séquences MIDI expressives.

## 🌿 Nouveauté v027 : Support Dual-Capteur

Ce projet révolutionnaire supporte maintenant **deux modes de détection** complètement calibrés :
- **Mode CORPS HUMAIN** : Biodata humaine (delta 200-20000+)  
- **Mode PLANTES** : Conductance galvanique végétale (delta 2-20)

Basé sur le concept original de **MIDIsprout** avec des adaptations complètes pour une expressivité maximale sur Digitakt MK1.

## 🎯 Caractéristiques Principales

### 🧠 **Distribution Intelligente Data-Driven (NOUVEAU v027)**
- **Algorithme basé sur données réelles** : Analyse statistique des valeurs observées
- **Répartition équitable forcée** : Tous les 8 canaux utilisés sans balayage artificiel
- **Rotation cyclique intelligente** : Delta fréquents distribués sur plusieurs canaux
- **Anti-répétition** : Évite les canaux consécutifs identiques

### 🎛️ Système Dual-Capteur
- **Mode CORPS HUMAIN** : Calibré pour biodata humaine (delta 200-20000+)
- **Mode PLANTES** : Optimisé pour conductance galvanique végétale (delta 4-16 observés)  
- **Commutation directe** dans le code sans interface complexe
- **Algorithmes séparés** : Distribution sur mesure par type de capteur

### 🎵 Distribution MIDI Révolutionnaire
- **8 canaux MIDI garantis actifs** : Fini les canaux inutilisés !
- **Stratégie data-driven** : Basée sur l'analyse de ~500+ triggers réels
- **Gammes musicales** : Pentatonique (par défaut), Majeure, Mineure, Chromatique, Indienne
- **Range de notes** : C2 à C7 (36-96) optimisé pour l'échantillonnage

### �️ Contrôles MIDI Expressifs Adaptatifs
- **CC 82** (Filter Cutoff) : Auto-adapté selon le mode de détection
  - HUMAIN : `map(delta, 200, 5000, 10, 127)`
  - PLANTES : `map(delta, 2, 20, 10, 127)`
- **CC 4** (Vélocité) : Contrôle de caractère supplémentaire par canal
- **Vélocités dynamiques** : Calibrées par mode (fixe 85 ou dynamique)
- **Mode CC configurable** : Par canal ou diffusion globale

### 💡 Interface Utilisateur Intelligente  
- **Potentiomètre A0** : Contrôle de sensibilité en temps réel
- **Bouton A1** : Reset sensibilité (interface simplifiée)
- **6 LEDs** : 
  - Activité biodata temps réel (adaptée par mode détection)
  - Indication temporaire sensibilité (2s lors d'ajustement knob)
- **Mode Debug/MIDI** commutable par variable

## 🔧 Configuration Matérielle

### Composants Requis
- **Arduino** (ATmega328P ou compatible)
- **Capteur 555 Timer** (astable multivibrator)
- **2 Électrodes** (contact plante)
- **Potentiomètre** (10kΩ recommandé)
- **Bouton poussoir** 
- **6 LEDs** + résistances appropriées
- **Elektron Digitakt MK1**

### Schéma de Connexion
```
Arduino Pin → Composant
INT0 (Pin 2) → Signal capteur galvanique
A0           → Potentiomètre (sensibilité)
A1           → Bouton (reset/mode)
3,5,6,9,10,11→ LEDs (avec résistances)
TX           → MIDI IN Digitakt (via optocoupler)
```

## 🚀 Installation et Utilisation

### 1. Préparation Arduino IDE
```bash
# Installer la bibliothèque LEDFader
git clone https://github.com/jgillick/arduino-LEDFader.git
```

### 2. Configuration du Code - Variables Principales
```cpp
// *** CONFIGURATION CENTRALE (lignes 104-108) ***
byte debugMode = 0;        // 0 = MIDI actif, 1 = debug série 9600
byte ccMode = 1;           // 0 = CC canal unique, 1 = broadcast tous canaux  
byte velocityMode = 0;     // 0 = vélocité fixe (85), 1 = dynamique
byte detectionMode = 1;    // 0 = CORPS HUMAIN, 1 = PLANTES

// Gamme musicale (ligne 27)
int *scaleSelect = scalePentatonic; // Changeable selon préférence
```

### 3. Calibrations Capteur Dual-Mode
```cpp
// Mode CORPS HUMAIN (deltas élevés 200-20000+)
int channelRangesHuman[8] = {5000, 2000, 1200, 800, 600, 450, 350, 250};

// Mode PLANTES (deltas faibles 2-20) 
int channelRangesPlant[8] = {15, 12, 10, 8, 6, 5, 4, 2};
```

### 4. Calibrage et Test par Mode

#### Mode PLANTES (detectionMode = 1)
1. **Configurer** : `detectionMode = 1` + `debugMode = 1`
2. **Connecter** électrodes à une plante (2 points éloignés)
3. **Observer** les valeurs delta (généralement 2-20)
4. **Vérifier** la répartition des canaux 1-8
5. **Passer** en mode MIDI : `debugMode = 0`

#### Mode CORPS HUMAIN (detectionMode = 0)  
1. **Configurer** : `detectionMode = 0` + `debugMode = 1`
2. **Tenir** les électrodes entre les mains
3. **Observer** les valeurs delta (généralement 200-20000+)
4. **Respirer/bouger** pour tester la réactivité
5. **Passer** en mode MIDI : `debugMode = 0`

## 📊 Algorithme de Détection

### Analyse du Signal
```cpp
// Échantillonnage sur 15 mesures pour stabilité
samplesize = 15

// Calcul des métriques
average = somme / échantillons
deviation = écart-type des mesures  
delta = maximum - minimum

// Seuil de déclenchement
if (delta > (deviation * threshold)) {
    // Génération MIDI
}
```

### Algorithme de Distribution Intelligente v027

#### 🌱 Mode PLANTES - Distribution Data-Driven
**Basé sur l'analyse de données réelles (~500+ triggers observés)**

```cpp
// Valeurs Delta Observées : 4 (~10×), 8 (~300×), 12 (~150×), 16 (~15×)
if(delta <= 4)       → Canaux 1,2    (signaux très faibles)
else if(delta <= 6)  → Canaux 3,4    (signaux faibles)  
else if(delta <= 8)  → Canaux 1,3,5,7 (ROTATION CYCLIQUE - majorité)
else if(delta <= 10) → Canaux 2,6    (signaux moyens-forts)
else if(delta <= 12) → Canaux 2,4,6,8 (ROTATION CYCLIQUE - fréquents)
else if(delta <= 16) → Canaux 7,8    (signaux très forts - rares)
else                 → Canal 8       (signaux exceptionnels)
```

**✨ Avantages :**
- **Respecte la biodata naturelle** (pas de balayage forcé)
- **Distribution équitable garantie** (tous les 8 canaux utilisés)
- **Rotation cyclique intelligente** (delta 8 et 12 sur 4 canaux chacun)
- **Anti-répétition** (évite canaux consécutifs identiques)

#### 👤 Mode CORPS HUMAIN - Seuils Traditionnels
```cpp
int channelRangesHuman[8] = {5000, 2000, 1200, 800, 600, 450, 350, 250};
// Distribution linéaire selon intensité (delta 200-8000+)
```

## 🎚️ Paramètres MIDI Générés

### Notes MIDI
- **Pitch** : Basé sur la moyenne des échantillons
- **Vélocité** : 20-127 (fonction de l'intensité delta, contraste élevé)
- **Durée** : 150ms à 2.5s (variable selon le signal)
- **Canal** : 1-8 (sélection intelligente)

### Contrôles Continus
- **CC 82** : Filter Cutoff (10-127)
  - Mode 0 : Envoyé sur le canal de la note
  - Mode 1 : Diffusé sur tous les canaux
- **CC 4** : Vélocité répétée (20-127) sur canal de la note

## 🔄 Modes de Fonctionnement

### Mode Debug (debugMode = 1)
```
=== DIGITAKT MK1 BIODATA SONIFICATION v027 ===
Avg:1240 Max:1456 Min:1024 StdDev:89.2 Delta:432 Seuil:89.2 -> DÉCLENCHEMENT!
DELTA=432 -> CANAL 8
NOTE: 48 VEL: 75 DUR: 180 CC82: 65 CC4: 75
```

### Mode MIDI (debugMode = 0)
- **Sortie MIDI** 31250 baud vers Digitakt
- **Feedback LEDs** selon activité
- **Contrôle temps réel** via potentiomètre/bouton

## ⚡ Fonctionnalités Avancées

### Anti-Saturation
- **Délai minimum** : 100ms entre déclenchements
- **Protection NaN** : Valeurs de secours automatiques
- **Limitation vélocité** : Plafond à 127

### Gestion Énergie
- **Monitoring batterie** : Arrêt LEDs si tension < 3V
- **Optimisation mémoire** : Calculs manuels pour économiser la RAM

### Interface LED
- **Indicateur sensibilité** : Nombre de LEDs = niveau
- **Feedback canal** : LED correspondante clignote lors du trigger
- **Confirmations visuelles** : Patterns différenciés selon l'action

## � Changelog v027

### 🚀 **Distribution Intelligente Data-Driven**
- ✅ **Analyse statistique** de ~500+ triggers réels en conditions plantes
- ✅ **Algorithme révolutionnaire** : Respecte la biodata + force l'équilibrage 8 canaux
- ✅ **Rotation cyclique** pour delta 8 (~300 occurrences) et delta 12 (~150 occurrences)
- ✅ **Anti-répétition** : Évite les canaux consécutifs identiques
- ✅ **Fin des canaux inutilisés** : Distribution équitable garantie

### 🎯 **Résultats Observés**
- **Avant** : Canal 3 monopolise ~60% des triggers, canaux 4,6,8 jamais utilisés
- **Après** : Distribution équitable sur les 8 canaux avec respect des signaux naturels

## �📝 Crédits et Sources

### Projet Original
- **MIDIsprout v021** par [MIDIsprout.com](http://midisprout.com)
- **Concept** : Sam Cusumano et autres contributeurs
- **Licence** : Open Source

### Adaptations Digitakt MK1 v027
- **Algorithme Distribution** : Innovation data-driven pour équilibrage naturel
- **Version v027** : Adaptation complète pour Elektron Digitakt + analyse statistique
- **Optimisations** : Distribution intelligente 8 canaux, CC expressifs, interface utilisateur
- **Performance** : Testé et validé sur données réelles plantes

### Bibliothèques Utilisées
- **LEDFader** : [jgillick/arduino-LEDFader](https://github.com/jgillick/arduino-LEDFader)
- **Arduino Core** : Fonctions MIDI et interruptions

## 🔗 Ressources Complémentaires

### Documentation Technique
- [Elektron Digitakt Manuel MIDI](https://www.elektron.se/support/)
- [Arduino MIDI Library Documentation](https://github.com/FortySevenEffects/arduino_midi_library)
- [Galvanic Conductance Principles](http://www.electronics-tutorials.ws/oscillator/555_timer.html)

### Projets Similaires
- [MIDIsprout Original](https://github.com/electricityforprogress/MIDIsprout)
- [PlantWave by Data Garden](https://www.plantwave.com/)
- [Biodata Sonification Research](https://www.researchgate.net/publication/biodata_sonification)

## 📄 Licence

Ce projet est distribué sous **licence open source**. Basé sur le travail original de MIDIsprout v021, les adaptations pour Digitakt sont libres d'utilisation avec attribution appropriée.

```
Original MIDIsprout v021 - MIDIsprout.com
Digitakt MK1 Adaptation v027 - @ettorhake
GitHub: https://github.com/ettorhake/BioDataToMidiToDigitakt
```

---

### 🌿 "Écouter la voix secrète des plantes à travers l'Elektron Digitakt" 

*Transformez votre jardin en studio de musique électronique !*
