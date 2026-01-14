#include <iostream>
#include <cstring> // 🎯 Nécessaire pour strcmp sur les tableaux de caractères
#include "Employe.h"

// Fonction auxiliaire pour la liste simple (Option 6)
void insertSingly(Node*& singlyHead, const Employe& e) {
    Node* NewNode = new Node();
    NewNode->data = e;
    NewNode->next = singlyHead;
    singlyHead = NewNode;
}

// Fonction 3 : Ajout en début (insertFront)
void InsertFront(DoubleNode*& head, const Employe& e) {
    DoubleNode* NewNode = new DoubleNode();
    NewNode->data = e;
    NewNode->prev = NULL;

    if (head != NULL) {
        NewNode->next = head;
        head->prev = NewNode;
    } else {
        NewNode->next = NULL;
    }

    head = NewNode;
    cout << "Employe ajoute en debut de liste." << endl;
}

// Fonction 4 : Ajout en fin (insertBack)
void InsertBack(DoubleNode*& head, const Employe& e) {
    DoubleNode* NewNode = new DoubleNode();
    NewNode->data = e;
    NewNode->next = NULL;

    // Gérer le cas de la liste vide
    if (head == NULL) {
        NewNode->prev = NULL;
        head = NewNode;
        cout << "Employe ajoute en fin de liste." << endl;
        return;
    }

    // Trouver l'ancien dernier noeud
    DoubleNode * current = head;
    while(current->next != NULL){
        current = current->next;
    }

    // Liaisons bidirectionnelles
    current->next = NewNode;
    NewNode->prev = current;

    cout << "Employe ajoute en fin de liste." << endl;
}

// Fonction 2 : Affichage des employés
void PrintEmploye(const DoubleNode* head) {
    DoubleNode* current = (DoubleNode*)head;

    cout << "\n-----------------------------------" << endl;
    cout << "---- Liste des Employes ----" << endl;
    cout << "ID\tNom\tPrenom\tService" << endl;
    cout << "-----------------------------------" << endl;

    while (current != NULL) {
        cout << current->data.id << "\t"
             << current->data.nom << "\t"
             << current->data.prenom << "\t"
             << current->data.service << endl;

        current = current->next;
    }
    cout << "-----------------------------------\n" << endl;
}

// Fonction 1 : Créer un employé
Employe createEmploye() {
    Employe newEmploye;

    cout << "\n--- Creation d'un Nouvel Employe ---" << endl;

    cout << "Entrez l'ID de l'Employe (entier) : ";
    cin >> newEmploye.id;

    cout << "Entrez le Nom : ";
    cin >> newEmploye.nom;

    cout << "Entrez le Prenom : ";
    cin >> newEmploye.prenom;

    // Validation du service utilisant strcmp pour comparer le contenu des char arrays
    do {
        cout << "Entrez le Service (RH, MAINTENANCE, INFORMATIQUE) : ";
        cin >> newEmploye.service;

        if (strcmp(newEmploye.service, "RH") != 0 &&
            strcmp(newEmploye.service, "MAINTENANCE") != 0 &&
            strcmp(newEmploye.service, "INFORMATIQUE") != 0) {

            cout << "Service Invalide ! Veuillez Entrer RH, MAINTENANCE ou INFORMATIQUE." << endl;
        }
    } while (strcmp(newEmploye.service, "RH") != 0 &&
             strcmp(newEmploye.service, "MAINTENANCE") != 0 &&
             strcmp(newEmploye.service, "INFORMATIQUE") != 0);

    return newEmploye;
}

// Fonction 7 : Supprimer en début (popFront)
void popFront(DoubleNode*& head) {
    if (head == NULL) {
        cout << "La liste est deja vide. Suppression impossible." << endl;
        return;
    }

    if (head->next == NULL) {
        delete head;
        head = NULL;
        cout << "Le seul employe restant a ete supprime." << endl;
        return;
    }

    DoubleNode* temp = head;
    head = head->next;

    head->prev = NULL;

    delete temp;

    cout << "Suppression du premier employe reussie." << endl;
}

// Fonction 8 : Supprimer en fin (popBack)
void popBack(DoubleNode*& head) {
    if (head == NULL) {
        cout << "La liste est vide. Suppression impossible." << endl;
        return;
    }

    if (head->next == NULL) {
        delete head;
        head = NULL;
        cout << "Le seul employe restant a ete supprime." << endl;
        return;
    }

    DoubleNode* current = head;
    while (current->next->next != NULL) {
        current = current->next;
    }

    // oldTail est le nœud à supprimer (type corrigé à DoubleNode)
    DoubleNode* oldTail = current->next;

    current->next = NULL;

    delete oldTail;

    cout << "Suppression du dernier employe reussie." << endl;
}

// Fonction 9 : Supprimer à une position (popAt) (Nom de structure corrigé)
void popAt(DoubleNode*& head, int position) {
    if (head == NULL) {
        cout << "La liste est vide. Suppression impossible." << endl;
        return;
    }

    if (position <= 1) {
        popFront(head);
        return;
    }

    DoubleNode* prevNode = head; // Nom de structure corrigé

    for (int i = 1; i < position - 1 && prevNode != NULL; i++) {
        prevNode = prevNode->next;
    }

    if (prevNode == NULL || prevNode->next == NULL) {
        cout << "Position invalide. Suppression impossible." << endl;
        return;
    }

    // Exécuter la suppression (Nom de structure corrigé)
    DoubleNode* nodeToDelete = prevNode->next;
    DoubleNode* nextNode = nodeToDelete->next;

    prevNode->next = nextNode;

    if (nextNode != NULL) {
        nextNode->prev = prevNode;
    }

    delete nodeToDelete;
    cout << "Suppression de l'employe a la position " << position << " reussie." << endl;
}

// Fonction 6 : Transfert des employés MAINTENANCE (Nom de structure corrigé)
void transfert(DoubleNode*& head, Node*& singlyHead) {
    DoubleNode* current = head;
    DoubleNode* nextTemp = NULL;
    int count = 0;

    while (current != NULL) {
        nextTemp = current->next;

        if (strcmp(current->data.service, "MAINTENANCE") == 0) {

            insertSingly(singlyHead, current->data);
            count++;

            // Re-liaison de la liste double (Suppression du nœud 'current')

            if (current->prev != NULL) {
                current->prev->next = nextTemp; // LIAISON AVANT
            } else {
                head = nextTemp;
            }

            if (nextTemp != NULL) {
                nextTemp->prev = current->prev; // LIAISON ARRIÈRE
            }

            delete current;
            current = nextTemp;

        } else {
            current = nextTemp;
        }
    }
    cout << "Transfert termine : " << count << " employes MAINTENANCE transferes dans la liste simple." << endl;
}
