#include "login.h"
#include "ui_login.h"

#include <QMessageBox>

login::login(DatabaseConnector* dbConnector, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::login)
    , dbConnector(dbConnector)
{
    ui->setupUi(this);

    connect(ui->backButton, &QPushButton::clicked, this, &login::previousScreen);

    connect(ui->connectButton, &QPushButton::clicked, this, [this]() {
        std::string server = ui->serverInput->text().toStdString();
        std::string databaseName = ui->databaseInput->text().toStdString();
        std::string username = ui->usernameInput->text().toStdString();
        std::string password = ui->passwordInput->text().toStdString();

        this->dbConnector->setCredentials(dbType, server, username, password);

        if (this->dbConnector->connectToDatabase(dbType, server, databaseName, username, password)) {
            QMessageBox::information(this, "Connection", "Connected to database successfully.");
            if (databaseName.empty()) {
                emit selectDatabaseScreen();
            } else {
                emit connectedMenuScreen();
            }
        } else {
            QMessageBox::critical(this, "Connection", "Failed to connect to database.");
        }
    });
}


login::~login()
{
    delete ui;
}

void login::setServerType(ServerType type)
{
    serverType = type;
    switch (serverType) {
    case ServerType::MySQL:
        dbType = "MySQL";
        break;
    case ServerType::PostgreSQL:
        dbType = "PostgreSQL";
        break;
    case ServerType::SQLServer:
        dbType = "SQLServer";
        break;
    }
}
