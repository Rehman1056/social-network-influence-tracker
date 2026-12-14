#pragma once
#include <iostream>
#include <string>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

using namespace std;

struct UserRecord {
    string name;
    string username;
    
    UserRecord() : name(""), username("") {} 
};

class SearchUser {
private:
    sql::Connection* dbConn;
    UserRecord userArray[1000]; 

public:
    SearchUser(sql::Connection* connection) : dbConn(connection) {}

    void execute() {
        if (!dbConn) return;

        string targetName;
        cout << "\n--- Search User ---" << endl;
        cout << "Enter the exact Name of the user: ";
        cin.ignore();
        getline(cin, targetName); 

        try {
            sql::Statement* stm = dbConn->createStatement();
            
            string query = "SELECT name, username FROM Users ORDER BY name ASC";
            sql::ResultSet* res = stm->executeQuery(query);
            
            int count = 0;

            while (res->next() && count < 1000) {
                userArray[count].name = res->getString("name");
                userArray[count].username = res->getString("username");
                count++;
            }
            
            int low = 0;
            int high = count - 1;

            bool found = false;

            while (low <= high) {
                int mid = low + (high - low) / 2;

                if (userArray[mid].name == targetName) {
                    cout << "\n✅ User Found!" << endl;
                    cout << "Name: " << userArray[mid].name << " | Username: @" << userArray[mid].username << endl;
                    found = true;
                    break;
                }
                else if (userArray[mid].name < targetName) {
                    low = mid + 1; 
                }
                else {
                    high = mid - 1;
                }
            }

            if (!found) {
                cout << "\n❌ User '" << targetName << "' not found in the network." << endl;
            }

            delete res;
            delete stm;
        } catch (sql::SQLException& e) {
            cout << "SQL Error: " << e.what() << endl;
        }
    }
};