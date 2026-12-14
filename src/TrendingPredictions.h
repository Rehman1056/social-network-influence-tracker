#pragma once
#include <iostream>
#include <string>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>

using namespace std;

class TrendingPredictions {
private:
    sql::Connection* dbConn;

public:
    TrendingPredictions(sql::Connection* connection) : dbConn(connection) {}

    void execute() {
        if (!dbConn) return;

        cout << "\n========================================================" << endl;
        cout << "|  📈 TRENDING USER PREDICTIONS                        |" << endl;
        cout << "========================================================" << endl;
        cout << "Analyzing activity formulas to predict future stars..." << endl;
        cout << "--------------------------------------------------------" << endl;

        try {
            sql::Statement* stm = dbConn->createStatement();
            
            string query = "SELECT username, influenceScore, postCount FROM Users WHERE postCount > 0 OR influenceScore > 0";
            sql::ResultSet* res = stm->executeQuery(query);
            
            int trendingCount = 0;

            while (res->next()) {
                string username = res->getString("username");
                double currentScore = res->getDouble("influenceScore");
                int posts = res->getInt("postCount");

                double trendingScore = (currentScore * 1.5) + (posts * 2.0);

                if (trendingScore > 90.0) {
                    cout << "🔥 @" << username << " is predicted to TREND soon!" << endl;
                    cout << "   -> Current Influence: " << currentScore << " | Predicted Velocity: " << trendingScore << endl;
                    cout << "--------------------------------------------------------" << endl;
                    trendingCount++;
                }
            }

            if (trendingCount == 0) {
                cout << "Network is currently quiet. No trending predictions right now." << endl;
            }

            delete res;
            delete stm;
        } catch (sql::SQLException& e) {
            cout << "SQL Error: " << e.what() << endl;
        }
    }
};