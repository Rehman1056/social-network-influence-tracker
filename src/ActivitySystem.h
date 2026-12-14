#pragma once
#include <iostream>
#include <string>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>
#include "D_Linklist.h"
#include "Stack.h"  

using namespace std;

struct UndoAction {
    string action;
    int activityID;
    
    UndoAction() : action(""), activityID(0) {}

    UndoAction(string act, int id) : action(act), activityID(id) {}
};

class ActivitySystem {
private:
    sql::Connection* dbConn;

public:
    ActivitySystem(sql::Connection* connection) : dbConn(connection) {}

    // Load history into Doubly Linked List and display
    void viewHistory(const string& loggedInUsername) {
        if (!dbConn) return;

        D_Linklist<string> historyList; 

        try {
            sql::Statement* stm = dbConn->createStatement();
            //  MySQL ordered by oldest first
            string query = "SELECT action FROM ActivityHistory WHERE username = '" + loggedInUsername + "' ORDER BY time_done ASC";
            sql::ResultSet* res = stm->executeQuery(query);
            
            while (res->next()) {
                historyList.insertatTail(res->getString("action"));
            }
            
            cout << "--- Activity History (Oldest to Newest) ---" << endl;
            historyList.print(); 
            
            delete res;
            delete stm;
        } catch (sql::SQLException& e) {
            cout << "SQL Error: " << e.what() << endl;
        }
    }

    // Load history into Stack and Undo the last action
    void undoLastAction(const string& loggedInUsername) {
        if (!dbConn) return;
        Stack<UndoAction> undoStack(100); 

        try {
            sql::Statement* stm = dbConn->createStatement();
            //  newest first (Stack order!)
            string query = "SELECT id, action FROM ActivityHistory WHERE username = '" + loggedInUsername + "' ORDER BY time_done DESC";
            sql::ResultSet* res = stm->executeQuery(query);
            
            while (res->next()) {
                undoStack.Push(UndoAction(res->getString("action"), res->getInt("id")));
            }
            
            if (undoStack.Is_Empty()) {
                cout << "No actions to undo!" << endl;
            } 
            else {
                UndoAction lastAction = undoStack.Pop();
                
                cout << "⏪ Undoing: " << lastAction.action << endl;
                string deleteQuery = "DELETE FROM ActivityHistory WHERE id = " + to_string(lastAction.activityID);
                stm->execute(deleteQuery);
            }
            
            delete res;
            delete stm;
        } catch (sql::SQLException& e) {
            cout << "SQL Error: " << e.what() << endl;
        }
    }
};