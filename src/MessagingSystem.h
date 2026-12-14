#pragma once 

#include <iostream> 
#include <string> 
#include <cppconn/statement.h> 
#include <cppconn/resultset.h> 
#include <cppconn/exception.h>

using namespace std; 

class MessagingSystem { 
private: 
    sql::Connection* dbConn; 

public: 
    MessagingSystem(sql::Connection* connection) : dbConn(connection) {} 

    void execute(const string& loggedInUsername) { 
        if (!dbConn) return; 

        cout << "\n--- Message a Friend ---" << endl; 

        try { 
            sql::Statement* stm = dbConn->createStatement(); 

            cout << "Loading your friend list..." << endl;

            string getFriendsQuery = 
                "SELECT username, name FROM Users WHERE id IN ("
                "  SELECT followingID FROM Followers WHERE followerID = (SELECT id FROM Users WHERE username = '" + loggedInUsername + "') "
                "  UNION "
                "  SELECT followerID FROM Followers WHERE followingID = (SELECT id FROM Users WHERE username = '" + loggedInUsername + "')"
                ") AND username != '" + loggedInUsername + "'";

            sql::ResultSet* friendsRes = stm->executeQuery(getFriendsQuery); // Executes the query

            bool hasFriends = false; 

            cout << "\n👥 Your Connections:" << endl;
            
            //  friends database found
            while (friendsRes->next()) {
                hasFriends = true; 
                string fUsername = friendsRes->getString("username"); 
                string fName = friendsRes->getString("name"); 
                
                cout << " - " << fName << " (@" << fUsername << ")" << endl;
            }
            delete friendsRes; 

            if (!hasFriends) {
                cout << "   (You don't have any connections to message yet! Follow someone first.)" << endl;
                delete stm; 
                return; 
            }
            cout << "---------------------------------" << endl;
            


            string targetUsername; 
            string messageContent;

            cout << "Enter the username of your friend: "; 
            cin >> targetUsername; 

            if (loggedInUsername == targetUsername) { 
                cout << "You cannot send a message to yourself!" << endl; 
                delete stm;
                return; 
            }

            string checkFriendQuery = "SELECT id FROM Followers WHERE (followerID = (SELECT id FROM Users WHERE username = '" + loggedInUsername + "') AND followingID = (SELECT id FROM Users WHERE username = '" + targetUsername + "')) OR (followerID = (SELECT id FROM Users WHERE username = '" + targetUsername + "') AND followingID = (SELECT id FROM Users WHERE username = '" + loggedInUsername + "'))"; 
            
            sql::ResultSet* res = stm->executeQuery(checkFriendQuery); 
            
            if (res->next()) { 
                
                string friendName = ""; 
                string nameQuery = "SELECT name FROM Users WHERE username = '" + targetUsername + "'"; 
                sql::ResultSet* nameRes = stm->executeQuery(nameQuery); 
                
                if (nameRes->next()) { 
                    friendName = nameRes->getString("name"); 
                }
                delete nameRes; 

                cout << "\n👤 You are messaging: " << friendName << " (@" << targetUsername << ")" << endl;
                cout << "----------------------------------------------------" << endl;

                cout << "Type your message: "; 
                cin.ignore(); 
                getline(cin, messageContent);  
                
                for (int i = 0; i < messageContent.length(); i++) { 
                    if (messageContent[i] == '\'') messageContent[i] = '`'; 
                }

                string finalMessage = "📩 Message from @" + loggedInUsername + ": " + messageContent; 
                
                string sendMessageQuery = "INSERT INTO Notifications (username, message) VALUES ('" + targetUsername + "', '" + finalMessage + "')"; 
                stm->execute(sendMessageQuery);

                string logAction = "Sent a message to @" + targetUsername; 

                string logQuery = "INSERT INTO ActivityHistory (username, action) VALUES ('" + loggedInUsername + "', '" + logAction + "')"; 
                stm->execute(logQuery);

                cout << "✅ Message sent successfully to @" << targetUsername << "!" << endl; 
            } else { 
                
                cout << "❌ Error: You can only message people you follow or who follow you!" << endl; 
            }
            
            delete res; 
            delete stm; 
            
        } catch (sql::SQLException& e) { 
            cout << "SQL Error: " << e.what() << endl; 
        }
    }
}; 