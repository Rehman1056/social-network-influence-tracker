#include <iostream>

#include "DatabaseConnection.h"
#include "AuthSystem.h"

using namespace std;

int main() {
    DatabaseConnection db;
       
    if (!db.connect("localhost", "root", "Abdul.1056", "influence")) {
        cout << "Exiting program due to connection failure." << endl;
        return 1; 
    }

    cout << "Connected to Database Successfully!" << endl;

    AuthSystem auth(db.getConnection());

    int choice;

    do {
        cout << "\n============================================" << endl;
        cout << "|  SOCIAL NETWORK INFLUENCE TRACKER        |" << endl;
        cout << "============================================" << endl;
        cout << "| 1. Login                                 |" << endl;
        cout << "| 2. Register                              |" << endl;
        cout << "| 3. Exit                                  |" << endl;
        cout << "============================================" << endl;
        cout << "Enter your choice: ";
        
        cin >> choice;

        if (choice == 1) {
            auth.loginUser();
        } 
        else if (choice == 2) {
            auth.registerUser();
        } 
        else if (choice == 3) {
            cout << "Exiting the system. Goodbye!" << endl;
        } 
        else {
            cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 3);

    return 0; 
}