#pragma once 

#include <iostream> 
#include <string> 
#include <cppconn/statement.h> 
#include <cppconn/resultset.h> 
#include <cppconn/exception.h>
using namespace std; 

class PostSystem {
private: 
    sql::Connection* dbConn;

    
    void createPost(const string& loggedInUsername) { 
        string postContent;
        
        cout << "\n--- Write a New Post ---" << endl; 
        cout << "What is on your mind? -> "; 
        
        cin.ignore(); 
        getline(cin, postContent); 

        if (postContent.empty()) { 
            cout << "❌ You cannot post an empty message!" << endl; 
            return;
        }

        try { 
            sql::Statement* stm = dbConn->createStatement(); 
            
            for (int i = 0; i < postContent.length(); i++) { 
                if (postContent[i] == '\'') postContent[i] = '`'; 
            }

            string insertPost = "INSERT INTO Posts (username, content) VALUES ('" + loggedInUsername + "', '" + postContent + "')";
            stm->execute(insertPost); 

            string actionMsg = "Created a post: " + postContent; 
            string logQuery = "INSERT INTO ActivityHistory (username, action) VALUES ('" + loggedInUsername + "', '" + actionMsg + "')";
            stm->execute(logQuery); 
            
            string updateScore = "UPDATE Users SET postCount = postCount + 1 WHERE username = '" + loggedInUsername + "'";
            stm->execute(updateScore); 
            
            cout << "✅ Post published successfully!" << endl; 

            delete stm; // Free up memory
        } catch (sql::SQLException& e) { 
            cout << "SQL Error: " << e.what() << endl; 
        }
    }

  
    void viewOldPosts(const string& loggedInUsername) { 
        cout << "\n--- Your Previous Posts ---" << endl; 

        try { 
            sql::Statement* stm = dbConn->createStatement(); 
            
    
            string query = "SELECT content, post_time FROM Posts WHERE username = '" + loggedInUsername + "' ORDER BY post_time DESC";
            sql::ResultSet* res = stm->executeQuery(query); 
            
            bool hasPosts = false; 


            while (res->next()) { 
                hasPosts = true; 
                string timeSent = res->getString("post_time"); 
                string content = res->getString("content"); 
     
                cout << "[" << timeSent << "]" << endl; 
                cout << "📝 " << content << endl; 
                cout << "-----------------------------------" << endl; 
            }

            if (!hasPosts) {
                cout << "📭 You haven't made any posts yet." << endl;
            }

            delete res; 
            delete stm;
        } catch (sql::SQLException& e) { 
            cout << "SQL Error: " << e.what() << endl; 
        }
    }

public: 
    PostSystem(sql::Connection* connection) : dbConn(connection) {} 


    void execute(const string& loggedInUsername) { 
        if (!dbConn) return; 

        int choice; 
        
        do {
            cout << "\n===============================" << endl; 
            cout << "|      POST MANAGEMENT        |" << endl; 
            cout << "===============================" << endl; 
            cout << "| 1. Create a New Post        |" << endl; 
            cout << "| 2. View My Old Posts        |" << endl; 
            cout << "| 3. Go Back                  |" << endl; 
            cout << "===============================" << endl; 
            cout << "Enter your choice: "; 
            cin >> choice; 

            switch (choice) { 
                case 1: 
                    createPost(loggedInUsername); 
                    break; 
                case 2: 
                    viewOldPosts(loggedInUsername); 
                    break; 
                case 3: 
                    cout << "Returning to User Panel..." << endl; 
                    break; 
                default: 
                    cout << "Invalid choice. Please try again." << endl; 
            }
        } while (choice != 3); 
    }
}; 