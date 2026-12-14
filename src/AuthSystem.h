#pragma once

#include <iostream>
#include <string>

using namespace std;

#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

#include "DatabaseConnection.h"
#include "FollowUser.h"
#include "ViewProfile.h"
#include "SearchUser.h"
#include "FriendSuggestion.h"
#include "CircularQueue.h"
#include "ActivitySystem.h"
#include "ViewAllUsers.h"
#include "TopInfluencers.h"
#include "TrendingPredictions.h"
#include "Graph.h"
#include "NotificationSystem.h"
#include "MessagingSystem.h" 
#include "InfluenceScore.h"
#include "MyInfluenceScore.h"
#include "PostSystem.h"

class AuthSystem {
private:
    sql::Connection *dbConn;

    void showAdminPanel() {
        int choice;
        do {
            cout << "\n====================================================\n";
            cout << "| ADMIN PANEL                                      |\n";
            cout << "====================================================\n";
            cout << "| 1. View All Users                                |\n";
            cout << "| 2. View Top 10 Influential Users                 |\n";
            cout << "| 3. View Trending User Predictions                |\n";
            cout << "| 4. View Network Statistics                       |\n";
            cout << "| 5. View BST Tree (Influence Scores)              |\n";
            cout << "| 6. Back to Main Menu                             |\n";
            cout << "====================================================\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch(choice) {
                case 1: { 
                    ViewAllUsers viewer(dbConn);
                    viewer.execute();
                    break;
                }
                case 2: { 
                    TopInfluencers topUsers(dbConn);
                    topUsers.execute();
                    break;
                }
                case 3: { 
                    TrendingPredictions trends(dbConn);
                    trends.execute();
                    break;
                }
                case 4: { 
                    Graph networkGraph(dbConn);
                    networkGraph.buildGraphFromDatabase();
                    networkGraph.printGraph();
                    break; 
                }
               case 5: { 
                    InfluenceScore scoreSystem(dbConn);
                    scoreSystem.execute();
                     break;
                }
                case 6: { 
                   cout << "Returning to Main Menu...\n"; 
                    break;                
                }
                default: 
                    cout << "Invalid choice. Please try again.\n";
            }
        } while (choice != 6);
    }

    void showUserPanel(string loggedInUsername) {
        int choice;
        do {    
            cout << "\n====================================================\n";
            cout << "| USER PANEL                                       |\n";
            cout << "====================================================\n";
            cout << "Hello, " << loggedInUsername << "!\n";
            cout << "----------------------------------------------------\n";
            cout << "| 1.  Follow a User                                |\n";
            cout << "| 2.  View My Profile                              |\n";
            cout << "| 3.  Message a Friend                             |\n";
            cout << "| 4.  Search User by Name                          |\n";
            cout << "| 5.  View Friend Suggestions                      |\n";
            cout << "| 6.  View My Notifications                        |\n";
            cout << "| 7.  View My Activity History                     |\n";
            cout << "| 8.  Undo Last Action                             |\n";
            cout << "| 9.  View My Influence Score                      |\n";      
            cout << "| 10. Manage My Posts                              |\n";    
            cout << "| 11. Back to Main Menu                            |\n";
            cout << "====================================================\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch(choice) {
                case 1: { 
                    FollowUser follower(dbConn); // passing connection to constructor 
                    follower.execute(loggedInUsername);
                    break;
                }
                case 2: { 
                    ViewProfile viewer(dbConn);
                    viewer.execute(loggedInUsername); 
                    break;
                }
                case 3: { 
                    MessagingSystem messenger(dbConn); 
                    messenger.execute(loggedInUsername); 
                    break; 
                }  
                 
                case 4: { 
                     SearchUser searcher(dbConn);
                     searcher.execute();
                    break;
                }
                case 5: { 
                    FriendSuggestion suggestor(dbConn);
                    suggestor.execute(loggedInUsername);
                    break;
                }
                case 6: { 
                   NotificationSystem notifSys(dbConn);
                    notifSys.viewAndClearNotifications(loggedInUsername);
                    break;
                }
                case 7: { 
                     ActivitySystem actSys(dbConn);
                    actSys.viewHistory(loggedInUsername);
                    break;
                }
                case 8: { 
                   ActivitySystem actSys(dbConn);
                    actSys.undoLastAction(loggedInUsername);
                    break;
                }
                case 9: { 
                      MyInfluenceScore scoreChecker(dbConn);
                      scoreChecker.execute(loggedInUsername);
                    break;
                }
                case 10: { 
                    PostSystem posts(dbConn);
                    posts.execute(loggedInUsername);
                    break;
                }
              case 11: { 
                  cout << "Logging out and returning to Main Menu...\n"; 
                    break;
                }
                   
                default: 
                    cout << "Invalid choice. Please try again.\n";
            }
        } while (choice != 11);
    }

public:
    AuthSystem(sql::Connection *connection) {
        dbConn = connection;
    }

    void registerUser() {
        if (!dbConn) {
            cout << "Error: No database connection available.\n";
            return;
        }

        string name, username, password, confirmPassword;

        cout << "Enter your Name: ";
        cin >> name; 
        cout << "Choose a Username: ";
        cin >> username;
        cout << "Enter a Password: ";
        cin >> password;
        cout << "Confirm your Password: ";
        cin >> confirmPassword;

        if (password != confirmPassword) {
             cout << "Error: Passwords do not match. Please try again.\n";
            return; 
        }

        try {
            sql::Statement *stm = dbConn->createStatement(); 
            string query = "INSERT INTO Users (name, username, password, role) VALUES ('" + name + "', '" + username + "', '" + password + "', 'user')";
            stm->execute(query);
            cout << "Registration Successful! You can now log in.\n";
            delete stm;
        } catch (sql::SQLException &e) {
            cout << "Error: Registration failed.\n";
            cout << "SQL Error: " << e.what() << "\n";
        }
    }

    void loginUser() {
        if (!dbConn) {
            cout << "Error: No database connection available.\n";
            return;
        }

        string username, password;

        cout << "Enter Username: ";
        cin >> username;
        cout << "Enter Password: ";
        cin >> password;

        try {
            sql::Statement *stm = dbConn->createStatement(); 
            string query = "SELECT role FROM Users WHERE username = '" + username + "' AND password = '" + password + "'"; 
            sql::ResultSet *res = stm->executeQuery(query);
            
            if (res->next()) {
                string role = res->getString("role"); 
                cout << "Login Successful!\n";

                if (role == "admin") {
                    showAdminPanel();
                } else {
                    showUserPanel(username);
                }
            } else {
                cout << "Error: Invalid Username or Password.\n";
            }
            
            delete res;
            delete stm;
        } catch (sql::SQLException &e) {
            cout << "Database Query Error.\n";
            cout << "SQL Error: " << e.what() << "\n";
        }
    }
};