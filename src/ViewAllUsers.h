#pragma once
#include <iostream>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

using namespace std;

class ViewAllUsers {
private:
    sql::Connection* dbConn;

public:
    ViewAllUsers(sql::Connection* connection) : dbConn(connection) {}

    void execute() {
        if (!dbConn) return;

        cout << "\n================================================================" << endl;
        cout << "|  ALL REGISTERED USERS                                        |" << endl;
        cout << "================================================================" << endl;
        cout << "ID\t| Username\t| Followers\t| Influence Score" << endl;
        cout << "----------------------------------------------------------------" << endl;

        try {
            sql::Statement* stm = dbConn->createStatement();
            string query = "SELECT id, username, followerCount, influenceScore FROM Users";
            sql::ResultSet* res = stm->executeQuery(query);
            
            int count = 0;
            while (res->next()) {
                cout << res->getInt("id") << "\t| @" 
                     << res->getString("username") << "\t| " 
                     << res->getInt("followerCount") << "\t\t| " 
                     << res->getDouble("influenceScore") << endl;
                count++;
            }

            if (count == 0) {
                cout << "No users found in the system." << endl;
            } else {
                cout << "----------------------------------------------------------------" << endl;
                cout << "Total Users: " << count << endl;
            }

            delete res;
            delete stm;
        } catch (sql::SQLException& e) {
            cout << "SQL Error: " << e.what() << endl;
        }
    }
};