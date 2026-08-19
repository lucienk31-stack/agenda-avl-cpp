#include "Graphisme.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <algorithm>

using namespace std;

/**
 * @brief Calcule l'espacement (padding) nécessaire à gauche pour centrer horizontalement un élément.
 * 
 * Cette fonction utilise l'API de la console Windows pour lire dynamiquement
 * la taille actuelle de la fenêtre et déterminer combien d'espaces vides
 * doivent précéder un texte de largeur connue pour qu'il apparaisse au milieu.
 * 
 * @param contentWidth La largeur en nombre de caractères du texte/dessin à centrer
 * @return Le nombre d'espaces à insérer avant le contenu (0 en cas d'erreur API)
 */
int getPadding(int contentWidth) {
    // Structure Windows destinée à recevoir les informations sur la fenêtre
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    
    // On interroge la console (Sortie Standard) pour récupérer ses dimensions actuelles
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        // Calcul du nombre de colonnes visibles (largeur totale de la fenêtre)
        int columns = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        
        // Le padding est la moitié de l'espace restant (EspaceRestant / 2)
        // La fonction "max" assure qu'on ne retourne jamais un espacement négatif
        return std::max(0, (columns - contentWidth) / 2);
    }
    
    // Si l'API échoue, on retourne 0 espace par sécurité
    return 0;
}

/**
 * @brief Affiche le titre ASCII Art avec un dégradé de couleurs (cyan → bleu → violet).
 * Utilise les codes ANSI 256 couleurs pour créer un effet visuel progressif.
 * @param paddingLeft Nombre d'espaces à insérer avant chaque ligne
 */
void afficherTitre3D(int paddingLeft) {
    string p(paddingLeft, ' ');
    const char* reset = "\033[0m";

    // Tableaux de lignes du titre et couleurs associées pour le dégradé
    // Dégradé : Cyan clair → Bleu → Bleu profond → Violet
    const char* couleurs[] = {
        "\033[38;5;51m",   // Cyan vif
        "\033[38;5;45m",   // Cyan
        "\033[38;5;39m",   // Bleu cyan
        "\033[38;5;33m",   // Bleu clair
        "\033[38;5;27m",   // Bleu
        "\033[38;5;33m",   // Bleu clair (transition)
        "\033[38;5;63m",   // Bleu-violet
        "\033[38;5;99m",   // Violet clair
        "\033[38;5;135m",  // Violet
        "\033[38;5;171m",  // Violet vif
        "\033[38;5;207m"   // Magenta
    };

    const char* lignes[] = {
        "    ___    _________________   ______  ___",
        "   /   |  / ____/ ____/ | \\ | / / __ \\/   |",
        "  / /| | / / __/ __/ /  |\\| |/ / / / / /| |",
        " / ___ |/ /_/ / /___/ /|  / / / /_/ / ___ |",
        "/_/  |_|\\____/_____/_/ |_/_/ /_____/_/  |_|",
        "                                           ",
        "    ____  __________  _____ ____  _   ___   __  ________ ",
        "   / __ \\/ ____/ __ \\/ ___// __ \\/ | / / | / / / ____/ / ",
        "  / /_/ / __/ / /_/ /\\__ \\/ / / /  |/ /  |/ / / __/ / /  ",
        " / ____/ /___/ _, _/___/ / /_/ / /|  / /|  / / /___/ /___",
        "/_/   /_____/_/ |_|/____/\\____/_/ |_/_/ |_/ /_____/_____/"
    };

    cout << '\n';
    for (int i = 0; i < 11; i++) {
        cout << couleurs[i] << p << lignes[i] << reset << '\n';
    }
    cout << '\n';
}

/**
 * @brief Affiche une barre de chargement animée au démarrage.
 * Utilise les caractères bloc (█) et vide (░) pour simuler une progression.
 */
void afficherChargement() {
    string pad(getPadding(50), ' ');
    int largeurBarre = 40;

    cout << "\n" << pad << "\033[96mChargement de l'agenda...\033[0m\n\n";

    for (int i = 0; i <= largeurBarre; i++) {
        cout << "\r" << pad << "\033[96m[";

        // Partie remplie
        for (int j = 0; j < i; j++) cout << "\xE2\x96\x88"; // █ en UTF-8
        // Partie vide
        for (int j = i; j < largeurBarre; j++) cout << "\xE2\x96\x91"; // ░ en UTF-8

        int pourcent = (i * 100) / largeurBarre;
        cout << "] " << setw(3) << pourcent << "%\033[0m";
        cout.flush();

        Sleep(30); // Pause de 30ms entre chaque étape pour l'animation
    }
    cout << "\n\n";
}

/**
 * @brief Affiche la date et l'heure actuelles dans un encadré stylisé.
 * Utilise les noms des jours et mois en français.
 */
void afficherDateHeure() {
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);

    // Noms des jours et mois en français
    const char* jours[] = {"Dimanche", "Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi", "Samedi"};
    const char* mois[]  = {"", "Janvier", "Fevrier", "Mars", "Avril", "Mai", "Juin",
                           "Juillet", "Aout", "Septembre", "Octobre", "Novembre", "Decembre"};

    string pad(getPadding(44), ' ');

    cout << "\033[93m" << pad << "\xE2\x95\x94";
    for(int i=0; i<42; i++) cout << "\xE2\x95\x90";
    cout << "\xE2\x95\x97\033[0m\n";

    // Ligne avec le jour de la semaine et la date
    cout << "\033[93m" << pad << "\xE2\x95\x91\033[0m  \033[1;97m"
         << jours[t->tm_wday] << " "
         << setfill('0') << setw(2) << t->tm_mday << " "
         << mois[t->tm_mon + 1] << " "
         << (t->tm_year + 1900);
    // Remplir l'espace restant jusqu'à la bordure droite
    int dateLen = string(jours[t->tm_wday]).length() + 1 + 2 + 1 + string(mois[t->tm_mon+1]).length() + 1 + 4;
    for (int i = dateLen; i < 40; i++) cout << " ";
    cout << "\033[93m\xE2\x95\x91\033[0m\n";

    // Ligne avec l'heure en grand
    cout << "\033[93m" << pad << "\xE2\x95\x91\033[0m               \033[1;96m"
         << setfill('0') << setw(2) << t->tm_hour << " : "
         << setw(2) << t->tm_min << " : "
         << setw(2) << t->tm_sec
         << "               \033[93m\xE2\x95\x91\033[0m\n";

    cout << "\033[93m" << pad << "\xE2\x95\x9A";
    for(int i=0; i<42; i++) cout << "\xE2\x95\x90";
    cout << "\xE2\x95\x9D\033[0m\n\n";
}
