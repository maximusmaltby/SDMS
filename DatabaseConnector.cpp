#include "DatabaseConnector.h"
#include <iostream>

DatabaseConnector::DatabaseConnector() {
}

DatabaseConnector::~DatabaseConnector() {
    if (conn.isConnected()) {
        conn.Disconnect();
        std::cout << "Database disconnected successfully" << std::endl;
    }
}

bool DatabaseConnector::connectToDatabase(const std::string& dbType, const std::string& server, const std::string& databaseName, const std::string& userName, const std::string& password) {
    try {
        if (dbType == "MySQL") {
            std::string connectionString = server + "@" + databaseName;
            conn.Connect(connectionString.c_str(), userName.c_str(), password.c_str(), SA_MySQL_Client);
        } else if (dbType == "Oracle") {
            std::string connectionString = "//" + server + "/" + databaseName;
            conn.Connect(connectionString.c_str(), userName.c_str(), password.c_str(), SA_Oracle_Client);
        } else if (dbType == "PostgreSQL") {
            std::string connectionString = "host=" + server + " dbname=" + databaseName + " user=" + userName + " password=" + password;
            conn.Connect(connectionString.c_str(), "", "", SA_PostgreSQL_Client);
        } else {
            std::cerr << "Unsupported database type." << std::endl;
            return false;
        }

        std::cout << "Connected to " << dbType << " database successfully" << std::endl;
        return true;
    } catch (SAException &e) {
        // Error handling
        std::cerr << "Error occurred: " << e.ErrText().GetMultiByteChars() << std::endl;
        return false;
    }
}




void DatabaseConnector::disconnectFromDatabase() {
    if (conn.isConnected()) {
        conn.Disconnect();
        std::cout << "Disconnected from the database" << std::endl; }
}

SAConnection& DatabaseConnector::getConnection() {
    return conn;
}

void DatabaseConnector::setCredentials(const std::string& dbType, const std::string& server, const std::string& username, const std::string& password) {
    this->dbType = dbType;
    this->server = server;
    this->username = username;
    this->password = password;
}

void DatabaseConnector::setDbType(const std::string& dbType) {
    this->dbType = dbType;
}

std::string DatabaseConnector::getDbType() const {
    return dbType;
}

std::string DatabaseConnector::getServer() const {
    return server;
}

std::string DatabaseConnector::getUsername() const {
    return username;
}

std::string DatabaseConnector::getPassword() const {
    return password;
}

std::vector<std::string> DatabaseConnector::getDatabaseNames() {
    std::vector<std::string> databaseNames;
    try {
        SACommand cmd(&conn, _TSA("SHOW DATABASES"));
        cmd.Execute();
        while (cmd.FetchNext()) {
            databaseNames.push_back(cmd[1].asString().GetMultiByteChars());
        }
    } catch (SAException &e) {
        std::cerr << "Error fetching database names: " << e.ErrText().GetMultiByteChars() << std::endl;
    }
    return databaseNames;
}


std::vector<std::string> DatabaseConnector::getTableNames() {
    std::vector<std::string> tableNames;
    try {
        SACommand cmd(&conn, _TSA("SHOW TABLES"));
        cmd.Execute();
        while (cmd.FetchNext()) {
            tableNames.push_back(cmd[1].asString().GetMultiByteChars());
        }
    } catch (SAException &e) {
        // Handle any errors
        std::cerr << "Error fetching table names: " << e.ErrText().GetMultiByteChars() << std::endl;
    }
    return tableNames;
}

void DatabaseConnector::deleteTable(const std::string& tableName) {
    try {
        if (!conn.isConnected()) {
            std::cerr << "Database is not connected." << std::endl;
            return;
        }

        std::string sqlStatement = "DROP TABLE " + tableName + ";";

        SACommand cmd(&conn);
        cmd.setCommandText(sqlStatement.c_str());
        cmd.Execute();

        std::cout << "Table '" << tableName << "' has been deleted successfully." << std::endl;
    } catch (SAException &e) {
        // Print error message
        std::cerr << "Error occurred while trying to delete table '" << tableName << "': " << e.ErrText().GetMultiByteChars() << std::endl;
    }
}

bool DatabaseConnector::createTable(const std::string& createStatement) {
    try {
        if (!conn.isConnected()) {
            std::cerr << "Database is not connected." << std::endl;
            return false;
        }

        SACommand cmd(&conn, createStatement.c_str());
        cmd.Execute();

        std::cout << "Table created successfully." << std::endl;
        return true;
    } catch (SAException& e) {
        std::cerr << "Error creating table: " << e.ErrText().GetMultiByteChars() << std::endl;
        return false;
    }
}

bool DatabaseConnector::addRowToTable(const std::string& tableName) {
    try {
        std::string command = "INSERT INTO " + tableName + " DEFAULT VALUES;";
        SACommand cmd(&conn, command.c_str());
        cmd.Execute();
        conn.Commit();
        return true;
    } catch (SAException &e) {
        std::cerr << "SQL Error: " << e.ErrText().GetMultiByteChars() << std::endl;
        return false;
    }
}


bool DatabaseConnector::deleteRowFromTable(const std::string& tableName, int primaryKey) {
    try {
        std::string command = "DELETE FROM " + tableName + " WHERE id = ?;";
        SACommand cmd(&conn, command.c_str());
        cmd << primaryKey;
        cmd.Execute();
        conn.Commit();
        return true;
    } catch (SAException &e) {
        std::cerr << "SQL Error: " << e.ErrText().GetMultiByteChars() << std::endl;
        return false;
    }
}

