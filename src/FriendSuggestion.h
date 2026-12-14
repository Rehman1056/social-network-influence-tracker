#pragma once
#include <iostream>
#include <string>

#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

using namespace std;

struct HashEntry {
    string username;
    int mutualCount;
    bool skip; 

    HashEntry() : username(""), mutualCount(0), skip(false) {}
};

class FriendSuggestion {
private:
    sql::Connection* dbConn;

public:
    FriendSuggestion(sql::Connection* connection) : dbConn(connection) {}

    void execute(const string& loggedInUsername) {
        if (!dbConn) return;

        cout << "\n--- Friend Suggestions (Hash Table Method) ---" << endl;
        cout << "Analyzing network using a Hash Table..." << endl;

        try {
            sql::Statement* stm = dbConn->createStatement();

            HashEntry hashTable[1000];
            // login id  
            int myId = -1;
            string q1 = "SELECT id FROM Users WHERE username = '" + loggedInUsername + "'";
            sql::ResultSet* res1 = stm->executeQuery(q1);
            if (res1->next()) {
                myId = res1->getInt("id");
                if (myId < 1000) hashTable[myId].skip = true; 
            }
            delete res1;
            
            if (myId == -1) return; 

            // 4.  DIRECT frends mark them to be skipped

            string q2 = "SELECT followingID FROM Followers WHERE followerID = " + to_string(myId);
            sql::ResultSet* res2 = stm->executeQuery(q2);
            
          
            int myFriends[100];  // tempary hold direct friend 
            int friendCount = 0;

            while (res2->next()) {
                int friendId = res2->getInt("followingID");
                
                if (friendId < 1000) {
                    hashTable[friendId].skip = true;  // Mark so we don't suggest them
                }
                
                // Save them so we can look up their friends next
                if (friendCount < 100) {
                    myFriends[friendCount] = friendId;
                    friendCount++;
                }
            }
            delete res2;

            //   Friends of your Friends 
            for (int i = 0; i < friendCount; i++) {
                
                string q3 = "SELECT Users.id, Users.username FROM Followers JOIN Users ON Followers.followingID = Users.id WHERE Followers.followerID = " + to_string(myFriends[i]);
                sql::ResultSet* res3 = stm->executeQuery(q3);
                
                while (res3->next()) {
                    int fofId = res3->getInt("id");
                    string fofName = res3->getString("username");

                    // HASH TABLE  O(1)
                    //  person is not marked skip add to suggestions!
                    if (fofId >= 0 && fofId < 1000 && hashTable[fofId].skip == false) {
                        hashTable[fofId].username = fofName;
                        hashTable[fofId].mutualCount++; // Increase their mutual friend score
                    }
                }
                delete res3;
            }

            //  final suggestions Hash Table
            int suggestionsFound = 0;
            for (int i = 0; i < 1000; i++) {
                if (hashTable[i].mutualCount > 0) {
                    cout << "👉 You might know: @" << hashTable[i].username 
                         << " (" << hashTable[i].mutualCount << " mutual friend/s)" << endl;
                    suggestionsFound++;
                }
            }

            if (suggestionsFound == 0) {
                cout << "Not enough connections. Follow more people to get suggestions!" << endl;
            }

            delete stm;
        } catch (sql::SQLException& e) {
            cout << "SQL Error: " << e.what() << endl;
        }
    }
};