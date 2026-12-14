#pragma once

#include <iostream>
#include <string>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

using namespace std;

class FollowUser {
private:
    sql::Connection* dbConn;

public:
    FollowUser(sql::Connection* connection) : dbConn(connection) {}

    void execute(const string& loggedInUsername) {
        if (!dbConn) return;

        string targetUsername;
        cout << "\n--- Follow a User ---" << endl;
        cout << "Enter the username of the person you want to follow: ";
        cin >> targetUsername;

        if (loggedInUsername == targetUsername) {
            cout << "You cannot follow yourself!" << endl;
            return;
        }

        try {
            sql::Statement* stm = dbConn->createStatement();
            
            string checkQuery = "SELECT id FROM Users WHERE username = '" + targetUsername + "'";
            sql::ResultSet* res = stm->executeQuery(checkQuery);
            
            if (res->next()) {
                string dupQuery = "SELECT id FROM Followers WHERE followerID = (SELECT id FROM Users WHERE username = '" + loggedInUsername + "') AND followingID = (SELECT id FROM Users WHERE username = '" + targetUsername + "')";
                sql::ResultSet* dupRes = stm->executeQuery(dupQuery);

                if (dupRes->next()) {
                    cout << "You are already following @" << targetUsername << "!" << endl;
                    delete dupRes;
                    delete res;
                    delete stm;
                    return; 
                }
                delete dupRes;

                // Update Counts in user table 
                string updateFollowing = "UPDATE Users SET followingCount = followingCount + 1 WHERE username = '" + loggedInUsername + "'";
                string updateFollower = "UPDATE Users SET followerCount = followerCount + 1 WHERE username = '" + targetUsername + "'";
                stm->execute(updateFollowing);
                stm->execute(updateFollower);
                
                // Add Connection in followers table 
                string insertFollower = "INSERT INTO Followers (followerID, followingID) VALUES ((SELECT id FROM Users WHERE username = '" + loggedInUsername + "'), (SELECT id FROM Users WHERE username = '" + targetUsername + "'))";
                stm->execute(insertFollower);

                // Add to Activity History
                string logAction = "INSERT INTO ActivityHistory (username, action) VALUES ('" + loggedInUsername + "', 'Followed @" + targetUsername + "')";
                stm->execute(logAction);

               // notification
                string notifMsg = "@" + loggedInUsername + " started following you!";
                string sendNotif = "INSERT INTO Notifications (username, message) VALUES ('" + targetUsername + "', '" + notifMsg + "')";
                stm->execute(sendNotif);

                cout << "Success! You are now following @" << targetUsername << "." << endl;
            } 
            else {
                cout << "Error: User '" << targetUsername << "' not found." << endl;
            }
            
            delete res;
            delete stm;
        } catch (sql::SQLException& e) {
            cout << "SQL Error: " << e.what() << endl;
        }
    }
};