#pragma once

#include <iostream>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>
#include "CustomList.h"

using namespace std;

const int MAX_USERS = 1000; 

class Graph {
private:
    sql::Connection* dbConn;
    
    CustomList adjList[MAX_USERS]; 

public:
    Graph(sql::Connection* connection) {
        dbConn = connection;
    }

    void buildGraphFromDatabase() {
        if (!dbConn) {
            cout << "Database connection missing. Cannot build graph." << endl;
            return;
        }

        // Clear old data 
        for (int i = 0; i < MAX_USERS; i++) {
            adjList[i].clear();
        }

        try {
            sql::Statement* stm = dbConn->createStatement();
            
            string query = "SELECT followerID, followingID FROM Followers";
            sql::ResultSet* res = stm->executeQuery(query);
            
            int edgeCount = 0;

            while (res->next()) {
                int u = res->getInt("followerID");
                int v = res->getInt("followingID");

                if (u >= 0 && u < MAX_USERS && v >= 0 && v < MAX_USERS) {
                    adjList[u].insert(v); 
                    edgeCount++;
                }
            }
            
            cout << "[System] Graph built successfully! Loaded " << edgeCount << " connections." << endl;

            delete res;
            delete stm;
        } catch (sql::SQLException& e) {
            cout << "SQL Error while building graph: " << e.what() << endl;
        }
    }

    void printGraph() {
        cout << "\n==========================" << endl;
        cout << "|  SOCIAL NETWORK GRAPH    |" << endl;
        cout << "============================" << endl;
        
        
        bool hasConnections = false;
        
        for (int i = 0; i < MAX_USERS; i++) {
            if (i == 0) continue; 
            
            cout << "User ID " << i << " follows: ";
            adjList[i].printList();
            cout << endl;
            
            if (i >= 20) {
                cout << "... (limiting display to first 20 user IDs)" << endl;
                break;
            }
        }
        cout << "============================================" << endl;
    }
};