#pragma once
#include "Date.h"
#include <string>

using namespace std;

/**
 * @class Event
 * @brief Représente un événement unique dans l'agenda.
 * Un événement est défini par sa date, heure, titre, description, et son niveau de priorité.
 */
class Event {
    private: 
    Date date;           ///< Date de l'événement (Objet Date)
    int heure;           ///< Heure de début (0-23)
    int minute;          ///< Minute de début (0-59)
    int priorite;        ///< Niveau de priorité (1 = Haute, 2 = Moyenne, 3 = Basse)
    string titre;        ///< Titre court de l'événement
    string description;  ///< Description détaillée

    public:
    /**
     * @brief Constructeur principal et par défaut d'un événement.
     * @param d La date.
     * @param h L'heure.
     * @param m La minute.
     * @param p La priorité.
     * @param t Le titre.
     * @param desc La description.
     */
    Event(const Date& d = Date(), int h = 9, int m = 0, int p = 2, const string& t = "Nouvel evenement", const string& desc = " ");

    /** @brief Constructeur de copie. Copie les valeurs d'un autre événement. */
    Event(const Event& other);

    /** @brief Opérateur d'affectation pour copier un événement. */
    Event& operator=(const Event& other);

    // Opérateurs relationnels utilisés pour le tri
    
    /** @brief Vérifie si cet événement survient strictement avant un autre (basé sur la date, puis l'heure, puis la priorité). */
    bool operator<(const Event& other) const;
    
    /** @brief Vérifie si cet événement survient strictement après un autre. */
    bool operator>(const Event& other) const;
    
    /** @brief Vérifie si deux événements sont parfaitement identiques. */
    bool operator==(const Event& other) const;

    // Getters
    Date getDate() const;          ///< @return La date de l'événement
    int getHeure() const;          ///< @return L'heure (0-23)
    int getMinute() const;         ///< @return La minute (0-59)
    int getPriorite() const;       ///< @return La priorité (1:Haute, 2:Moy, 3:Basse)
    string getTitre() const;       ///< @return Le titre
    string getDescription() const; ///< @return La description

    /** @brief Affiche proprement les données de cet événement sur la console */
    void afficher() const;
    
    /** @brief Destructeur standard */
    ~Event();
};