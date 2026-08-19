#pragma once
#include "Event.h"
#include<vector>

using namespace std;

/**
 * @struct Node
 * @brief Maillon d'une liste doublement chaînée contenant un événement.
 */
struct Node {
    Event event;  ///< L'événement stocké dans ce maillon
    Node* prev;   ///< Pointeur vers le maillon précédent
    Node* next;   ///< Pointeur vers le maillon suivant

    /** @brief Construit un maillon à partir d'un événement donné */
    Node(const Event& e);
    
    /** @brief Destructeur du maillon */
    ~Node();
};

/**
 * @class LinkedList
 * @brief Structure de données de Liste Doublement Chaînée pour stocker des événements.
 */
class LinkedList {
    private:
    Node* head; ///< Pointeur vers le premier élément de la liste
    Node* tail; ///< Pointeur vers le dernier élément de la liste
    int size;   ///< Nombre d'éléments dans la liste

    public:
    /** @brief Initialise une liste vide */
    LinkedList();
    
    /** @brief Détruit la liste et libère la mémoire de tous les maillons */
    ~LinkedList();

    /**
     * @brief Ajoute un événement en fin de liste.
     * @param e L'événement à ajouter.
     */
    void ajouter(const Event& e);

    /**
     * @brief Supprime la première occurrence d'un événement donné de la liste.
     * @param e L'événement à supprimer.
     */
    void supprimer(const Event& e);

    /** @brief Affiche tous les événements de la liste dans l'ordre de la tête vers la queue. */
    void afficherTous() const;

    /**
     * @brief Recherche les événements contenant un mot-clé dans le titre ou la description.
     * Parcours séquentiel O(n) naturel pour la liste chaînée.
     * @param motCle Le mot-clé à rechercher.
     * @return Vecteur des événements correspondants.
     */
    vector<Event> rechercherParMotCle(const string& motCle) const;

    /** @return true si la liste est vide, false sinon. */
    bool estVide() const;

    /** @return Le nombre d'éléments actuellement dans la liste. */
    int getSize() const;

    /**
     * @brief Convertit la liste en vecteur.
     * @return Un std::vector contenant tous les événements dans l'ordre de la liste.
     */
    vector<Event> toVector() const;
};