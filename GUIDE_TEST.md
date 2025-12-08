# Test de compilation du projet Casse-Briques

## Instructions pour tester

### Prérequis
- SFML 2.5+ installé
- CMake 3.16+
- Compilateur C++17

### Compilation rapide (Windows)
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Ou avec Visual Studio
```bash
cmake .. -G "Visual Studio 16 2019"
# Puis ouvrir le .sln généré
```

### Exécution
```bash
./CasseBriques
```

## Contrôles du jeu
- **Souris** : Viser le canon
- **Clic gauche** : Tirer une balle  
- **R** : Redémarrer la partie
- **Échap** : Quitter

## Gameplay
1. Le canon en bas suit votre souris
2. Cliquez pour tirer des balles
3. Les balles rebondissent sur les murs et cassent les briques
4. Briques colorées selon leurs points de vie :
   - 🟥 Rouge : 3 PV
   - 🟠 Orange : 2 PV  
   - 🟡 Jaune : 1 PV
5. Détruisez toutes les briques pour gagner !

## Structure implémentée
- ✅ GameObject : Classe de base avec collisions AABB
- ✅ InputManager : Gestion souris/clavier avec callbacks
- ✅ Canon : Suit la souris, cooldown de tir
- ✅ Balle : Rebonds physiques, détection sortie écran
- ✅ Brique : Système de PV avec changement de couleur
- ✅ Game : Boucle principale, logique gameplay complète