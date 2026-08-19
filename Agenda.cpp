#include "Agenda.h"
#include "Graphisme.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <string>
#include <limits>
#include <fstream>
#include <ctime>
#include <map>

using namespace std;

/**
 *STRATÉGIE D'UTILISATION DES STRUCTURES
 * Chaque structure est utilisée pour les opérations où elle excelle :
 *   - AVL Tree     Recherche par date/heure O(log n), détection de conflits, prochain événement
 *   - Vector trié  Affichage séquentiel trié, export, statistiques (accès cache-friendly)
 *   - LinkedList   Recherche par mot-clé (parcours séquentiel O(n)), ajout rapide O(1)
 */

// Constructeur : initialise l'agenda en chargeant les événements existants
Agenda::Agenda(){
    chargerEvenements();
}

// Destructeur : sauvegarde automatiquement les événements avant la fermeture
Agenda::~Agenda(){
    sauvegarderEvenements();
}

// Helpers de saisie avec option retour au menu
// Chaque helper retourne true si l'utilisateur tape 'r' (retour au menu)

// Lit une date au format JJ/MM/AAAA avec validation. Retourne true si retour au menu.
bool Agenda::lireDate(const string& prompt, string& dateStr) {
    string pad(getPadding(40), ' ');
    do {
        cout << pad << prompt;
        cin >> dateStr;
        if (dateStr == "r" || dateStr == "R") return true;
        if (!Date::estValide(dateStr)) cout << pad << "Date invalide. Veuillez réessayer.\n";
    } while (!Date::estValide(dateStr));
    return false;
}

// Lit un entier dans [min, max] avec validation. Retourne true si retour au menu.
bool Agenda::lireEntier(const string& prompt, int& valeur, int min, int max, const string& errMsg) {
    string pad(getPadding(40), ' ');
    string input;
    do {
        cout << pad << prompt;
        cin >> input;
        if (input == "r" || input == "R") return true;
        try { valeur = stoi(input); } catch (...) { valeur = min - 1; }
        if (valeur < min || valeur > max) {
            cout << pad << errMsg << "\n";
            valeur = min - 1;
        }
    } while (valeur < min || valeur > max);
    return false;
}

// Lit une chaîne via getline. Retourne true si retour au menu.e
bool Agenda::lireChaine(const string& prompt, string& valeur) {
    string pad(getPadding(40), ' ');
    cout << pad << prompt;
    getline(cin, valeur);
    return (valeur == "r" || valeur == "R");
}

// Ajoute un nouvel événement à l'agenda (saisie interactive des informations)
void Agenda::ajouterEvenement(){
    string dateStr;
    int heure, minute, priorite;
    string titre, description;
    string pad(getPadding(40), ' ');

    cout << pad << "Ajout d'un nouvel événement \n";
    cout << pad << "\033[90m(Tapez 'r' à tout moment pour revenir au menu)\033[0m\n";

    if (lireDate("Date (JJ/MM/AAAA) : ", dateStr)) return;
    if (lireEntier("Heure (0-23): ", heure, 0, 23, "Heure invalide.")) return;
    if (lireEntier("Minutes (0-59): ", minute, 0, 59, "Minutes invalides.")) return;
    if (lireEntier("Priorité (1: Haute, 2: Moyenne, 3: Basse): ", priorite, 1, 3, "Priorité invalide.")) return;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (lireChaine("Titre: ", titre)) return;
    if (lireChaine("Description: ", description)) return;

    Date d(dateStr);
    Event e(d, heure, minute, priorite, titre, description);

    // [AVL O(log n)] Vérification des conflits horaires via l'arbre AVL
    if (eventsAVL.existeConflict(e)) {
        cout << pad << "\033[33m\u26A0 Un événement existe déjà à cette date et heure !\033[0m\n";
        cout << pad << "Voulez-vous quand même ajouter ? (o/n) : ";
        char rep;
        cin >> rep;
        if (rep != 'o' && rep != 'O') {
            cout << pad << "Ajout annulé.\n";
            return;
        }
    }

    // [Vector O(n)] Insertion triée par dichotomie pour maintenir l'ordre
    auto it = lower_bound(eventsSorted.begin(), eventsSorted.end(), e);
    eventsSorted.insert(it, e);
    
    // [LinkedList O(1)] Ajout rapide en queue de liste
    eventsList.ajouter(e);

    // [AVL O(log n)] Insertion équilibrée dans l'arbre
    eventsAVL.ajouter(e);
    sauvegarderEvenements();
    cout << pad << "Événement ajouté avec succès ! \n";
}

// Demande une date et un titre pour rechercher un événement et le supprimer
void Agenda::supprimerEvenement(){
    string dateStr;
    string titre;
    string pad(getPadding(40), ' ');

    cout << pad << "\n Suppression d'un événement\n";
    cout << pad << "\033[90m(Tapez 'r' à tout moment pour revenir au menu)\033[0m\n";

    if (lireDate("Date de l'evenement (JJ/MM/AAAA) : ", dateStr)) return;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (lireChaine("Titre de l'evenement : ", titre)) return;

    Date d(dateStr);
    
    // Recherche par date puis par titre
    vector<Event> resultats = eventsAVL.collecterParDate(d);
    bool trouve = false;
    
    for (const auto& ev : resultats) {
        if (ev.getTitre() == titre) {
            trouve = true;
            // Suppression dans les 3 structures
            eventsAVL.supprimer(ev);           // [AVL O(log n)]
            eventsList.supprimer(ev);           // [LinkedList O(n)]
            // [Vector O(n)] Suppression dans le vecteur trié
            auto it = std::find_if(eventsSorted.begin(), eventsSorted.end(), [&](const Event& e_in_vec) {
                return e_in_vec == ev;
            });
            if (it != eventsSorted.end()) eventsSorted.erase(it);
            
            sauvegarderEvenements();
            cout << pad << "Événement supprimé avec succès ! \n";
            break;
        }
    }
    
    if (!trouve) {
        cout << pad << "Aucun événement trouvé à cette date avec ce titre. \n";
    }
}

// Modifie un événement existant : l'utilisateur choisit l'événement par sa date/titre puis entre les nouvelles informations
void Agenda::modifierEvenement(){
    string dateStr;
    string titreRecherche;
    string pad(getPadding(40), ' ');

    cout << pad << "\n Modification d'un événement\n";
    cout << pad << "\033[90m(Tapez 'r' à tout moment pour revenir au menu)\033[0m\n";

    if (lireDate("Date de l'evenement (JJ/MM/AAAA) : ", dateStr)) return;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (lireChaine("Titre de l'evenement : ", titreRecherche)) return;

    Date d(dateStr);
    
    // Recherche par date puis par titre
    vector<Event> resultats = eventsAVL.collecterParDate(d);
    Event* trouve = nullptr;
    Event ancienCpy;
    
    for (const auto& ev : resultats) {
        if (ev.getTitre() == titreRecherche) {
            ancienCpy = ev;
            trouve = &ancienCpy;
            break;
        }
    }

    if (trouve) {
        Event ancien = *trouve;
        // Suppression de l'ancien dans les 3 structures
        eventsAVL.supprimer(ancien);              // [AVL O(log n)]
        eventsList.supprimer(ancien);              // [LinkedList O(n)]
        auto it = std::find_if(eventsSorted.begin(), eventsSorted.end(), [&](const Event& ev) {
            return ev == ancien;
        });
        if (it != eventsSorted.end()) eventsSorted.erase(it);  // [Vector O(n)]
        
        cout << pad << "\n Événement trouvé. Entrez les nouvelles informations :\n";
        
        int n_heure, n_minute, n_priorite;
        string n_titre, n_description, n_dateStr;
        bool annule = false;

        if (lireDate("Nouvelle date (JJ/MM/AAAA) : ", n_dateStr)) annule = true;
        if (!annule && lireEntier("Nouvelle heure (0-23): ", n_heure, 0, 23, "Heure invalide.")) annule = true;
        if (!annule && lireEntier("Nouvelles minutes (0-59): ", n_minute, 0, 59, "Minutes invalides.")) annule = true;
        if (!annule && lireEntier("Nouvelle priorité (1: Haute, 2: Moyenne, 3: Basse): ", n_priorite, 1, 3, "Priorité invalide.")) annule = true;

        if (!annule) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (lireChaine("Nouveau titre: ", n_titre)) annule = true;
        }
        if (!annule && lireChaine("Nouvelle description: ", n_description)) annule = true;

        if (annule) {
            // Réinsertion de l'ancien événement si annulation pour éviter la perte de données
            auto it2 = lower_bound(eventsSorted.begin(), eventsSorted.end(), ancien);
            eventsSorted.insert(it2, ancien);
            eventsList.ajouter(ancien);
            eventsAVL.ajouter(ancien);
            cout << pad << "Modification annulée.\n";
            return;
        }

        Date nd(n_dateStr);
        Event e(nd, n_heure, n_minute, n_priorite, n_titre, n_description);

        // Réinsertion dans les 3 structures
        auto it2 = lower_bound(eventsSorted.begin(), eventsSorted.end(), e);
        eventsSorted.insert(it2, e);              // [Vector O(n)] insertion triée
        eventsList.ajouter(e);                    // [LinkedList O(1)] ajout en queue
        eventsAVL.ajouter(e);                     // [AVL O(log n)] insertion équilibrée
        sauvegarderEvenements();

        cout << pad << "Événement modifié avec succès ! \n";
    } else {
        cout << pad << "Aucun événement trouvé à cette date avec ce titre. \n";
    }
}

// [AVL O(log n + k)] Recherche par date via l'arbre AVL avec élagage de sous-arbres
// k = nombre d'événements trouvés. Plus efficace que le parcours linéaire O(n) du vecteur
void Agenda::rechercherParDate(){
    string dateStr;
    string pad(getPadding(40), ' ');
    cout << pad << "\n Recherche par date \n";
    cout << pad << "\033[90m(Tapez 'r' pour revenir au menu)\033[0m\n";

    if (lireDate("Date a rechercher (JJ/MM/AAAA): ", dateStr)) return;

    Date d(dateStr);
    // Utilisation de l'AVL pour collecter les événements de la date (parcours élagué)
    vector<Event> resultats = eventsAVL.collecterParDate(d);

    cout << pad << "\n Événements trouvés le " << d.toString() << " :\n";
    if (resultats.empty()) {
        cout << pad << "Aucun événement ce jour-là. \n";
    } else {
        for (const auto& e : resultats) {
            e.afficher();
        }
    }
}

// [LinkedList O(n)] Recherche par mot-clé via la liste chaînée
// Le parcours séquentiel de la liste chaînée est naturel pour cette opération
// qui nécessite de visiter chaque élément (pas de tri applicable sur les mots-clés)
void Agenda::rechercherParMotCle(){
    string motCle;
    string pad(getPadding(40), ' ');
    cout << pad << "Recherche par mot-clé \n";
    cout << pad << "\033[90m(Tapez 'r' pour revenir au menu)\033[0m\n";
    cin.ignore();
    if (lireChaine("Entrez le mot-cle: ", motCle)) return;

    // Délégation à la LinkedList pour le parcours séquentiel
    vector<Event> resultats = eventsList.rechercherParMotCle(motCle);

    if (resultats.empty()) {
        cout << pad << "Aucun événement trouvé avec ce mot-clé. \n";
    } else {
        for (const auto& e : resultats) {
            e.afficher();
        }
    }
}

// [Vector O(n)] Affichage séquentiel trié — le vecteur est idéal grâce à
// son accès mémoire contigu (cache-friendly) et son tri déjà maintenu
void Agenda:: afficherTous(){
    if (eventsSorted.empty()){
        cout << string(getPadding(40), ' ') << "\n L'agenda est vide. \n";
        return;
    }

    cout << string(getPadding(40), ' ') << "\n Tous les événements (triés par date) \n";
    for(const auto& e : eventsSorted){
        e.afficher();
    }
}

// Affiche les événements du jour sélectionné (utilise en interne la recherche par date)
void Agenda::afficherParJour(){
    rechercherParDate();
}

// Affiche tous les événements des 7 jours à partir d'une date de début
void Agenda::afficherParSemaine(){
    string pad(getPadding(40), ' ');
    string dateStr;

    cout << pad << "\033[90m(Tapez 'r' pour revenir au menu)\033[0m\n";
    if (lireDate("Date de début de semaine (JJ/MM/AAAA) : ", dateStr)) return;
    
    Date debut(dateStr);
    
    // Fonction lambda locale pour convertir une date en nombre de jours (pour l'intervalle de 7 jours)
    auto dateToDays = [](const Date& d) {
        int j = d.getJour(), m = d.getMois(), a = d.getAnnee();
        if (m < 3) { a--; m += 12; }
        return 365*a + a/4 - a/100 + a/400 + (153*m - 457)/5 + j - 306;
    };
    
    int debutDays = dateToDays(debut);
    int finDays = debutDays + 6;

    bool trouve = false;
    cout << pad << "\n Événements de la semaine du " << debut.toString() << " :\n";
    for (const auto& e : eventsSorted){
        int eDays = dateToDays(e.getDate());
        if (eDays >= debutDays && eDays <= finDays){
            e.afficher();
            trouve = true;
        }
    }
    if (!trouve) cout << pad << "Aucun événement cette semaine-là. \n";
}

// Affiche le calendrier d'un mois précis sous forme de grille et liste les événements de ce mois
void Agenda::afficherParMois(){
    string pad(getPadding(40), ' ');
    int m, a;

    cout << pad << "\033[90m(Tapez 'r' pour revenir au menu)\033[0m\n";
    if (lireEntier("Mois (1-12) : ", m, 1, 12, "Mois invalide. Veuillez entrer un nombre entre 1 et 12.")) return;
    if (lireEntier("Année (ex: 2026) : ", a, 1, 9999, "Année invalide.")) return;

    auto aUnEvenement = [&](int j) {
        for (const auto& e : eventsSorted) {
            if (e.getDate().getJour() == j && e.getDate().getMois() == m && e.getDate().getAnnee() == a) {
                return true;
            }
        }
        return false;
    };

    // Algorithme de Sakamoto pour trouver le jour de la semaine
    static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    int y = a - (m < 3);
    int startDay = (y + y/4 - y/100 + y/400 + t[m-1] + 1) % 7;
    startDay = (startDay + 6) % 7; // Conversion Lundi = 0, Mardi = 1, ..., Dimanche = 6

    int dMois = 31;
    if (m == 2) dMois = ((a % 4 == 0 && a % 100 != 0) || (a % 400 == 0)) ? 29 : 28;
    else if (m == 4 || m == 6 || m == 9 || m == 11) dMois = 30;

    cout << "\n" << pad << "=== Calendrier " << (m<10?"0":"") << m << "/" << a << " ===\n";
    cout << pad << " Lu  Ma  Me  Je  Ve  Sa  Di\n";
    cout << pad;
    
    for (int i = 0; i < startDay; i++) {
        cout << "    ";
    }

    for (int j = 1; j <= dMois; j++) {
        if (aUnEvenement(j)) {
            // Afficher en bleu pour signaler un événement
            cout << "\033[94m" << setw(3) << setfill(' ') << j << "\033[0m ";
        } else {
            cout << setw(3) << setfill(' ') << j << " ";
        }
        
        if ((j + startDay) % 7 == 0) { // Fin de ligne au Dimanche
            cout << "\n" << pad;
        }
    }
    cout << "\n\n";

    bool trouve = false;
    cout << pad << "--- Liste des événements ---\n";
    for (const auto& e : eventsSorted){
        if (e.getDate().getMois() == m && e.getDate().getAnnee() == a ){
            e.afficher();
            cout << "\n";
            trouve = true;
        }
    }
    if (!trouve) cout << pad << "Aucun événement ce mois-ci. \n";
}

// [AVL O(log n)] Recherche du prochain événement via l'arbre AVL
// L'AVL permet de trouver le successeur d'un nœud en O(log n) — bien plus efficace
// que le lower_bound O(log n) du vecteur, et surtout justifie l'utilisation de l'AVL
void Agenda::afficherProchainEvenement() const {
    time_t rawtime;
    struct tm * timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);

    int systAnnee = timeinfo->tm_year + 1900;
    int systMois = timeinfo->tm_mon + 1;
    int systJour = timeinfo->tm_mday;
    int systHeure = timeinfo->tm_hour;
    int systMinute = timeinfo->tm_min;

    Date dSys(systJour, systMois, systAnnee);
    Event eventSys(dSys, systHeure, systMinute, 3, "", ""); // Événement fictif représentant "maintenant"

    // Recherche du successeur dans l'AVL en O(log n)
    Event* prochain = eventsAVL.rechercherProchain(eventSys);
    string pad(getPadding(40), ' ');
    
    if (prochain) {
        cout << "\n\033[96m" << pad << "╔════════════════════════════════════════╗\033[0m\n";
        cout << "\033[96m" << pad << "║       PROCHAIN EVENEMENT               ║\033[0m\n";
        cout << "\033[96m" << pad << "╚════════════════════════════════════════╝\033[0m\n\n";
        prochain->afficher();
        cout << "\n";
    } else {
        cout << "\n\033[96m" << pad << "=== Aucun événement à venir ! ===\033[0m\n\n";
    }
}

// Sauvegarde les événements en cours dans un fichier texte pour les rendre persistants après fermeture

// [AVL O(log n)] Vérifie si un conflit existe en déléguant à l'arbre AVL
// Remplacement du parcours linéaire O(n) par une recherche arborescente O(log n)
bool Agenda::verifierConflits(const Event& e) const {
    return eventsAVL.existeConflict(e);
}

// Affiche un tableau récapitulatif des statistiques de l'agenda
void Agenda::afficherStatistiques() const {
    string pad(getPadding(40), ' ');

    cout << "\n" << pad << "\033[96m╔════════════════════════════════════════╗\033[0m\n";
    cout << pad << "\033[96m║     STATISTIQUES DE L'AGENDA          ║\033[0m\n";
    cout << pad << "\033[96m╚════════════════════════════════════════╝\033[0m\n\n";

    int total = eventsSorted.size();
    cout << pad << "Nombre total d'événements : \033[1m" << total << "\033[0m\n\n";

    if (total == 0) {
        cout << pad << "L'agenda est vide, aucune statistique à afficher.\n";
        return;
    }

    // Compteur par priorité
    int haute = 0, moyenne = 0, basse = 0;
    for (const auto& e : eventsSorted) {
        if (e.getPriorite() == 1) haute++;
        else if (e.getPriorite() == 2) moyenne++;
        else basse++;
    }

    cout << pad << "--- Répartition par priorité ---\n";
    cout << pad << "  \033[31m\u2588 Haute   : " << haute   << " (" << (haute*100/total)   << "%)\033[0m\n";
    cout << pad << "  \033[33m\u2588 Moyenne : " << moyenne << " (" << (moyenne*100/total) << "%)\033[0m\n";
    cout << pad << "  \033[32m\u2588 Basse   : " << basse   << " (" << (basse*100/total)   << "%)\033[0m\n\n";

    // Noms des mois en français
    const string nomsMois[] = {"", "Janvier", "Février", "Mars", "Avril", "Mai", "Juin",
                               "Juillet", "Août", "Septembre", "Octobre", "Novembre", "Décembre"};

    // Compteur par mois (clé = annee*100+mois pour regrouper)
    map<int, int> parMois;
    for (const auto& e : eventsSorted) {
        int cle = e.getDate().getAnnee() * 100 + e.getDate().getMois();
        parMois[cle]++;
    }

    // Trouver le mois le plus chargé
    int maxCle = 0, maxCount = 0;
    for (const auto& p : parMois) {
        if (p.second > maxCount) {
            maxCount = p.second;
            maxCle = p.first;
        }
    }

    cout << pad << "--- Répartition par mois ---\n";
    for (const auto& p : parMois) {
        int annee = p.first / 100;
        int mois = p.first % 100;
        cout << pad << "  " << nomsMois[mois] << " " << annee << " : " << p.second << " événement(s)";
        if (p.first == maxCle) cout << " \033[93m\u2605 (le plus chargé)\033[0m";
        cout << "\n";
    }

    // Date de l'événement le plus proche et le plus lointain
    cout << "\n" << pad << "Premier événement : " << eventsSorted.front().getDate().toString() << "\n";
    cout << pad << "Dernier événement : " << eventsSorted.back().getDate().toString() << "\n";
}

// Exporte l'agenda dans un fichier texte lisible et bien formaté (agenda_export.txt)
void Agenda::exporterAgenda() const {
    string pad(getPadding(40), ' ');

    ofstream ofs("agenda_export.txt");
    if (!ofs) {
        cout << pad << "Erreur lors de la création du fichier d'export.\n";
        return;
    }

    // Noms des mois
    const string nomsMois[] = {"", "Janvier", "Février", "Mars", "Avril", "Mai", "Juin",
                               "Juillet", "Août", "Septembre", "Octobre", "Novembre", "Décembre"};

    // En-tête du fichier
    ofs << "========================================\n";
    ofs << "       AGENDA PERSONNEL - EXPORT        \n";
    ofs << "========================================\n";
    
    // Date d'export
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);
    ofs << "  Exporté le : " << setfill('0') << setw(2) << t->tm_mday << "/"
        << setw(2) << (t->tm_mon+1) << "/" << (t->tm_year+1900)
        << " a " << setw(2) << t->tm_hour << ":" << setw(2) << t->tm_min << "\n";
    ofs << "  Nombre total d'événements : " << eventsSorted.size() << "\n";
    ofs << "========================================\n\n";

    if (eventsSorted.empty()) {
        ofs << "  (Aucun événement enregistré)\n";
    } else {
        int num = 1;
        for (const auto& e : eventsSorted) {
            string strPrio = (e.getPriorite() == 1) ? "HAUTE" : (e.getPriorite() == 2) ? "MOYENNE" : "BASSE";
            ofs << "----------------------------------------\n";
            ofs << "  Evenement #" << num++ << "\n";
            ofs << "  Date       : " << e.getDate().toString() << "\n";
            ofs << "  Heure      : " << (e.getHeure() < 10 ? "0" : "") << e.getHeure()
                << ":" << (e.getMinute() < 10 ? "0" : "") << e.getMinute() << "\n";
            ofs << "  Priorite   : " << strPrio << "\n";
            ofs << "  Titre      : " << e.getTitre() << "\n";
            ofs << "  Description: " << e.getDescription() << "\n";
        }
        ofs << "----------------------------------------\n";
    }

    ofs << "\n========================================\n";
    ofs << "            FIN DE L'EXPORT             \n";
    ofs << "========================================\n";
    ofs.close();

    cout << pad << "\033[92m\u2713 Agenda exporté avec succès dans 'agenda_export.txt' !\033[0m\n";
}
void Agenda::sauvegarderEvenements() const {
    ofstream ofs("events.txt");
    if (!ofs) return;
    for (const auto& e : eventsSorted) {
        ofs << e.getDate().toString() << "\n";
        ofs << e.getHeure() << "\n";
        ofs << e.getMinute() << "\n";
        ofs << e.getPriorite() << "\n";
        ofs << e.getTitre() << "\n";
        ofs << e.getDescription() << "\n";
    }
    ofs.close();
}

// Restaure la liste des événements enregistrés depuis le fichier texte lors du démarrage de l'app
void Agenda::chargerEvenements() {
    ifstream ifs("events.txt");
    if (!ifs) return;
    string dateStr, titre, description;
    int heure, minute, priorite;

    while (ifs >> dateStr >> heure >> minute >> priorite) {
        ifs.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(ifs, titre);
        getline(ifs, description);

        Date d(dateStr);
        Event e(d, heure, minute, priorite, titre, description);

        eventsSorted.push_back(e);
        eventsList.ajouter(e);
        eventsAVL.ajouter(e);
    }
    ifs.close();
}
