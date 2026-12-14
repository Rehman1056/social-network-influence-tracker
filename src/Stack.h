#pragma once
#include <iostream>

using namespace std;

template<class T>
class Stack {
private:
    T* stArr;       
    int capacity;   
    int size;       
public:
    Stack() {
        capacity = 10;
        stArr = new T[capacity];
        size = 0;
    }
    Stack(int _cap) {
        if (_cap >= 1) {
            capacity = _cap;
            stArr = new T[capacity];
            size = 0;
        }
    }
    void Push(T _v) {
        if (!Is_Full()) {
            stArr[size++] = _v; 
        }
        else {
            cout << "STACK IS FULL!" << endl;
        }
    }
    T Pop() {
        if (Is_Empty()) {
            cout << "STACK IS EMPTY!" << endl;
            return T();
        }
        return stArr[--size];
    }
    T Top() {
        if (Is_Empty()) {
            cout << "STACK IS EMPTY!" << endl;
            return T();
        }
        return stArr[size - 1];
    }
    bool Is_Empty() {
        return size == 0;
    }
    bool Is_Full() {
        return size == capacity;
    }
    ~Stack() {
        if (stArr)
            delete[] stArr;
        stArr = nullptr;
        capacity = 0;
        size = 0;
    }
};