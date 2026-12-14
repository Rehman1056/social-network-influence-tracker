#pragma once
#include <iostream>

using namespace std;

struct Node {
    int neighborID; 
        Node* next;     

    Node(int id) {
        neighborID = id;
        next = nullptr;
    }
};

class CustomList {
private:
    Node* head; 

public:
    CustomList() {
        head = nullptr;
    }

    void insert(int id) {
        Node* newNode = new Node(id); 
        newNode->next = head;         
        head = newNode;               
    }

    void printList() {
        Node* temp = head; 
        if (temp == nullptr) {
            cout << "Nobody yet.";
        }
        while (temp != nullptr) {
            cout << temp->neighborID << " "; 
            temp = temp->next;               
        }
    }

    void clear() {
        Node* temp = head;
        while (temp != nullptr) {
            Node* nextNode = temp->next;
            delete temp; 
            temp = nextNode; 
        }
        head = nullptr;
    }

    ~CustomList() {
        clear();
    }
};