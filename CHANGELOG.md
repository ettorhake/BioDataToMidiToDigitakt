# Changelog - Biodata Sonification Digitakt MK1

Toutes les modifications importantes de ce projet seront documentées dans ce fichier.

## [v027] - 2025-11-27 - **DUAL SENSOR SUPPORT**

### 🌟 Ajouté
- **Support dual-capteur** : Corps humain ET plantes dans le même code
- **Mode détection configurable** : `detectionMode` 0=HUMAIN, 1=PLANTES  
- **Calibrations spécialisées** :
  - `channelRangesHuman[8]` : Seuils 5000-250 (deltas élevés)
  - `channelRangesPlant[8]` : Seuils 15-2 (deltas faibles)
- **CC adaptatifs** : Mapping automatique selon le mode de détection
- **Vélocité intelligente** : Division/multiplication selon le capteur
- **LEDs adaptatives** : Intensité calibrée par mode

### 🔄 Modifié  
- **Interface simplifiée** : Bouton = reset sensibilité uniquement
- **LEDs intelligentes** : Activité biodata + indication temporaire sensibilité
- **CC 82 dynamique** : Auto-adaptation des plages selon capteur
- **Documentation complète** : README détaillé avec exemples d'usage

### 🐛 Corrigé
- **Problème répartition canaux** : Plantes coincées sur canaux 5-8
- **CC inaudibles** : Valeurs adaptées aux faibles deltas plantes
- **LEDs confuses** : Distinction claire sensibilité vs activité

## [v026] - 2025-11-25 - **ADVANCED CONTROL**

### 🌟 Ajouté
- **CC 4 (Vélocité)** : Contrôle caractère supplémentaire
- **Vélocité configurable** : Mode fixe vs dynamique
- **Vélocité étendue** : Range 20-127 (contraste élevé)
- **Mode CC broadcast** : Diffusion sur tous les canaux

### 🔄 Modifié
- **Vélocité dynamique** : Basée sur valeurs delta brutes
- **Sample size** : Augmenté à 15 pour stabilité
- **Interface bouton** : Triple-clic pour modes vélocité

## [v025] - 2025-11-20 - **DIGITAKT OPTIMIZATION**

### 🌟 Ajouté
- **8 canaux MIDI** : Répartition intelligente selon intensité
- **CC 82 (Filter Cutoff)** : Contrôle expressif adaptatif
- **Gammes musicales** : Support pentatonique, majeure, mineure, chromatique
- **Anti-saturation** : Protection contre triggers multiples
- **Interface LEDs** : Feedback visuel 6 LEDs

### 🔄 Modifié
- **Range notes** : C2-C7 (36-96) optimisé Digitakt
- **Seuils détection** : Calibrés pour biodata humaine
- **Algorithme** : Échantillonnage sur 10 puis 15 mesures

### 🗑️ Supprimé
- **Compatibilité générique** : Focus exclusif Digitakt MK1

## [v021] - Original **MIDISPROUT BASE**

### 🌟 Base du projet
- **Capteur galvanique 555** : Détection biodata basique
- **MIDI générique** : Notes et CC simples  
- **Interface Arduino** : Potentiomètre et boutons
- **LEDs feedback** : Indication basique

---

### 🔗 Liens Utiles
- **Repository** : https://github.com/[username]/biodata-sonification-digitakt
- **Issues** : https://github.com/[username]/biodata-sonification-digitakt/issues
- **Releases** : https://github.com/[username]/biodata-sonification-digitakt/releases
