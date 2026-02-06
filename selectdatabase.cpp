#include "selectdatabase.h"
#include "ui_selectdatabase.h"

selectdatabase::selectdatabase(DatabaseConnector* dbConnector, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::selectdatabase)
    , dbConnector(dbConnector)
{
    ui->setupUi(this);

    connect(ui->listWidgetDatabases, &QListWidget::itemSelectionChanged, this, &selectdatabase::updateButtonStates);
    connect(ui->logoutButton, &QPushButton::clicked, this, &selectdatabase::on_logoutButton_clicked);
    connect(ui->databaseConnectButton, &QPushButton::clicked, this, &selectdatabase::on_databaseConnectButton_clicked);
}

selectdatabase::~selectdatabase()
{
    delete ui;
}

void selectdatabase::populateDatabaseList() {
    auto databaseNames = dbConnector->getDatabaseNames();
    ui->listWidgetDatabases->clear();
    for (const auto& databaseName : databaseNames) {
        ui->listWidgetDatabases->addItem(QString::fromStdString(databaseName));
    }
}

void selectdatabase::updateButtonStates() {
    bool isSelected = !ui->listWidgetDatabases->selectedItems().isEmpty();
    ui->databaseConnectButton->setEnabled(isSelected);
}

void selectdatabase::on_logoutButton_clicked() {
    dbConnector->disconnectFromDatabase();
    emit returnToStart();
}


void selectdatabase::on_databaseConnectButton_clicked() {
    if (auto selectedItem = ui->listWidgetDatabases->currentItem()) {
        QString databaseName = selectedItem->text();

        dbConnector->disconnectFromDatabase();

        std::string dbType = dbConnector->getDbType();
        std::string server = dbConnector->getServer();
        std::string username = dbConnector->getUsername();
        std::string password = dbConnector->getPassword();

        if (dbConnector->connectToDatabase(dbType, server, databaseName.toStdString(), username, password)) {
            emit connectedMenuScreen();
        } else {
        }
    }
}
