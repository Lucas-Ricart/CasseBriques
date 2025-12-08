#pragma once

#include "Brique.h"
#include <vector>
#include <string>
#include <memory>

/**
 * @brief Gestionnaire de niveaux pour le jeu Casse-Briques
 * 
 * Permet de :
 * - Charger des niveaux depuis des fichiers texte
 * - Générer des niveaux procéduralement
 * - Gérer la progression entre niveaux
 */
class NiveauManager {
private:
    int niveauActuel;
    int niveauMax;
    std::vector<std::vector<std::vector<char>>> niveauxData; // [niveau][ligne][colonne]
    
    // Configuration des niveaux
    static constexpr int LIGNES_MAX = 12;
    static constexpr int COLONNES_MAX = 15;
    static constexpr float ESPACEMENT_BRIQUES = 5.0f;

public:
    /**
     * @brief Constructeur du gestionnaire de niveaux
     */
    NiveauManager();

    /**
     * @brief Charge un niveau depuis un fichier
     * @param filename Nom du fichier à charger
     * @return true si le chargement a réussi
     */
    bool chargerNiveau(const std::string& filename);

    /**
     * @brief Génère tous les niveaux par défaut
     */
    void genererNiveauxDefaut();

    /**
     * @brief Crée la grille de briques pour le niveau actuel
     * @param screenWidth Largeur de l'écran
     * @param screenHeight Hauteur de l'écran
     * @return Grille 2D de briques
     */
    std::vector<std::vector<std::unique_ptr<Brique>>> 
    creerGrilleNiveau(float screenWidth, float screenHeight);

    /**
     * @brief Passe au niveau suivant
     * @return true si il y a un niveau suivant
     */
    bool niveauSuivant();

    /**
     * @brief Retourne au niveau précédent
     * @return true si il y a un niveau précédent
     */
    bool niveauPrecedent();

    /**
     * @brief Remet à zéro au premier niveau
     */
    void resetNiveau();

    /**
     * @brief Sauvegarde un niveau dans un fichier
     * @param filename Nom du fichier de sauvegarde
     * @param grille Grille de briques à sauvegarder
     * @return true si la sauvegarde a réussi
     */
    bool sauvegarderNiveau(const std::string& filename, 
                          const std::vector<std::vector<std::unique_ptr<Brique>>>& grille);

    // Getters
    int getNiveauActuel() const { return niveauActuel; }
    int getNiveauMax() const { return niveauMax; }
    bool aProchainNiveau() const { return niveauActuel < niveauMax; }

    /**
     * @brief Obtient des informations sur le niveau actuel
     * @return String avec infos du niveau
     */
    std::string getInfoNiveau() const;

private:
    /**
     * @brief Convertit un caractère en type de brique
     * @param c Caractère du fichier niveau
     * @return Type de brique correspondant
     */
    BriqueType charToBriqueType(char c) const;

    /**
     * @brief Génère un niveau procédural
     * @param numeroNiveau Numéro du niveau à générer
     * @return Data du niveau généré
     */
    std::vector<std::vector<char>> genererNiveauProcedurale(int numeroNiveau);

    /**
     * @brief Valide les données d'un niveau
     * @param data Data du niveau à valider
     * @return true si valide
     */
    bool validerNiveauData(const std::vector<std::vector<char>>& data) const;
};