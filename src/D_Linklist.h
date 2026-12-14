#pragma once
#include <iostream>

using namespace std;

template<class T>
class DNode {
public:
    T data;
    DNode<T>* next;
    DNode<T>* prev;

    DNode(T value) {
        data = value;
        next = nullptr;
        prev = nullptr;
    }
};

template<class T>
class D_Linklist {
private:
    DNode<T>* head; 

public:
    D_Linklist() {
        head = nullptr;
    }

    ~D_Linklist() {
        while (head != nullptr) {
            deleteHead();
        }
    }

    void insertathead(T v) {
        DNode<T>* newNode = new DNode<T>(v); 
        if (head == nullptr) {
            head = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    }

    void insertatTail(T v) {
        DNode<T>* newNode = new DNode<T>(v); 
        if (head == nullptr) {
            head = newNode;
            return;
        }
        DNode<T>* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
        newNode->prev = temp;
    }

    void insertBefore(T key, T v) {
        if (head == nullptr) return;
        if (head->data == key) {
            insertathead(v);
            return;
        }
        DNode<T>* temp = head; 
        while (temp != nullptr && temp->data != key) {
            temp = temp->next;
        }
        if (temp != nullptr) {
            DNode<T>* newNode = new DNode<T>(v); 
            newNode->next = temp;
            newNode->prev = temp->prev;
            temp->prev->next = newNode;
            temp->prev = newNode;
        } else {
            cout << "Value not found!!!." << endl;
        }
    }

    void insertAfter(T key, T v) {
        DNode<T>* temp = head; 
        while (temp != nullptr && temp->data != key) {
            temp = temp->next;
        }
        if (temp != nullptr) {
            DNode<T>* newNode = new DNode<T>(v); 
            newNode->next = temp->next;
            newNode->prev = temp;
            if (temp->next != nullptr) {
                temp->next->prev = newNode;
            }
            temp->next = newNode;
        } else {
            cout << "Value not found!!." << endl;
        }
    }

    void deleteHead() {
        if (head == nullptr){ 
            return;
        }
        DNode<T>* todel = head; 
        head = head->next;
        if (head != nullptr) {
            head->prev = nullptr;
        }
        delete todel;
    }

    void deletetail() {
        if (head == nullptr) {
            return;
        }
        if (head->next == nullptr) {
            delete head;
            head = nullptr;
            return;
        }
        DNode<T>* temp = head; 
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->prev->next = nullptr;
        delete temp;
    }

    void deletenode(T key) {
        if (head == nullptr) {
            return;
        }
        if (head->data == key) {
            deleteHead();
            return;
        }
        DNode<T>* temp = head; 
        while (temp != nullptr && temp->data != key) {
            temp = temp->next;
        }
        if (temp != nullptr) {
            if (temp->next != nullptr) {
                temp->next->prev = temp->prev;
            }
            temp->prev->next = temp->next;
            delete temp;
        }
    }

    bool search(T key) {
        DNode<T>* temp = head;
        while (temp != nullptr) {
            if (temp->data == key) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    void print() {
        if (head == nullptr) {
            cout << "List is empty." << endl;
            return;
        }
        DNode<T>* temp = head; 
        while (temp != nullptr) {
            cout << temp->data << " <-> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
};