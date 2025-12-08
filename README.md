# Casse-Briques

Bienvenue dans Casse-Bugues, le jeu où tu ne détruis pas seulement des briques, mais aussi les bugs qui hantent ton code !

## Description du projet

Le projet consiste à créer en C++ avec SFML, un jeu de type casse-briques innovant avec un canon contrôlable au lieu d'une raquette traditionnelle.

## Fonctionnalités

### Étape 1 : Mini moteur de jeu
- **GameObjects** : Gestion d'objets avec position, taille, vitesse, rotation
- **InputManager** : Gestion des entrées clavier/souris avec callbacks
- **Système de collisions** : Détection AABB (Axis-Aligned Bounding Box)

### Étape 2 : Gameplay Casse-Briques
- **Canon rotatif** : Suit la souris et tire des projectiles
- **Balles physiques** : Rebondissent sur les murs et détruisent les briques
- **Grille de briques** : Chaque brique a des points de vie et change de couleur
- **Mécaniques avancées** : Tirs limités, onde de choc (bonus)

## Structure du projet

```
CasseBriques/
├── src/           # Fichiers sources (.cpp)
├── include/       # Fichiers headers (.h)
├── assets/        # Ressources (textures, sons)
├── CMakeLists.txt # Configuration compilation
└── README.md      # Ce fichier
```

## Prérequis

- C++17 ou supérieur
- SFML 2.5+
- CMake 3.16+

## Compilation

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Organisation du développement

Le projet est organisé en branches pour le travail d'équipe :

- `alice-gameobjects` : GameObjects et système de collisions
- `bob-input-canon` : InputManager et mécaniques du canon
- `charlie-briques` : Système de briques et niveaux
- `bonus-features` : Fonctionnalités avancées

## Cartes de développement

### En cours (To Do)
- [ ] Implémenter GameObjects de base
- [ ] Ajouter collisions AABB  
- [ ] Créer InputManager
- [ ] Initialiser canon et suivi souris
- [ ] Implémenter tir de balle
- [ ] Créer grille de briques
- [ ] Ajouter vie aux briques
- [ ] Gérer rebonds de balle

### Bonus (Blocked)
- [ ] Collision cercle-AABB avancée
- [ ] AssetManager (singleton)
- [ ] Chargement niveau via fichier
- [ ] Multiples tirs simultanés
- [ ] Onde de choc clic droit

## Auteurs

- Alice : GameObjects et collisions
- Bob : Input et canon  
- Charlie : Briques et niveaux