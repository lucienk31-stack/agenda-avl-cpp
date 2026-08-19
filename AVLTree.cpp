
#include "AVLTree.h"
#include <iostream>
#include <algorithm>
#include <functional>

// Constructeur du nœud AVL, initialise avec l'événement fourni
AVLNode::AVLNode(const Event& e) 
    : event(e), left(nullptr), right(nullptr), height(1) {}

AVLNode::~AVLNode() {}

// Constructeur de l'arbre AVL : initialise la racine à vide
AVLTree::AVLTree() : root(nullptr) {}

// Destructeur de l'arbre AVL : libère proprement toute la mémoire utilisée
AVLTree::~AVLTree() {
    destroy(root);
}

// Récupère la hauteur d'un nœud spécifique (0 si le nœud est nul)
int AVLTree::getHeight(AVLNode* node) const {
    return node ? node->height : 0;
}

// Calcule le facteur de déséquilibre d'un nœud (hauteur_gauche - hauteur_droite)
int AVLTree::getBalanceFactor(AVLNode* node) const {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

// Effectue une rotation droite autour du nœud y pour rétablir l'équilibre de l'AVL
AVLNode* AVLTree::rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

// Effectue une rotation gauche autour du nœud x pour rétablir l'équilibre de l'AVL
AVLNode* AVLTree::rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

// Fonction récursive d'insertion qui place le nœud et rééquilibre l'arbre si nécessaire
AVLNode* AVLTree::insert(AVLNode* node, const Event& e) {
    if (!node) return new AVLNode(e);

    if (e < node->event)
        node->left = insert(node->left, e);
    else if (e > node->event)   // on autorise les événements à la même date/heure (multiset)
        node->right = insert(node->right, e);
    else
        return node; // événement déjà présent

    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));

    int balance = getBalanceFactor(node);

    // Rotations pour rééquilibrer
    if (balance > 1 && e < node->left->event)
        return rotateRight(node);
    if (balance < -1 && e > node->right->event)
        return rotateLeft(node);
    if (balance > 1 && e > node->left->event) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balance < -1 && e < node->right->event) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

// Point d'entrée public pour insérer un nouvel événement dans l'arbre
void AVLTree::ajouter(const Event& e) {
    root = insert(root, e);
}

// Fonction utilitaire pour trouver le nœud avec la valeur minimale dans un sous-arbre
AVLNode* AVLTree::minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current && current->left)
        current = current->left;
    return current;
}

// Fonction récursive de suppression d'un événement, avec rééquilibrage de l'arbre
AVLNode* AVLTree::remove(AVLNode* node, const Event& e) {
    if (!node) return node;

    if (e < node->event)
        node->left = remove(node->left, e);
    else if (e > node->event)
        node->right = remove(node->right, e);
    else {
        if (!node->left || !node->right) {
            AVLNode* temp = node->left ? node->left : node->right;
            delete node;
            return temp;
        }
        AVLNode* temp = minValueNode(node->right);
        node->event = temp->event;
        node->right = remove(node->right, temp->event);
    }

    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    int balance = getBalanceFactor(node);

    if (balance > 1 && getBalanceFactor(node->left) >= 0)
        return rotateRight(node);
    if (balance > 1 && getBalanceFactor(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (balance < -1 && getBalanceFactor(node->right) <= 0)
        return rotateLeft(node);
    if (balance < -1 && getBalanceFactor(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

// Point d'entrée public pour supprimer un événement de l'arbre
void AVLTree::supprimer(const Event& e) {
    root = remove(root, e);
}

// Parcourt l'arbre pour rechercher et afficher tous les événements tombant à une date précise
void AVLTree::rechercherParDate(const Date& d) const {
    bool trouve = false;
    std::cout << "\nÉvénements trouvés le " << d.toString() << " :\n";

    // Parcours inorder pour trouver tous les événements de cette date
    // (on pourrait optimiser avec une recherche plus précise, mais c'est suffisant ici)
    // Pour simplifier on fait un parcours complet (O(n)) pour l'instant
    // (on peut améliorer plus tard)
    std::function<void(AVLNode*)> searchDate = [&](AVLNode* node) {
        if (!node) return;
        searchDate(node->left);
        if (node->event.getDate() == d) {
            node->event.afficher();
            trouve = true;
        }
        searchDate(node->right);
    };
    searchDate(root);

    if (!trouve) std::cout << "Aucun événement trouvé à cette date.\n";
}

// Recherche un événement par date et heure exacte en O(log n)
// Exploite l'ordre de tri de l'AVL (date > heure > minute) pour descendre directement
Event* AVLTree::rechercherParDateHeure(const Date& d, int heure, int minute) const {
    // Créer un événement fictif pour la comparaison
    Event cible(d, heure, minute, 1, "", "");
    AVLNode* current = root;
    while (current) {
        if (current->event.getDate() == d && current->event.getHeure() == heure && current->event.getMinute() == minute) {
            return &(current->event);
        }
        if (cible < current->event)
            current = current->left;
        else
            current = current->right;
    }
    return nullptr;
}

// Collecte tous les événements d'une date donnée via un parcours élagué de l'arbre
// Optimisation : on élimine les sous-arbres qui ne peuvent pas contenir la date recherchée
vector<Event> AVLTree::collecterParDate(const Date& d) const {
    vector<Event> resultats;
    // Créer des bornes pour la date : début de journée et fin de journée
    Event debut(d, 0, 0, 3, "", "");
    Event fin(d, 23, 59, 1, "", "");

    std::function<void(AVLNode*)> collecter = [&](AVLNode* node) {
        if (!node) return;
        // Si le nœud est après le début de la journée, explorer le sous-arbre gauche
        if (!(node->event < debut))
            collecter(node->left);
        // Si le nœud est dans la journée recherchée, l'ajouter
        if (node->event.getDate() == d)
            resultats.push_back(node->event);
        // Si le nœud est avant la fin de la journée, explorer le sous-arbre droit
        if (!(fin < node->event))
            collecter(node->right);
    };
    collecter(root);
    return resultats;
}

// Trouve le prochain événement à venir après un événement de référence en O(log n)
// Descend l'arbre en gardant trace du meilleur candidat (successeur inorder)
Event* AVLTree::rechercherProchain(const Event& ref) const {
    AVLNode* current = root;
    AVLNode* successeur = nullptr;
    while (current) {
        if (current->event > ref) {
            successeur = current; // Candidat potentiel
            current = current->left; // Chercher un plus proche
        } else {
            current = current->right; // Trop petit, aller à droite
        }
    }
    return successeur ? &(successeur->event) : nullptr;
}

// Vérifie si un conflit horaire existe en O(log n) en utilisant la recherche par date/heure
bool AVLTree::existeConflict(const Event& e) const {
    return rechercherParDateHeure(e.getDate(), e.getHeure(), e.getMinute()) != nullptr;
}

// Affiche tous les événements de l'arbre dans l'ordre chronologique
void AVLTree::afficherTous() const {
    if (estVide()) {
        std::cout << "L'AVLTree est vide.\n";
        return;
    }
    std::cout << "\n=== Tous les événements (triés par AVL) ===\n";
    inorder(root);
}

// Parcours Infixe (Inorder Traversal) : visite les sous-arbres gauche, puis le nœud, puis le droit
void AVLTree::inorder(AVLNode* node) const {
    if (!node) return;
    inorder(node->left);
    node->event.afficher();
    inorder(node->right);
}

// Vérifie si l'arbre AVL est complètement vide
bool AVLTree::estVide() const {
    return root == nullptr;
}

// Détruit récursivement tous les nœuds de l'arbre pour libérer la mémoire
void AVLTree::destroy(AVLNode* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

// Convertit l'arbre complet en un vecteur d'événements trié chronologiquement
std::vector<Event> AVLTree::toVector() const {
    std::vector<Event> vec;
    std::function<void(AVLNode*)> collect = [&](AVLNode* node) {
        if (!node) return;
        collect(node->left);
        vec.push_back(node->event);
        collect(node->right);
    };
    collect(root);
    return vec;
}