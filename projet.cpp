#include "Agenda.h"
#include "Graphisme.h"
#include <iostream>
#include <limits>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <algorithm>
#include <conio.h>

using namespace std;
/**
 * @brief Nettoie l'écran de la console.
 * Utilise des commandes système spécifiques selon l'OS.
 */
void clearScreen(){
    #ifdef _WIN32
    system("cls"); // Commande Windows
    #else
    system("clear");
    #endif

    // Dessin de marguerites aux 4 coins
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(hConsole, &csbi)) {
        int cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        int rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

        // Code ANSI pur pour dessiner la marguerite (blanc et jaune)
        string l1 = "\033[97m  _(_)_ \033[0m";
        string l2 = "\033[97m (_)\033[93m@\033[97m(_)\033[0m";
        string l3 = "\033[97m   (_)\033[0m";

        auto drawAt = [&](int x, int y, const string& s) {
            if (x < 0 || y < 0 || x >= cols || y >= rows) return;
            COORD c = {(short)x, (short)y};
            SetConsoleCursorPosition(hConsole, c);
            cout << s;
        };

        // Coins Haut-Gauche et Haut-Droit
        drawAt(2, 1, l1); drawAt(2, 2, l2); drawAt(2, 3, l3);
        drawAt(cols - 10, 1, l1); drawAt(cols - 10, 2, l2); drawAt(cols - 10, 3, l3);

        // Coins Bas-Gauche et Bas-Droit
        drawAt(2, rows - 5, l1); drawAt(2, rows - 4, l2); drawAt(2, rows - 3, l3);
        drawAt(cols - 10, rows - 5, l1); drawAt(cols - 10, rows - 4, l2); drawAt(cols - 10, rows - 3, l3);

        // Réinitialisation de la position du curseur tout en haut
        // pour que l'affichage principal (titre, menu, etc) reprenne normalement
        COORD resetPos = {0, 0};
        SetConsoleCursorPosition(hConsole, resetPos);
    }
}
/**
 * @brief Centre automatiquement la fenêtre de la console de Windows au milieu de l'écran.
 * Fait appel à l'API Windows (user32) pour calculer la résolution de l'écran de l'utilisateur
 * et repositionner la fenêtre.
 */
void centrerConsole() {
    HWND console = GetConsoleWindow(); // Récupère l'identifiant de la fenêtre console
    RECT rect;
    GetWindowRect(console, &rect); // Récupère la position et taille actuelles

    // Résolution de l'écran principal
    int largeurEcran = GetSystemMetrics(SM_CXSCREEN);
    int hauteurEcran = GetSystemMetrics(SM_CYSCREEN);

    // Taille de la fenêtre console
    int largeurConsole = rect.right - rect.left;
    int hauteurConsole = rect.bottom - rect.top;

    // Calcul des coordonnées idéales pour le centrage
    int posX = (largeurEcran - largeurConsole) / 2;
    int posY = (hauteurEcran - hauteurConsole) / 2;

    // Déplace la fenêtre aux nouvelles coordonnées
    MoveWindow(console, posX, posY, largeurConsole, hauteurConsole, TRUE);
}

/**
 * @brief Point d'entrée principal de l'application Agenda.
 * Initialise l'interface, charge les événements et gère la boucle du menu global.
 */
int main(){
    centrerConsole();
    SetConsoleOutputCP(CP_UTF8); // Force la console Windows à supporter les accents via UTF-8

    // Écran de démarrage : titre avec dégradé de couleurs
    clearScreen();
    afficherTitre3D(getPadding(65));

    // Animation de chargement
    afficherChargement();

    // Chargement effectif des données de l'agenda
    Agenda agenda;
    
    // Affichage de la date et heure actuelles
    clearScreen();
    afficherTitre3D(getPadding(65));
    
    CONSOLE_SCREEN_BUFFER_INFO csbiTime;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbiTime);
    COORD timeCoord = csbiTime.dwCursorPosition;
    
    afficherDateHeure();

    // Affichage du prochain événement
    agenda.afficherProchainEvenement();
    cout << string(getPadding(40), ' ') << "\033[90m(Appuyez sur une touche pour accéder au menu...)\033[0m";
    
    while (!_kbhit()) {
        Sleep(200);
        CONSOLE_SCREEN_BUFFER_INFO csbiCurrent;
        GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbiCurrent);
        COORD currentCoord = csbiCurrent.dwCursorPosition;
        
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), timeCoord);
        afficherDateHeure();
        
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), currentCoord);
    }
    _getch();

    int choix;
    int selection = 1;

    do {
        bool choixFait = false;
        
        // Boucle d'affichage et de navigation dans le menu interactif
        while (!choixFait) {
            clearScreen();
            int padTitre = getPadding(65);
            int padMenu = getPadding(40);
            string spMenu(padMenu, ' ');

            afficherTitre3D(padTitre);
            cout << spMenu << "========================================\n";
            for (int i = 1; i <= 12; i++) {
                cout << spMenu;
                if (i == selection) {
                    cout << " > \033[7m "; // Mode inversé pour sélection
                } else {
                    cout << "   ";
                }
                
                switch (i) {
                    case 1:  cout << " 1. Ajouter un événement         "; break;
                    case 2:  cout << " 2. Supprimer un événement       "; break;
                    case 3:  cout << " 3. Modifier un événement        "; break;
                    case 4:  cout << " 4. Rechercher par date          "; break;
                    case 5:  cout << " 5. Rechercher par mot-clé       "; break;
                    case 6:  cout << " 6. Afficher tous les événements "; break;
                    case 7:  cout << " 7. Afficher par jour            "; break;
                    case 8:  cout << " 8. Afficher par semaine         "; break;
                    case 9:  cout << " 9. Afficher par mois            "; break;
                    case 10: cout << "10. Statistiques de l'agenda     "; break;
                    case 11: cout << "11. Exporter l'agenda            "; break;
                    case 12: cout << "12. Quitter (taper 0)            "; break;
                }
                
                if (i == selection) {
                    cout << " \033[0m\n"; // Fin du mode inversé
                } else {
                    cout << "\n";
                }
            }
            cout << spMenu << "========================================\n";
            cout << spMenu << "  Flèches Haut/Bas ou chiffres (1-9, 0).\n";
            cout << spMenu << "  Entrée pour valider.\n";
            
            // Attente non bloquante d'une touche tapée par l'utilisateur ou clic souris
            HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
            DWORD oldMode;
            GetConsoleMode(hStdin, &oldMode);
            // Activer la capture de la souris
            SetConsoleMode(hStdin, ENABLE_EXTENDED_FLAGS | ENABLE_WINDOW_INPUT | ENABLE_MOUSE_INPUT);

            bool eventHandled = false;
            INPUT_RECORD irInBuf;
            DWORD cNumRead;

            while (!eventHandled) {
                ReadConsoleInput(hStdin, &irInBuf, 1, &cNumRead);
                if (irInBuf.EventType == KEY_EVENT) {
                    if (irInBuf.Event.KeyEvent.bKeyDown) {
                        WORD vkCode = irInBuf.Event.KeyEvent.wVirtualKeyCode;
                        if (vkCode == VK_UP) {
                            selection--;
                            if (selection < 1) selection = 12;
                            eventHandled = true;
                        } else if (vkCode == VK_DOWN) {
                            selection++;
                            if (selection > 12) selection = 1;
                            eventHandled = true;
                        } else if (vkCode == VK_RETURN) {
                            choix = selection;
                            choixFait = true;
                            eventHandled = true;
                        } else if (vkCode >= '1' && vkCode <= '9') {
                            choix = vkCode - '0';
                            selection = choix;
                            choixFait = true;
                            eventHandled = true;
                        } else if (vkCode == '0' || vkCode == VK_NUMPAD0) {
                            choix = 12;
                            selection = choix;
                            choixFait = true;
                            eventHandled = true;
                        } else if (vkCode >= VK_NUMPAD1 && vkCode <= VK_NUMPAD9) {
                            choix = vkCode - VK_NUMPAD0;
                            selection = choix;
                            choixFait = true;
                            eventHandled = true;
                        }
                    }
                } else if (irInBuf.EventType == MOUSE_EVENT) {
                    // Clic gauche pur (clic ou double clic)
                    if (irInBuf.Event.MouseEvent.dwEventFlags == 0 || irInBuf.Event.MouseEvent.dwEventFlags == DOUBLE_CLICK) {
                        if (irInBuf.Event.MouseEvent.dwButtonState == FROM_LEFT_1ST_BUTTON_PRESSED) {
                            short y = irInBuf.Event.MouseEvent.dwMousePosition.Y;
                            // Les éléments du menu sont affichés des lignes 14 à 25
                            if (y >= 14 && y <= 25) {
                                selection = y - 13;
                                choix = selection;
                                choixFait = true;
                                eventHandled = true;
                            }
                        }
                    } 
                    // Survol de la souris (highlight de la cible)
                    else if (irInBuf.Event.MouseEvent.dwEventFlags == MOUSE_MOVED) {
                        short y = irInBuf.Event.MouseEvent.dwMousePosition.Y;
                        if (y >= 14 && y <= 25) {
                            int newSelection = y - 13;
                            if (selection != newSelection) {
                                selection = newSelection;
                                eventHandled = true; // Redessiner pour mettre à jour la sélection visuelle
                            }
                        }
                    }
                }
            }
            
            // Restaurer le mode console normal
            SetConsoleMode(hStdin, oldMode);
        }

        // Exécution de l'action selon l'option choisie
        switch(choix){
            case 1:
            agenda.ajouterEvenement();
            break;
            case 2:
            agenda.supprimerEvenement();
            break;
            case 3:
            agenda.modifierEvenement();
            break;
            case 4:
            agenda.rechercherParDate();
            break;
            case 5:
            agenda.rechercherParMotCle();
            break;
            case 6:
            agenda.afficherTous();
            break;
            case 7:
            agenda.afficherParJour();
            break;
            case 8:
            agenda.afficherParSemaine();
            break;
            case 9:
            agenda.afficherParMois();
            break;
            case 10:
            agenda.afficherStatistiques();
            break;
            case 11:
            agenda.exporterAgenda();
            break;
            case 12:
            cout<<"Merci d'avoir utilisé notre agenda\n";
            break;
            default:
            cout<<"Choix invalide.\n";
        }
        if (choix != 12){
            cout<<"\n";
            #ifdef _WIN32
            system("pause");
            #else
            cout<<"Appuyez sur Entree pour continuer...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
            #endif
        }
    }while (choix != 12);

    return 0;
}