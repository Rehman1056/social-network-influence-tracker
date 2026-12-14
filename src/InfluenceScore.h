#pragma once

#include <iostream>
#include <string>

#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

#include "BST.h"

using namespace std;

struct InfluenceUser {

    string username;
    double score;

    InfluenceUser() {
        username = "";
        score = 0;
    }

    InfluenceUser(string u, double s) {

        username = u;
        score = s;
    }

    bool operator<(const InfluenceUser& other) const {

        return score < other.score;
    }

    bool operator==(const InfluenceUser& other) const {

        return score == other.score;
    }
};

class InfluenceScore {

private:

    sql::Connection* dbConn;

    BST<InfluenceUser> tree;

    void printDescending(BSTNode<InfluenceUser>* node) {

        if (node == nullptr)
            return;

        printDescending(node->right);

        cout << "Score: "
             << node->data.score
             << "\t | Username: @"
             << node->data.username
             << endl;

        printDescending(node->left);
    }

public:

    InfluenceScore(sql::Connection* connection) {

        dbConn = connection;
    }

    // Handled the extra argument issue from AuthSystem.h by providing a default parameter
    void execute(string loggedInUsername = "") {

        if (!dbConn)
            return;

        cout << "\n=============================================\n";
        cout << "   INFLUENCE SCORE BST\n";
        cout << "=============================================\n";

        try {

            sql::Statement* stm =
                dbConn->createStatement();

            string query =
                "SELECT username, influenceScore "
                "FROM Users "
                "WHERE influenceScore > 0";

            sql::ResultSet* res =
                stm->executeQuery(query);

            int count = 0;

            while (res->next()) {

                string uname =
                    res->getString("username");

                double score =
                    res->getDouble("influenceScore");

                InfluenceUser user(uname, score);

                tree.insertRecursive(user);

                count++;
            }

            if (count == 0) {

                cout << "No users found.\n";
            }
            else {

                cout << "\nUsers Sorted By Influence Score\n\n";

                printDescending(tree.getRoot());
            }

            delete res;
            delete stm;
        }
        catch (sql::SQLException& e) {

            cout << "SQL Error: "
                 << e.what()
                 << endl;
        }
    }
};