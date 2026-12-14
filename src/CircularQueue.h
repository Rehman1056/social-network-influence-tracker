#pragma once
#include <iostream>
#include <string>
#include "Queue.h" 

using namespace std;

const int MAX_NOTIFICATIONS = 5;

class CircularQueue {
private:
    Queue<string> q;

public:
    CircularQueue() : q(MAX_NOTIFICATIONS) {}

    void enqueue(string message) {
        if (q.isFull()) {
            q.deQueue(); // Dequeue oldest to make room for new (overwriting logic)
        }
        q.enQueue(message);
    }

    void displayNotifications() {
        if (q.isEmpty()) {
            cout << "📭 You have no new notifications." << endl;
            return;
        }
        cout << "🔔 YOUR LATEST NOTIFICATIONS (Max " << MAX_NOTIFICATIONS << "):" << endl;
        q.display(); // Uses the provided display function
    }
};