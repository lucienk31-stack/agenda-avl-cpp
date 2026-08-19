#include "LinkedList.h"
#include "iostream"

using namespace std;

Node::Node(const Event& e) : event(e), prev(nullptr), next(nullptr){

}
Node::~Node(){}

LinkedList::LinkedList() : head(nullptr), tail(nullptr), size(0){}
LinkedList::~LinkedList(){
    Node* current = head;
    while (current != nullptr){
        Node* next = current->next;
        delete current;
        current = next;
    }
}

void LinkedList::ajouter(const Event& e){
    Node* newNode = new Node(e);

    if (head == nullptr){
        head = tail = newNode;
    }else{
        tail -> next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    size++;
}

void LinkedList::supprimer(const Event& e){
    Node* current = head;
    while (current != nullptr){
        if (current -> event == e){
            if (current ->  prev) current -> prev -> next = current -> next;
            else head = current -> next;

            if (current -> next) current -> next -> prev = current -> prev;
            else tail = current -> prev;
            
            delete current;
            size--;
            return;
        }
        current = current -> next;
    }
}

void LinkedList::afficherTous() const {
    if (estVide()){
        cout << "La liste est vide. \n";
        return;
    }
    cout << "Evenements dans la liste\n";
    Node* current = head;
    while (current != nullptr){
        current -> event.afficher();
        current = current -> next;
    }
}

// Recherche séquentielle par mot-clé dans la liste chaînée — O(n) parcours naturel
// La liste chaînée est idéale pour ce type de parcours linéaire sans besoin d'accès aléatoire
vector<Event> LinkedList::rechercherParMotCle(const string& motCle) const {
    vector<Event> resultats;
    Node* current = head;
    while (current != nullptr) {
        if (current->event.getTitre().find(motCle) != string::npos ||
            current->event.getDescription().find(motCle) != string::npos) {
            resultats.push_back(current->event);
        }
        current = current->next;
    }
    return resultats;
}

bool LinkedList::estVide() const{
    return head == nullptr;
}
int LinkedList::getSize() const{
    return size;
}

vector<Event> LinkedList::toVector() const{
    vector<Event> vec;
    Node* current = head;
    while (current != nullptr){
        vec.push_back(current -> event);
        current = current -> next;
    }
    return vec;
}