# Gestion des Priorités et des Collisions

Ce document explique en détail la mécanique interne de la gestion des priorités et des collisions horaires au sein du projet Agenda.

## 1. Gestion des Priorités

Les priorités sont conçues pour attribuer un niveau d'importance (ou d'urgence) aux différents événements programmés.

### A. Représentation et Affichage
- **Format** : La priorité est stockée sous la forme d'un entier : `1` (Haute), `2` (Moyenne), `3` (Basse).
- **Signalétique Visuelle** : Lors de l'affichage d'un événement (console ou interface de "Prochain Événement"), un code couleur ANSI est employé pour distinguer les priorités d'un simple coup d'œil.
  - Priorité Haute : Rouge (`\033[31m`)
  - Priorité Moyenne : Jaune (`\033[33m`)
  - Priorité Basse : Vert (`\033[32m`)

### B. Impact sur le Tri (l'Opérateur de Comparaison)
La priorité n'est pas qu'un simple indicateur visuel, elle influence l'**organisation structurelle** des données. Lors du placement d'un événement dans l'arbre AVL ou dans le Vecteur trié (`eventsSorted`), l'opérateur `<` (infériorité stricte) s'en sert comme **critère de départage terminal**.

Si on ajoute deux événements à la *même date, même heure et même minute* (une collision), le système va confronter leur priorité. La priorité `1` étant mathématiquement inférieure à `2` dans le code, l'événement le plus critique ("Haute") viendra logiquement s'insérer **avant** l'événement moins urgent ("Moyenne" ou "Basse"). 

### C. Suivi Quantitatif (Statistiques)
Les priorités sont systématiquement tracées. Lors de l'appel à _« Statistiques de l'agenda »_, le système boucle sur tous les événements et génère des pourcentages globaux ("__Répartition par priorité__"). Cela permet à l'utilisateur de jauger instantanément la masse critique de sa planification.

---

## 2. Gestion des Collisions (Conflits Horaires)

Dans la vraie vie, une personne peut avoir plusieurs rappels ou activités chevauchantes au même instant. L'agenda implémente donc une gestion préventive (Alert) mais non coercitive (Multiset) vis-à-vis de ces conflits.

### A. Détection Proactive via l'Arbre AVL en O(log N)
L'arbre AVL permet de sonder des milliers d'événements quasi instantanément. 
À chaque appel de `ajouterEvenement()`, le système prépare l'événement puis interroge l'arbre binaire de recherche grâce à la méthode `existeConflict()`. 
Celle-ci appelle `rechercherParDateHeure()`, qui descend à la racine et compare temporellement l'objet avec ceux existants. 

### B. L'Avertissement Interaction Utilisateur
Si une occurrence avec le temps exact (Même Jour, Même Heure, Même Minute) est détectée :
1. Le processus d'écriture est mis en pause.
2. Un texte d'avertissement jaune apparaît : `⚠️ Un événement existe déjà à cette date et heure !`.
3. L'utilisateur a le choix soit d'annuler en pressant `n`, soit de forcer l'entrelacement en pressant `o`.

### C. Le Stockage Mutliple au sein des structures
Si la collision est validée par l'utilisateur (il souhaite les deux à la fois) :
- **Dans le Vector et LinkedList** : L'événement parallèle est tranquillement inséré les uns à côté des autres (trié chronologiquement pour le vecteur, simplement poussé dans la liste chaînée).
- **Dans l'Arbre AVL** : L'algorithme d'insertion de l'AVL a été rédigé avec une logique *Multiset*. Lorsqu'il constate une égalité avec un nœud, mais que les priorités ou titres permettent une déviation, l'AVL relègue le doublon temporel sur sa branche de droite (`node->right = insert(node->right, e);`).  
*Note : Si l'utilisateur crée un véritable clone (Même date, heure, minute ET même priorité vis-à-vis de l'AVL), l'arbre bloquera l'insertion pour l'empêcher de faire une boucle infinie de duplication, bien que l'événement soit ajouté dans l'interface et le calendrier.*
