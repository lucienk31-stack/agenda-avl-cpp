#include "Event.h"
#include "Graphisme.h"
#include <iostream>

using namespace std;

// Constructeur principal initialisant toutes les propriétés de l'événement
Event::Event(const Date& d, int h, int m, int p, const string& t, const string& desc) : date(d), heure(h), minute(m), priorite(p), titre(t), description(desc) {}

// Constructeur de copie
Event::Event(const Event& other) : date(other.date), heure(other.heure), minute(other.minute), priorite(other.priorite), titre(other.titre), description(other.description){}

// Opérateur d'affectation pour copier correctement un événement dans un autre
Event& Event::operator=(const Event& other){
    if (this != &other){
        date = other.date;
        heure = other.heure;
        minute = other.minute;
        priorite = other.priorite;
        titre = other.titre;
        description = other.description;
    }
    return *this;
}

// Opérateur de comparaison inférieur (<) pour trier chronologiquement (date, puis heure, puis minute, puis priorité)
bool Event::operator<(const Event& other) const {
    if(date == other.date){
        if(heure != other.heure) return heure < other.heure;
        if(minute != other.minute) return minute < other.minute;
        return priorite < other.priorite; // 1 (Haute) vient avant 2 et 3
    }
    return date < other.date;
}

// Opérateur de comparaison supérieur (>)
bool Event::operator>(const Event& other) const {
    return other < *this;
}

// Opérateur d'égalité (==) pour tester si deux événements sont strictement identiques
bool Event::operator==(const Event& other) const {
    return date == other.date && heure == other.heure && minute == other.minute && priorite == other.priorite && titre == other.titre && description == other.description;
}

Date Event::getDate() const {
    return date;
}
int Event::getHeure() const{
    return heure;
}
int Event::getMinute() const{
    return minute;
}
int Event::getPriorite() const{
    return priorite;
}
string Event::getTitre() const{
    return titre;
}
string Event::getDescription() const{
    return description;
}

// Affiche les détails de l'événement en le formatant pour un affichage console propre
void Event::afficher() const {
    string pad(getPadding(40), ' ');
    cout<<pad<<"Date: "<<date.toString()<<"\n";
    cout<<pad<<"Heure: "<<(heure < 10 ? "0" : "") << heure << ":" << (minute < 10 ? "0" : "")<<minute<<"\n";
    string strPrio = (priorite == 1) ? "\033[31mHaute\033[0m" : (priorite == 2) ? "\033[33mMoyenne\033[0m" : "\033[32mBasse\033[0m";
    cout<<pad<<"Priorité: "<< strPrio <<"\n";
    cout<<pad<<"Titre: "<< titre <<"\n";
    cout<<pad<<"Description: "<<description<< "\n";
}

Event::~Event(){}