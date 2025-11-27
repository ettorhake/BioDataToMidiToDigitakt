# 🚀 Instructions de Déploiement GitHub

## Préparation du Repository

### 1. Initialisation Git (si pas déjà fait)
```bash
cd BiodataSonification_Digitakt_v027
git init
```

### 2. Configuration utilisateur Git
```bash
git config user.name "Votre Nom"
git config user.email "votre.email@example.com"
```

### 3. Ajout des fichiers
```bash
# Ajouter tous les fichiers
git add .

# Vérifier les fichiers ajoutés
git status
```

### 4. Premier commit
```bash
git commit -m "🌱 v027: Initial release - Dual sensor support (Human + Plants) for Digitakt MK1

Features:
- Dual detection modes (Human biodata + Plant galvanic)
- Adaptive CC mapping per sensor type  
- Intelligent channel distribution 1-8
- Smart LED feedback system
- Simplified interface with direct code config

Based on MIDIsprout v021 with complete Elektron Digitakt MK1 optimization"
```

## Création du Repository GitHub

### Option A : Via Interface Web GitHub
1. **Aller sur** https://github.com/new
2. **Nom du repository** : `biodata-sonification-digitakt-mk1`
3. **Description** : `🌱 Dual-sensor biodata sonification for Elektron Digitakt MK1 - Human & Plant galvanic response to MIDI`
4. **Visibilité** : Public (recommandé pour open source)
5. **Ne pas** initialiser avec README (on a déjà le nôtre)
6. **Créer** le repository

### Option B : Via GitHub CLI (si installé)
```bash
gh repo create biodata-sonification-digitakt-mk1 --public --description "🌱 Dual-sensor biodata sonification for Elektron Digitakt MK1"
```

## Connexion et Push

### 1. Ajouter le remote GitHub
```bash
# Remplacer USERNAME par votre nom d'utilisateur GitHub
git remote add origin https://github.com/USERNAME/biodata-sonification-digitakt-mk1.git
```

### 2. Pousser le code
```bash
# Première push avec création de la branche main
git push -u origin main
```

## Configuration Repository GitHub

### 1. Topics/Tags suggérés
Dans les paramètres du repo, ajouter ces topics :
```
arduino midi biodata sonification elektron digitakt plants music generative galvanic
```

### 2. Description du Repository
```
🌱 Advanced biodata sonification system for Elektron Digitakt MK1. Convert plant galvanic responses and human biodata into expressive MIDI sequences with intelligent 8-channel distribution and adaptive controls.
```

### 3. Website (optionnel)
Si vous avez un site de démo ou blog post : `https://votre-site.com/biodata-digitakt`

## Releases GitHub

### Créer la Release v027
1. **Aller** dans l'onglet "Releases" du repository
2. **Cliquer** "Create a new release"
3. **Tag version** : `v0.2.7`
4. **Release title** : `v0.2.7 - Dual Sensor Revolution 🌱👤`
5. **Description** :

```markdown
## 🌟 Major Update: Dual Sensor Support

This release introduces **revolutionary dual-sensor capability**, allowing the same Arduino code to work optimally with both **human biodata** and **plant galvanic responses**.

### ✨ New Features

#### 🎛️ Dual Detection Modes
- **Human Mode** (`detectionMode = 0`): Calibrated for human biodata (delta 200-20000+)
- **Plant Mode** (`detectionMode = 1`): Optimized for plant galvanic responses (delta 2-20)

#### 🎚️ Adaptive Controls
- **Smart CC Mapping**: Auto-adapts CC 82 ranges per sensor type
- **Intelligent Velocity**: Mode-specific velocity calculations
- **Dynamic LEDs**: Activity feedback calibrated per detection mode

#### 💡 Enhanced Interface
- **Simplified Control**: Direct code configuration, button = sensitivity reset only
- **Smart LEDs**: Real-time biodata activity + temporary sensitivity display
- **Improved Calibration**: Separate channel ranges for optimal performance

### 🔧 Technical Improvements
- Enhanced channel distribution (plants now use channels 1-4 effectively)
- Adaptive MIDI CC ranges for audible filter control
- Intelligent LED intensity mapping per sensor type
- Comprehensive debug output with mode indicators

### 📋 Quick Setup

```cpp
// Configure for your sensor type
byte detectionMode = 1;    // 0 = HUMAN, 1 = PLANTS
byte debugMode = 1;        // 1 = debug, 0 = MIDI mode
```

### 🎵 Perfect for Digitakt MK1
- 8-channel intelligent MIDI distribution
- CC 82 (Filter Cutoff) + CC 4 (Velocity) controls  
- Pentatonic scale (musical by default)
- Anti-saturation protection

**Installation**: Upload `.ino` file, configure detection mode, connect sensors, enjoy! 🎶

Based on MIDIsprout v021 with complete Elektron Digitakt MK1 optimization.
```

6. **Attach files** : Le fichier .ino principal
7. **Publish release**

## Maintenance Continue

### Updates futures
```bash
# Modifier le code...
git add .
git commit -m "🐛 Fix: Description du fix"
git push

# Pour nouvelle version
git tag v0.2.8
git push --tags
```

### Issues et Contributions
- **Activer** les Issues dans les paramètres du repo
- **Créer** des templates d'issues pour bugs/features
- **Encourager** les contributions avec un CONTRIBUTING.md

## 📱 Partage et Promotion

### Réseaux recommandés
1. **Reddit** : r/arduino, r/WeAreTheMusicMakers, r/electronicmusic
2. **Discord** : Communautés Arduino et musique électronique  
3. **YouTube** : Vidéo démo avec plante + Digitakt
4. **Instagram** : Photos/vidéos courtes du setup

### Hashtags suggérés
```
#Arduino #MIDI #Biodata #Plants #Elektron #Digitakt #GenerativeMusic 
#PlantMusic #BioSonification #ExperimentalMusic #InteractiveArt
```

## ✅ Checklist Final

- [ ] Code uploadé et testé
- [ ] README.md complet et à jour
- [ ] CHANGELOG.md détaillé
- [ ] LICENSE choisi (MIT recommandé)
- [ ] .gitignore approprié
- [ ] Release v027 créée
- [ ] Topics/tags ajoutés
- [ ] Description repository optimisée
- [ ] Issues activées
- [ ] Premier partage sur réseaux

**🎉 Votre projet est maintenant prêt pour la communauté open source !**
