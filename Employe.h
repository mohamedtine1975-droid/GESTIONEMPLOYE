
#include<iostream>
using namespace std;


struct Employe{
    int id;
    char nom[30];
    char prenom[30];
    char service[40];
};

struct DoubleNode{
    Employe data;
    DoubleNode* next=nullptr;
    DoubleNode* prev = nullptr;

};

struct Node{
    Employe data;
    Node * next;
};
void InsertFront(DoubleNode*& head, const Employe& e);
void PrintEmploye(const DoubleNode* head);
Employe createEmploye();
void transfert(DoubleNode*& head, Node*& singlyHead);
void InsertBack(DoubleNode*& head, const Employe& e);
void popFront(DoubleNode*& head);
void popBack(DoubleNode*& head);
void popAt(DoubleNode*& head, int position);
