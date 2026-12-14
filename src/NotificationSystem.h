#pragma once 

#include <iostream> 
#include <string>
#include <cppconn/statement.h> 
#include <cppconn/resultset.h> 

#include "CircularQueue.h"

using namespace std;

class NotificationSystem { 
private: 
    sql::Connection* dbConn; 

public: 
    NotificationSystem(sql::Connection* connection) { 
        dbConn = connection; 
    }

    void viewAndClearNotifications(const string& loggedInUsername) { 
        if (!dbConn) return; 

        cout << "\nChecking your live inbox...\n"; 
        CircularQueue notifQueue;
        bool hasMessages = false; 

        try {
            sql::Statement* stm = dbConn->createStatement();
            
            string query = "SELECT message, time_sent FROM Notifications WHERE username = '" + loggedInUsername + "' ORDER BY time_sent ASC";
            sql::ResultSet* res = stm->executeQuery(query); 
            
            while (res->next()) { 
                string timeSent = res->getString("time_sent"); 
                string msgText = res->getString("message"); 
                
                string formattedNotification = "[" + timeSent + "] " + msgText; 
                
                notifQueue.enqueue(formattedNotification); 
                hasMessages = true; 
            }
            
            notifQueue.displayNotifications();

            if (hasMessages) { 
                string deleteQuery = "DELETE FROM Notifications WHERE username = '" + loggedInUsername + "'"; 
                stm->execute(deleteQuery); 
                cout << "(Your inbox has been cleared)\n"; 
            }

            delete res; 
            delete stm;
        } catch (sql::SQLException& e) { 
            cout << "SQL Error: " << e.what() << "\n"; 
        }
    }
}; 