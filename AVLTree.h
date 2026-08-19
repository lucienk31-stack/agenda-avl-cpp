#pragma once
#include "Event.h"
#include <vector>

using namespace std;

/**
 * @struct AVLNode
 * @brief Nœud d'un Arbre Binaire de Recherche (AVL).
 */
struct AVLNode {
    Event event;    ///< L'événement stocké dans ce nœud
    AVLNode* left;  ///< Sous-arbre gauche (contenant les événements "plus petits")
    AVLNode* right; ///< Sous-arbre droit (contenant les événements "plus grands")
    int height;     ///< Hauteur du nœud (utilisé pour équilibrer l'arbre)

    /** @brief Construit un nœud à partir d'un événement donné */
    AVLNode(const Event& e);
    
    /** @brief Destructeur du nœud */
    ~AVLNode();
};

/**
 * @class AVLTree
 * @brief Structure de données de type Arbre AVL (Binaire de Recherche Auto-Equilibré).
 * Il permet une insertion, suppression et recherche extrêmement rapides en O(log N).
 */
class AVLTree {
    private:
    AVLNode* root; ///< Racine de l'arbre

    int getHeight(AVLNode* node) const;
    int getBalanceFactor(AVLNode* node) const;
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* insert(AVLNode* node, const Event& e);
    AVLNode* minValueNode(AVLNode* node);
    AVLNode* remove(AVLNode* node, const Event& e);
    void inorder(AVLNode* node) const;
    void destroy(AVLNode* node);

    public:
    /** @brief Initialise un arbre vide */
    AVLTree();
    
    /** @brief Détruit l'arbre complet récursivement et libère la mémoire */
    ~AVLTree();

    /**
     * @brief Insère un événement dans l'arbre tout en préservant son équilibrage.
     * @param e L'événement à ajouter.
     */
    void ajouter(const Event& e);

    /**
     * @brief Supprime un événement de l'arbre et le rééquilibre si nécessaire.
     * @param e L'événement à supprimer.
     */
    void supprimer(const Event& e);

    /**
     * @brief Recherche un événement par sa date complète et l'affiche s'il existe.
     * @param d Objet Date recherché.
     */
    void rechercherParDate(const Date& d) const;

    /**
     * @brief Recherche un événement par date et heure exacte dans l'arbre AVL en O(log n).
     * @param d La date recherchée.
     * @param heure L'heure recherchée.
     * @param minute La minute recherchée.
     * @return Pointeur vers l'événement trouvé ou nullptr si non trouvé.
     */
    Event* rechercherParDateHeure(const Date& d, int heure, int minute) const;

    /**
     * @brief Collecte tous les événements d'une date donnée via parcours optimisé.
     * @param d La date recherchée.
     * @return Vecteur contenant les événements trouvés.
     */
    vector<Event> collecterParDate(const Date& d) const;

    /**
     * @brief Trouve le prochain événement à venir après un événement de référence.
     * Utilise la propriété de l'arbre trié pour trouver efficacement le successeur en O(log n).
     * @param ref L'événement de référence (représentant "maintenant").
     * @return Pointeur vers le prochain événement ou nullptr s'il n'y en a pas.
     */
    Event* rechercherProchain(const Event& ref) const;

    /**
     * @brief Vérifie si un événement entre en conflit (même date/heure) avec un existant, en O(log n).
     * @param e L'événement à vérifier.
     * @return true s'il y a conflit.
     */
    bool existeConflict(const Event& e) const;

    /** @brief Affiche tous les événements de l'arbre dans l'ordre croissant (parcours infixe). */
    void afficherTous() const;

    /** @return true si l'arbre est vide, false sinon. */
    bool estVide() const;

    /**
     * @brief Convertit l'arbre en vecteur en utilisant un parcours infixe (trié).
     * @return Un std::vector contenant les événements dans l'ordre.
     */
    vector<Event> toVector() const;
};