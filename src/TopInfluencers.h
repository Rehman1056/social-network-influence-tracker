#pragma once
#include <iostream>
#include <string>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>


using namespace std;

struct Influencer {
    string username;
    double score;
    
    Influencer() : username(""), score(0.0) {}

    Influencer(string u, double s) : username(u), score(s) {}
};

class MaxHeap {
private:
    Influencer heapArray[1000]; 
    int size;

    void swap(int index1, int index2) {
        Influencer temp = heapArray[index1];
        heapArray[index1] = heapArray[index2];
        heapArray[index2] = temp;
    }

    // Pushes smaller values down to maintain Max Heap property
    void heapifyDown(int index) {
        int largest = index;
        int leftChild = 2 * index + 1;
        int rightChild = 2 * index + 2;

        if (leftChild < size && heapArray[leftChild].score > heapArray[largest].score) {
            largest = leftChild;
        }
        if (rightChild < size && heapArray[rightChild].score > heapArray[largest].score) {
            largest = rightChild;
        }

        if (largest != index) {
            swap(index, largest);
            heapifyDown(largest); 
        }
    }

    // Pushes larger values up
    void heapifyUp(int index) {
        int parent = (index - 1) / 2;
        if (index > 0 && heapArray[index].score > heapArray[parent].score) {
            swap(index, parent);
            heapifyUp(parent); 
        }
    }

public:
    MaxHeap() { size = 0; }

    void insert(string username, double score) {
        if (size >= 1000) return; 
        heapArray[size] = Influencer(username, score);
        heapifyUp(size);
        size++;
    }

    Influencer extractMax() {
        if (size <= 0) return Influencer("Empty", -1.0);
        
        Influencer maxUser = heapArray[0]; // The root is always the max
        heapArray[0] = heapArray[size - 1]; // Move last element to root
        size--;
        heapifyDown(0); // Restore the heap
        
        return maxUser;
    }

    int getSize() { return size; }
};

class TopInfluencers {
private:
    sql::Connection* dbConn;

public:
    TopInfluencers(sql::Connection* connection) : dbConn(connection) {}

    void execute() {
        if (!dbConn) return;

        try {
            sql::Statement* stm = dbConn->createStatement();
            string query = "SELECT username, influenceScore FROM Users";
            sql::ResultSet* res = stm->executeQuery(query);
            
            MaxHeap influencerHeap;

            //  users and insert them into the Max Heap
            while (res->next()) {
                influencerHeap.insert(res->getString("username"), res->getDouble("influenceScore"));
            }

            cout << "\n===============================================" << endl;
            cout << "|  TOP 10 MOST INFLUENTIAL USERS (MAX HEAP)   |" << endl;
            cout << "===============================================" << endl;

            //  the max value 10 times to get the Top 10
            int rank = 1;
            while (influencerHeap.getSize() > 0 && rank <= 10) {
                Influencer top = influencerHeap.extractMax();
                cout << rank << ". @" << top.username << " - Score: " << top.score << endl;
                rank++;
            }
            
            delete res;
            delete stm;
        } catch (sql::SQLException& e) {
            cout << "SQL Error: " << e.what() << endl;
        }
    }
};