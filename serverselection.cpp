#include "serverselection.h"
#include "ui_serverselection.h"

serverselection::serverselection(DatabaseConnector* dbConnector, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::serverselection)
    , dbConnector(dbConnector)
{
    ui->setupUi(this);

    connect(ui->backButton, &QPushButton::clicked, this, &serverselection::previousScreen);

    connect(ui->MySQLButton, &QPushButton::clicked, this, [this]() {
        this->dbConnector->setDbType("MySQL");
        emit serverTypeSelected(ServerType::MySQL);
        emit loginScreen();
    });

    connect(ui->OracleButton, &QPushButton::clicked, this, [this]() {
        this->dbConnector->setDbType("PostgreSQL");
        emit serverTypeSelected(ServerType::PostgreSQL);
        emit loginScreen();
    });

    connect(ui->SQLServerButton, &QPushButton::clicked, this, [this]() {
        this->dbConnector->setDbType("SQLServer");
        emit serverTypeSelected(ServerType::SQLServer);
        emit loginScreen();
    });
}

serverselection::~serverselection()
{
    delete ui;
}
