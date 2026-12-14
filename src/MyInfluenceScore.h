#pragma once
#include <iostream>
#include <string>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

using namespace std;

class MyInfluenceScore {
private:
    sql::Connection* dbConn;

public:
    MyInfluenceScore(sql::Connection* connection) : dbConn(connection) {}

    void execute(const string& loggedInUsername) {
        if (!dbConn) return;

        try {
            sql::Statement* stm = dbConn->createStatement();
            
            string query = "SELECT followerCount, postCount FROM Users WHERE username = '" + loggedInUsername + "'";
            sql::ResultSet* res = stm->executeQuery(query);
            
            if (res->next()) {
                int followers = res->getInt("followerCount");
                int posts = res->getInt("postCount");
                
                // score ( 40% followers, 20% posts)
                double score = (followers * 0.4) + (posts * 0.2);
                
                string updateQuery = "UPDATE Users SET influenceScore = " + to_string(score) + " WHERE username = '" + loggedInUsername + "'";
                stm->execute(updateQuery);
                
                cout << "\n============================================" << endl;
                cout << "  YOUR INFLUENCE SCORE: " << score << endl;
                cout << "============================================" << endl;
                cout << "Tip: Keep posting and gaining followers to increase your score!" << endl;
            } else {
                cout << "Error: Could not calculate score." << endl;
            }
            
            delete res;
            delete stm;
        } catch (sql::SQLException& e) {
            cout << "SQL Error: " << e.what() << endl;
        }
    }
};