#ifndef DATABASECONNECTOR_H
#define DATABASECONNECTOR_H

#include <SQLAPI.h>
#include <string>
#include <vector>

class DatabaseConnector {
public:
    DatabaseConnector();
    ~DatabaseConnector();

    bool connectToDatabase(const std::string& dbType, const std::string& server, const std::string& databaseName, const std::string& userName, const std::string& password);
    void disconnectFromDatabase();

    SAConnection& getConnection();

    std::vector<std::string> getTableNames();
    std::vector<std::string> getDatabaseNames();

    void deleteTable(const std::string& tableName);
    bool createTable(const std::string& createStatement);

    void setCredentials(const std::string& dbType, const std::string& server, const std::string& username, const std::string& password);

    std::string getDbType() const;
    std::string getServer() const;
    std::string getUsername() const;
    std::string getPassword() const;

    void setDbType(const std::string& dbType);

    bool addRowToTable(const std::string& tableName);
    bool deleteRowFromTable(const std::string& tableName, int rowId);

private:
    SAConnection conn;
    std::string server, databaseName, username, password, dbType;
};

#endif // DATABASECONNECTOR_H
