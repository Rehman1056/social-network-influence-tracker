#pragma once // Prevents the header from being included multiple times

#include <iostream>
#include <string>

#include <mysql_driver.h> // c++ into sql
#include <mysql_connection.h> // connection between c++ and sql
#include <cppconn/exception.h> // tells what error is it 

using namespace std;
using namespace sql;

class DatabaseConnection {
private:
    Connection *con;

public:
    DatabaseConnection() : con(nullptr) {}

    ~DatabaseConnection() {
        if (con) {
            delete con;
        }
    }

    bool connect(string host, string user, string password, string dbName) {
        try {
          
            mysql::MySQL_Driver *driver; 
            driver = mysql::get_mysql_driver_instance();
            
            con = driver->connect("tcp://" + host + ":3306", user, password);
            con->setSchema(dbName);
            return true;
            
        } catch (SQLException &e) {
            cout << "Database connection failed!\n";
            cout << "Error: " << e.what() << "\n";
            return false;
        }
    }

    Connection* getConnection() {
        return con;
    }
};