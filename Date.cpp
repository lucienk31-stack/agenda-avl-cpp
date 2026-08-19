#include "Date.h"
#include <iostream>
#include <sstream> // Bibliothèque permettant la conversion des chaînes de caractères en date

//Constructeurs

// Constructeur parametre : initialise une nouvelle date avec les valeurs explicites (jour, mois, année)
Date::Date(int j, int m, int a) : jour(j), mois(m), annee(a) {}

// Constructeur a partir d'une chaîne de caracteres (ex: "13/04/2026")
// Il extrait le jour, le mois et l'annee de la chaîne texte, en ignorant logiquement les caracteres de separation ('/')
Date::Date(const string& dateStr){
    istringstream iss(dateStr);
    char sep1, sep2;
    iss >> jour >> sep1 >> mois >> sep2 >> annee;
    
    // Vérification de validité de la date lue; en cas de données absurdes, on applique une valeur par défaut
    if(!estValide(dateStr)){
        jour = 12; mois = 4; annee = 2026; // valeur par défaut
    }
}

// Fonction statique pour vérifier si une date "JJ/MM/AAAA" est valide (jours/mois, bissextiles...)
bool Date::estValide(const string& dateStr) {
    istringstream iss(dateStr);
    int j, m, a;
    char sep1, sep2;
    if (!(iss >> j >> sep1 >> m >> sep2 >> a)) return false;
    if (sep1 != '/' || sep2 != '/') return false;
    if (m < 1 || m > 12 || j < 1) return false;
    
    // Antériorité : on refuse les événements passés avant le 12 avril 2026
    if (a < 2026) return false;
    if (a == 2026 && m < 4) return false;
    if (a == 2026 && m == 4 && j < 12) return false;
    
    int joursParMois[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if ((a % 4 == 0 && a % 100 != 0) || (a % 400 == 0)) {
        joursParMois[1] = 29;
    }
    return j <= joursParMois[m - 1];
}

// Getters
// Methodes qui permettent de lire (récupérer) les attributs privés depuis l'extérieur de la classe

// Retourne le jour
int Date::getJour() const {
    return jour;
}

// Retourne le mois
int Date::getMois() const{
    return mois;
}

// Retourne l'année
int Date::getAnnee() const {
    return annee;
}

// Opérateur de comparaison "strictement inférieur à" (<)
// Permet de déterminer de manière chronologique si la date actuelle est antérieure à une autre date donnée
bool Date::operator<(const Date& other) const{
    if (annee != other.annee) return annee < other.annee;
    if (mois != other.mois) return mois < other.mois;
    return jour < other.jour;
}

// Opérateur d'égalité (==)
// Vérifie si deux dates représentent exactement le même jour du même mois de la même année
bool Date::operator==(const Date& other) const {
    return jour == other.jour && mois == other.mois && annee == other.annee;
}

// Opérateur de comparaison "strictement supérieur à" (>)
// Déduit logiquement que si une date n'est ni inférieure, ni égale à une autre, c'est qu'elle est supérieure
bool Date::operator>(const Date& other) const {
    return !(*this < other) && !(*this == other);
}

// Autres methodes

// Convertit l'objet Date en attributs sous la forme d'une chaîne de caractères structurée (format "JJ/MM/AAAA")
string Date::toString() const{
    ostringstream oss;
    // L'expression (jour < 10 ? "0" : "") permet de rajouter un 0 initial pour les chiffres < 10 (ex: 05 au lieu de 5)
    oss << (jour < 10 ? "0" : "") << jour<< "/"
        << (mois < 10 ? "0" : "") <<mois<< "/"
        << annee;
    return oss.str();
}

// Destructeur par défaut : appelé lors de la destruction d'un objet Date en mémoire
Date::~Date(){}