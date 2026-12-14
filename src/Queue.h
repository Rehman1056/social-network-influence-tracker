#pragma once
#include <iostream>

using namespace std;

template <class T>
class Queue {
private:
    T* list;
    int front;
    int rear;
    int maxSize;
    int count;

public:
    Queue(int size) {
        maxSize = size;
        list = new T[maxSize];
        count = 0;
        front = 0;
        rear = 0;
    }

    ~Queue() {
        delete[] list;
    }

    bool isEmpty() const {
        return (count == 0);
    }

    bool isFull() const {
        return (count == maxSize);
    }

    void enQueue(T x) {
        if (!isFull()) {
            list[rear] = x;
            rear = (rear + 1) % maxSize; 
            count++;
        }
        else {
            cout << "Queue Overflow: Cannot enqueue " << x << endl;
        }
    }

    T deQueue() {
        if (!isEmpty()) {
            T temp = list[front];
            front = (front + 1) % maxSize; 
            count--;
            return temp;
        }
        else {
            cout << "Queue Underflow!" << endl;
            return T();
        }
    }

    T frontElement() const {
        if (!isEmpty()) return list[front];
        return T();
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        int current = front;
        for (int i = 0; i < count; i++) {
            cout << "-> " << list[current] << endl;
            current = (current + 1) % maxSize;
        }
    }
};