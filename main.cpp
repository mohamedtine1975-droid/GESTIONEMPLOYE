#include <iostream>
#include <cstring> // Pour strcmp dans la validation si nécessaire
#include "Employe.h" // Inclure toutes nos structures et prototypes
using namespace std;

// Fonction utilitaire pour afficher le menu
void displayMenu() {
    cout << "\n======================================" << endl;
    cout << "MENU DE GESTION DES EMPLOYES" << endl;
    cout << "======================================" << endl;
    cout << "1 - Creer des employes (Ajout en boucle)" << endl;
    cout << "2 - Afficher des employes (Liste Double)" << endl;
    cout << "3 - Ajout en debut (insertFront)" << endl;
    cout << "4 - Ajout en fin (insertBack)" << endl;
    cout << "5 - (Non Implemente: Ajout à une position)" << endl;
    cout << "6 - Transfert des employes MAINTENANCE vers une liste simple" << endl;
    cout << "7 - Supprimer en debut (popFront)" << endl;
    cout << "8 - Supprimer en fin (popBack)" << endl;
    cout << "9 - Supprimer a une position (popAt)" << endl;
    cout << "10 - Quitter" << endl;
    cout << "Votre choix : ";
}

int main() {
    // Liste double chaînée pour les employés actifs
    DoubleNode* head = NULL;

    // Liste simple chaînée pour les employés transférés (MAINTENANCE)
    Node* singlyHead = NULL;

    int choice;
    Employe newEmp;
    int position; // Pour l'option 9
    char rep;      // Pour les boucles de saisie

    do {
        displayMenu();
        if (!(cin >> choice)) {
            // Gérer les entrées non numériques
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1; // Choix invalide
            continue;
        }

        switch (choice) {
            case 1:
                // Option 1 : Créer des employés et les ajouter en boucle (utilise insertFront)
                do {
                    newEmp = createEmploye();
                    InsertFront(head, newEmp);
                    cout << "Ajoute. Voulez-vous ajouter un autre employe (O/N) ? ";
                    cin >> rep;
                } while (rep == 'O' || rep == 'o');
                break;
            case 2:
                // Option 2 : Afficher les employés (Liste Double)
                PrintEmploye(head);
                break;
            case 3:
                // Option 3 : Ajout en début
                newEmp = createEmploye();
                InsertFront(head, newEmp);
                break;
            case 4:
                // Option 4 : Ajout en fin
                newEmp = createEmploye();
                InsertBack(head, newEmp);
                break;
            case 6:
                // Option 6 : Transfert des employés MAINTENANCE
                transfert(head, singlyHead);
                cout << "Transfert effectue. Les employes MAINTENANCE sont maintenant dans la liste simple." << endl;
                // Note : Vous auriez besoin d'une fonction PrintSingly(singlyHead) pour l'afficher.
                break; // <-- C'est l'accolade manquante ici qui causait l'erreur
            case 7:
                // Option 7 : Supprimer en début
                popFront(head);
                break;
            case 8:
                // Option 8 : Supprimer en fin
                popBack(head);
                break;
            case 9:
                // Option 9 : Supprimer à une position
                cout << "Entrez la position de l'employe à supprimer : ";
                cin >> position;
                popAt(head, position);
                break;
            case 10:
                cout << "Programme termine. Au revoir !" << endl;
                break;
            default:
                cout << "Choix invalide. Veuillez reessayer." << endl;
        } // Ferme le switch (2e accolade manquante)

    } while (choice != 10); // Ferme le do-while (3e accolade manquante)

    return 0;
} // Ferme la fonction main() (4e accolade manquante)
