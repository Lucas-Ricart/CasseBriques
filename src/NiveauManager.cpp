#include "NiveauManager.h"
#include <fstream>
#include <iostream>
#include <random>
#include <algorithm>

NiveauManager::NiveauManager() : niveauActuel(0), niveauMax(0) {
    genererNiveauxDefaut();
}

bool NiveauManager::chargerNiveau(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Erreur: Impossible d'ouvrir le fichier " << filename << std::endl;
        return false;
    }
    
    std::vector<std::vector<char>> niveauData;
    std::string ligne;
    
    while (std::getline(file, ligne) && niveauData.size() < LIGNES_MAX) {
        std::vector<char> ligneData;
        for (size_t i = 0; i < ligne.size() && i < COLONNES_MAX; ++i) {
            ligneData.push_back(ligne[i]);
        }
        
        // Remplir avec des espaces si la ligne est trop courte
        while (ligneData.size() < COLONNES_MAX) {
            ligneData.push_back(' ');
        }
        
        niveauData.push_back(ligneData);
    }
    
    file.close();
    
    if (validerNiveauData(niveauData)) {
        niveauxData.push_back(niveauData);
        niveauMax = niveauxData.size() - 1;
        return true;
    }
    
    return false;
}

void NiveauManager::genererNiveauxDefaut() {
    niveauxData.clear();
    
    // Niveau 1 : Simple
    niveauxData.push_back(genererNiveauProcedurale(1));
    
    // Niveau 2 : Intermédiaire
    niveauxData.push_back(genererNiveauProcedurale(2));
    
    // Niveau 3 : Difficile
    niveauxData.push_back(genererNiveauProcedurale(3));
    
    // Niveau 4 : Expert
    niveauxData.push_back(genererNiveauProcedurale(4));
    
    // Niveau 5 : Master
    niveauxData.push_back(genererNiveauProcedurale(5));
    
    niveauMax = niveauxData.size() - 1;
    niveauActuel = 0;
    
    std::cout << "Niveaux générés : " << (niveauMax + 1) << " niveaux disponibles" << std::endl;
}

std::vector<std::vector<std::unique_ptr<Brique>>> 
NiveauManager::creerGrilleNiveau(float screenWidth, float screenHeight) {
    
    std::vector<std::vector<std::unique_ptr<Brique>>> grille;
    
    if (niveauActuel >= static_cast<int>(niveauxData.size())) {
        return grille; // Niveau invalide
    }
    
    const auto& niveauData = niveauxData[niveauActuel];
    sf::Vector2f dimensionsBrique = Brique::getDimensions();
    
    // Calcul du décalage pour centrer la grille
    float largeurTotale = COLONNES_MAX * dimensionsBrique.x + (COLONNES_MAX - 1) * ESPACEMENT_BRIQUES;
    float offsetX = (screenWidth - largeurTotale) / 2.0f;
    float offsetY = 50.0f; // Marge du haut
    
    for (size_t ligne = 0; ligne < niveauData.size(); ++ligne) {
        std::vector<std::unique_ptr<Brique>> ligneBriques;
        
        for (size_t colonne = 0; colonne < niveauData[ligne].size(); ++colonne) {
            char c = niveauData[ligne][colonne];
            
            if (c != ' ' && c != '.') { // ' ' et '.' = pas de brique
                float x = offsetX + colonne * (dimensionsBrique.x + ESPACEMENT_BRIQUES) + dimensionsBrique.x / 2.0f;
                float y = offsetY + ligne * (dimensionsBrique.y + ESPACEMENT_BRIQUES) + dimensionsBrique.y / 2.0f;
                
                BriqueType type = charToBriqueType(c);
                auto brique = std::make_unique<Brique>(sf::Vector2f(x, y), type);
                ligneBriques.push_back(std::move(brique));
            } else {
                ligneBriques.push_back(nullptr); // Pas de brique
            }
        }
        
        grille.push_back(std::move(ligneBriques));
    }
    
    std::cout << "Niveau " << (niveauActuel + 1) << " créé avec " 
              << grille.size() << " lignes" << std::endl;
    
    return grille;
}

bool NiveauManager::niveauSuivant() {
    if (niveauActuel < niveauMax) {
        niveauActuel++;
        return true;
    }
    return false;
}

bool NiveauManager::niveauPrecedent() {
    if (niveauActuel > 0) {
        niveauActuel--;
        return true;
    }
    return false;
}

void NiveauManager::resetNiveau() {
    niveauActuel = 0;
}

bool NiveauManager::sauvegarderNiveau(const std::string& filename, 
                                     const std::vector<std::vector<std::unique_ptr<Brique>>>& grille) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    for (const auto& ligne : grille) {
        for (const auto& brique : ligne) {
            if (brique && !brique->estDetruite()) {
                // Convertir le type de brique en caractère
                switch (brique->getType()) {
                    case BriqueType::NORMALE:
                        file << 'N';
                        break;
                    case BriqueType::RESISTANT:
                        file << 'R';
                        break;
                    case BriqueType::FRAGILE:
                        file << 'F';
                        break;
                    case BriqueType::INDESTRUCTIBLE:
                        file << 'I';
                        break;
                    case BriqueType::EXPLOSIVE:
                        file << 'E';
                        break;
                    case BriqueType::BONUS:
                        file << 'B';
                        break;
                    default:
                        file << 'N';
                        break;
                }
            } else {
                file << ' ';
            }
        }
        file << '\n';
    }
    
    file.close();
    return true;
}

std::string NiveauManager::getInfoNiveau() const {
    std::string info = "Niveau " + std::to_string(niveauActuel + 1) + "/" + std::to_string(niveauMax + 1);
    
    switch (niveauActuel + 1) {
        case 1:
            info += " - Débutant";
            break;
        case 2:
            info += " - Facile";
            break;
        case 3:
            info += " - Moyen";
            break;
        case 4:
            info += " - Difficile";
            break;
        case 5:
            info += " - Expert";
            break;
        default:
            info += " - Master";
            break;
    }
    
    return info;
}

BriqueType NiveauManager::charToBriqueType(char c) const {
    switch (c) {
        case 'N': case 'n': case '1':
            return BriqueType::NORMALE;
        case 'R': case 'r': case '2':
            return BriqueType::RESISTANT;
        case 'F': case 'f': case '3':
            return BriqueType::FRAGILE;
        case 'I': case 'i': case '4':
            return BriqueType::INDESTRUCTIBLE;
        case 'E': case 'e': case '5':
            return BriqueType::EXPLOSIVE;
        case 'B': case 'b': case '6':
            return BriqueType::BONUS;
        default:
            return BriqueType::NORMALE;
    }
}

std::vector<std::vector<char>> NiveauManager::genererNiveauProcedurale(int numeroNiveau) {
    std::vector<std::vector<char>> niveau;
    std::random_device rd;
    std::mt19937 gen(rd());
    
    int lignes = std::min(4 + numeroNiveau, LIGNES_MAX);
    int colonnes = std::min(8 + numeroNiveau, COLONNES_MAX);
    
    // Génération selon le niveau
    for (int ligne = 0; ligne < lignes; ++ligne) {
        std::vector<char> ligneData(COLONNES_MAX, ' ');
        
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            float probabiliteBrique = 0.7f + (numeroNiveau * 0.05f);
            std::uniform_real_distribution<> dis(0.0, 1.0);
            
            if (dis(gen) < probabiliteBrique) {
                // Choix du type de brique selon le niveau
                std::uniform_int_distribution<> typeDis(1, 10);
                int typeRoll = typeDis(gen);
                
                char typeBrique = 'N'; // Normal par défaut
                
                if (numeroNiveau >= 2) {
                    if (typeRoll <= 2) typeBrique = 'R'; // Résistant
                    else if (typeRoll == 3) typeBrique = 'F'; // Fragile
                }
                
                if (numeroNiveau >= 3) {
                    if (typeRoll == 4) typeBrique = 'E'; // Explosif
                    else if (typeRoll == 5) typeBrique = 'B'; // Bonus
                }
                
                if (numeroNiveau >= 4) {
                    if (typeRoll == 6) typeBrique = 'I'; // Indestructible
                }
                
                ligneData[colonne] = typeBrique;
            }
        }
        
        niveau.push_back(ligneData);
    }
    
    return niveau;
}

bool NiveauManager::validerNiveauData(const std::vector<std::vector<char>>& data) const {
    if (data.empty() || data.size() > LIGNES_MAX) {
        return false;
    }
    
    for (const auto& ligne : data) {
        if (ligne.size() > COLONNES_MAX) {
            return false;
        }
    }
    
    return true;
}