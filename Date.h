#pragma once
#include <string>

using namespace std;

/**
 * @class Date
 * @brief Représente une date (Jour, Mois, Année) et fournit des fonctions de validation.
 */
class Date {
    private:
    int jour;   ///< Jour du mois (1-31)
    int mois;   ///< Mois de l'année (1-12)
    int annee;  ///< Année (ex: 2026)

    public:
    /** 
     * @brief Constructeur par défaut et paramétré.
     * @param j Jour.
     * @param m Mois.
     * @param a Année.
     */
    Date(int j = 12, int m = 4, int a = 2026);
    
    /**
     * @brief Constructeur à partir d'une chaîne de caractères.
     * @param dateStr La chaîne de date au format "JJ/MM/AAAA".
     */
    Date(const string& dateStr);
    
    /**
     * @brief Vérifie la validité d'une chaîne de date (format, nombre de jours, bissextiles).
     * @param dateStr La chaîne à vérifier.
     * @return true si la date est valide et bien formatée, false sinon.
     */
    static bool estValide(const string& dateStr);

    // Getters
    int getJour() const;   ///< @return Le jour
    int getMois() const;   ///< @return Le mois
    int getAnnee() const;  ///< @return L'année

    // Opérateurs relationnels pour le tri
    bool operator<(const Date& other) const;  ///< @brief Trie par année, puis mois, puis jour
    bool operator==(const Date& other) const; ///< @brief Vérifie si deux dates sont identiques
    bool operator>(const Date& other) const;  ///< @brief Vérifie si la date est strictement supérieure à l'autre

    /**
     * @brief Convertit la date en format affichable.
     * @return Chaîne au format "JJ/MM/AAAA".
     */
    string toString() const;

    /** @brief Destructeur standard */
    ~Date();
};