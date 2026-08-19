#pragma once 
#include <vector>
#include "Event.h"
#include "LinkedList.h"
#include "AVLTree.h"

using namespace std;

/**
 * @class Agenda
 * @brief Classe principale gérant la liste des événements.
 * Elle utilise trois structures de données internes (Vecteur, Liste chaînée et Arbre AVL)
 * pour manipuler les données efficacement.
 */
class Agenda {
    private:
    vector<Event> eventsSorted; ///< Vecteur dynamique contenant les événements (maintenu trié)
    LinkedList eventsList;      ///< Liste doublement chaînée contenant les événements
    AVLTree eventsAVL;          ///< Arbre AVL (Binaire de Recherche Auto-Equilibré) contenant les événements

    // Helpers de saisie avec option retour au menu (retournent true si 'r' est tapé)
    bool lireDate(const string& prompt, string& dateStr);
    bool lireEntier(const string& prompt, int& valeur, int min, int max, const string& errMsg);
    bool lireChaine(const string& prompt, string& valeur);

    public:
    /** @brief Constructeur par défaut : charge automatiquement les événements sauvegardés */
    Agenda();
    
    /** @brief Destructeur : sauvegarde automatiquement les événements avant la fermeture */
    ~Agenda();

    /** @brief Demande à l'utilisateur les informations pour créer et ajouter un nouvel événement */
    void ajouterEvenement();
    
    /** @brief Permet de rechercher et supprimer un événement par sa date et son heure */
    void supprimerEvenement();
    
    /** @brief Permet de modifier un événement existant (À implémenter) */
    void modifierEvenement();
    
    /** @brief Demande une date pour afficher tous les événements prévus ce jour-là */
    void rechercherParDate();
    
    /** @brief Cherche les événements contenant un mot-clé précis dans leur titre ou description */
    void rechercherParMotCle();
    
    /** @brief Affiche la liste chronologique complète de tous les événements enregistrés */
    void afficherTous();
    
    /** @brief Alias pour rechercherParDate(), affiche les événements d'un jour spécifique */
    void afficherParJour();
    
    /** @brief Demande une date de début et affiche les événements des 7 jours suivants */
    void afficherParSemaine();
    
    /** @brief Affiche un calendrier visuel pour un mois donné et liste ses événements */
    void afficherParMois();

    /** @brief Calcule la date/heure actuelle et affiche dynamiquement le tout prochain événement */
    void afficherProchainEvenement() const;

    /** @brief Affiche des statistiques détaillées sur l'agenda (nombre d'événements, répartition par priorité, mois le plus chargé) */
    void afficherStatistiques() const;

    /** @brief Vérifie s'il existe un conflit horaire avec un événement déjà existant à la même date et heure */
    bool verifierConflits(const Event& e) const;

    /** @brief Exporte l'agenda dans un fichier texte lisible et bien formaté (agenda_export.txt) */
    void exporterAgenda() const;

    /** @brief Sauvegarde le contenu des événements dans le fichier text events.txt */
    void sauvegarderEvenements() const;
    
    /** @brief Charge les événements depuis le fichier events.txt à l'initialisation */
    void chargerEvenements();
};