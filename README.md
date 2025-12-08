# 🎮 Casse-Briques SFML

Un jeu de Casse-Briques (Breakout) complet développé en C++ avec SFML, implémentant une architecture orientée objet avancée et des fonctionnalités modernes.

## 🚀 Fonctionnalités

### Système de Jeu Complet
- **Architecture GameObject** : Système de base orienté objet pour tous les éléments du jeu
- **Gestion d'entrées avancée** : InputManager avec système de callbacks
- **Canon intelligent** : Visée automatique vers la souris avec munitions limitées
- **Six types de briques** différents avec comportements uniques
- **Système de niveaux** avec progression et génération procédurale
- **Effets visuels** : Système de particules pour explosions et étincelles

### Types de Briques
- 🟢 **Normale** : Détruite en 1 coup (10 points)
- 🔵 **Résistante** : Nécessite 3 coups (20 points)
- 🔴 **Fragile** : Détruite en 1 coup, rapide (5 points)
- ⚫ **Indestructible** : Impossible à détruire
- 🟠 **Explosive** : Explose en causant des dégâts aux briques voisines (30 points)
- 🟡 **Bonus** : Effets spéciaux et points supplémentaires (50 points)

### Interface et UX
- **Menu principal** avec navigation intuitive
- **Interface de jeu** avec score, vies, niveau
- **Système de pause** et reprendre
- **Écrans de victoire/défaite** avec statistiques
- **Instructions intégrées** pour les nouveaux joueurs

## 🛠️ Architecture Technique

### Structure des Classes
```
GameObject (Base)
├── Canon
├── Brique
└── Munitions

Managers
├── InputManager (Gestion d'événements)
├── NiveauManager (Génération de niveaux)
├── AssetManager (Ressources, Singleton)
└── SystemeParticules (Effets visuels)

Game (Classe principale)
└── États : Menu, EnJeu, Pause, GameOver, Instructions
```

### Technologies Utilisées
- **C++17** : Standard moderne avec fonctionnalités avancées
- **SFML 2.5+** : Graphics, Audio, Window, System
- **CMake** : Système de build cross-platform
- **Git** : Contrôle de version avec workflow de branches

## 📋 Prérequis

### Système d'exploitation
- Windows 10/11 (testé)
- Linux (Ubuntu 20.04+, autres distributions compatibles)

### Dépendances
- **CMake 3.16+**
- **Compilateur C++17** (GCC 8+, Clang 7+, MSVC 2019+)
- **SFML 2.5+** avec modules : graphics, audio, window, system

### Installation SFML

#### Windows
1. Télécharger SFML depuis [sfml-dev.org](https://www.sfml-dev.org/download.php)
2. Extraire vers `C:/SFML-2.6.1/`
3. Ajouter le répertoire bin à votre PATH

#### Linux (Ubuntu/Debian)
```bash
sudo apt update
sudo apt install libsfml-dev cmake g++
```

#### Linux (Fedora/CentOS)
```bash
sudo dnf install SFML-devel cmake gcc-c++
```

## 🔨 Compilation

### Méthode rapide
```bash
# Cloner le repository
git clone https://github.com/Lucas-Ricart/CasseBriques.git
cd CasseBriques

# Créer le répertoire de build
mkdir build && cd build

# Configurer avec CMake
cmake ..

# Compiler
cmake --build .

# Lancer le jeu
./CasseBriques      # Linux
# ou
CasseBriques.exe    # Windows
```

### Configuration manuelle
```bash
# Configuration Debug
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Configuration Release (optimisée)
cmake -DCMAKE_BUILD_TYPE=Release ..

# Compilation parallèle (plus rapide)
cmake --build . --parallel 4
```

## 🎯 Contrôles

| Action | Touche |
|--------|--------|
| Viser | Souris |
| Tirer | Espace |
| Pause/Reprendre | Échap |
| Redémarrer niveau | R |
| Menu principal | Entrée (depuis Game Over) |
| Instructions | I (depuis le menu) |
| Quitter instructions | Échap |

## 🎮 Comment Jouer

1. **Objectif** : Détruire toutes les briques destructibles
2. **Stratégie** : Utilisez les types de briques à votre avantage
   - Visez les briques explosives près de groupes
   - Conservez les briques bonus pour la fin
   - Évitez de gaspiller des munitions sur les briques indestructibles
3. **Progression** : Completez les niveaux pour débloquer des défis plus difficiles
4. **Score** : Maximisez votre score en détruisant efficacement

## 🏗️ Développement

### Structure du Projet
```
CasseBriques/
├── include/          # Headers (.h)
│   ├── GameObject.h
│   ├── InputManager.h
│   ├── Canon.h
│   ├── Brique.h
│   ├── NiveauManager.h
│   ├── SystemeParticules.h
│   ├── AssetManager.h
│   └── Game.h
├── src/              # Sources (.cpp)
│   ├── GameObject.cpp
│   ├── InputManager.cpp
│   ├── Canon.cpp
│   ├── Brique.cpp
│   ├── NiveauManager.cpp
│   ├── SystemeParticules.cpp
│   ├── AssetManager.cpp
│   ├── Game.cpp
│   └── main.cpp
├── build/            # Répertoire de compilation
├── CMakeLists.txt    # Configuration CMake
└── README.md         # Documentation
```

### Workflow Git
Le projet utilise un workflow de branches feature :
- `main` : Branche principale stable
- `feature-gameobjects` : Système GameObject de base
- `feature-canon` : Implémentation Canon + InputManager
- `feature-briques` : Types de briques + NiveauManager
- `feature-bonus` : Particules + Game + AssetManager

### Ajout de Fonctionnalités

#### Nouveau Type de Brique
1. Ajouter l'enum dans `TypeBrique` (Brique.h)
2. Implémenter le comportement dans `Brique::mettreAJour()`
3. Ajouter la couleur dans `Brique::getCouleur()`
4. Mettre à jour `Game::traiterDestructionBrique()`

#### Nouveau Niveau
1. Modifier `NiveauManager::genererNiveau()`
2. Ajouter des patterns dans `genererNiveauProcedurale()`
3. Optionnel : Créer un fichier niveau externe

#### Nouveaux Effets
1. Étendre `SystemeParticules` avec de nouveaux types
2. Ajouter des méthodes `ajouterNouvelEffet()`
3. Intégrer dans `Game::traiterDestructionBrique()`

## 🧪 Tests et Debug

### Mode Debug
```bash
# Compilation avec informations de debug
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .

# Avec GDB (Linux)
gdb ./CasseBriques

# Avec Visual Studio Debugger (Windows)
# Ouvrir le .sln généré par CMake
```

### Vérifications Communes

#### Problème : SFML non trouvé
```bash
# Vérifier l'installation
pkg-config --modversion sfml-graphics  # Linux
# ou vérifier C:/SFML-2.6.1/           # Windows
```

#### Problème : Police non trouvée
- Le jeu cherche automatiquement arial.ttf, calibri.ttf, tahoma.ttf
- Fonctionne sans police (rendu limité)
- Modifiez `AssetManager::chargerRessourcesDefaut()` si nécessaire

#### Problème : Performances
- Mode Release : Bien plus rapide que Debug
- VSync activé par défaut (60 FPS)
- Réduisez le nombre de particules si nécessaire

## 🤝 Contribution

1. Fork le projet
2. Créer une branche feature (`git checkout -b feature/AmazingFeature`)
3. Commit vos changements (`git commit -m 'Add: AmazingFeature'`)
4. Push vers la branche (`git push origin feature/AmazingFeature`)
5. Ouvrir une Pull Request

### Standards de Code
- **C++17** standard minimum
- **Commentaires Doxygen** pour les méthodes publiques
- **RAII** pour la gestion des ressources
- **const-correctness** respectée
- **Noms explicites** en français pour ce projet

## 📝 Licence

Ce projet est sous licence MIT. Voir [LICENSE](LICENSE) pour plus de détails.

## 🎯 Roadmap

### Version 1.1 (Prochaine)
- [ ] Sauvegarde des scores
- [ ] Son et musique
- [ ] Power-ups collectables
- [ ] Animations des briques

### Version 2.0 (Future)
- [ ] Mode multijoueur local
- [ ] Éditeur de niveaux
- [ ] Thèmes visuels
- [ ] Achievements/Succès

## 👨‍💻 Auteur

**Lucas Ricart** - Développeur principal

## 🙏 Remerciements

- **SFML Community** pour l'excellente documentation
- **CMake** pour le système de build flexible
- **Git/GitHub** pour le contrôle de version

---

*Développé avec passion pour démontrer une architecture C++ moderne et des bonnes pratiques de développement de jeux.*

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