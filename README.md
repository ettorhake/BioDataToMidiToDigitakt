# 🌱 Biodata Sonification v027 - Digitakt MK1 Edition

Un système de sonification biodata optimisé pour Elektron Digitakt MK1, avec mapping dynamique des canaux MIDI et du paramètre CC (Filter Cutoff) basé sur les valeurs réelles du capteur.

## 🚀 Nouveautés v027

- **Distribution dynamique sur 8 canaux MIDI** : Utilisation des bornes deltaMin/deltaMax observées dans le log (ex : 48 à 296) pour garantir l'activation de tous les canaux.
- **Mapping CC 82 (Filter Cutoff) synchronisé** : La valeur du CC est mappée sur la même plage dynamique que les canaux MIDI :
  - `targetFilter = map(constrain(delta, 48, 296), 48, 296, 10, 127);`
- **Debug mode** : Affichage des valeurs brutes et du mapping en temps réel.
- **Vélocité configurable** : Fixe ou dynamique selon le mode.

## ⚡ Utilisation

- **Canaux MIDI et CC** : Répartition et contrôle expressifs garantis sur toute la plage des données du capteur.
- **Configuration** :
  - `debugMode = 1` : Affiche les valeurs et le mapping sur le moniteur série.
  - `debugMode = 0` : Envoi MIDI vers Digitakt.
- **Potentiomètre A0** : Sensibilité en temps réel.
- **Bouton A1** : Reset sensibilité.

## 🔄 Commandes Git pour publier sur GitHub

```powershell
git add BiodataSonification_Digitakt_v027.ino README.md
git commit -m "Mapping dynamique CC 82 et canaux MIDI basé sur deltaMin/deltaMax du log"
git push
```

Si le remote n'est pas configuré :

```powershell
git remote add origin https://github.com/ettorhake/BioDataToMidiToDigitakt.git
git push -u origin main
```

---

Pour plus d'infos et le code source :
https://github.com/ettorhake/BioDataToMidiToDigitakt
