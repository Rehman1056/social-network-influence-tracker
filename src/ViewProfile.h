#pragma once

#include <iostream>
#include <string>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

using namespace std;

class ViewProfile {
private:
    sql::Connection* dbConn;

public:
    ViewProfile(sql::Connection* connection) : dbConn(connection) {}

    void execute(const string& loggedInUsername) {
        if (!dbConn) return;
        
        try {
            sql::Statement* stm ;
            stm= dbConn->createStatement();
            
            string query = "SELECT name, username, followerCount, followingCount, postCount, influenceScore FROM Users WHERE username = '" + loggedInUsername + "'";
            sql::ResultSet* res ;
            res= stm->executeQuery(query); // this function only used for thr result
            
            if (res->next()) {
                cout << "\n============================================" << endl;
                cout << "|  MY PROFILE                              |" << endl;
                cout << "============================================" << endl;
                cout << "Name:            " << res->getString("name") << endl;
                cout << "Username:        " << res->getString("username") << endl;
                cout << "Followers:       " << res->getInt("followerCount") << endl;
                cout << "Following:       " << res->getInt("followingCount") << endl;
                cout << "Total Posts:     " << res->getInt("postCount") << endl;
                cout << "Influence Score: " << res->getDouble("influenceScore") << endl;
                cout << "============================================" << endl;
            } else {
                cout << "Error: Profile data could not be retrieved." << endl;
            }
            
            delete res;
            delete stm;
        } catch (sql::SQLException& e) {
            cout << "SQL Error: " << e.what() << endl;
        }
    }
};