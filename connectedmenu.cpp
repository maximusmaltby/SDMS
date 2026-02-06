#include "connectedmenu.h"
#include "ui_connectedmenu.h"

#include <QMessageBox>
#include <QInputDialog>

connectedmenu::connectedmenu(DatabaseConnector* dbConnector, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::connectedmenu)
    , dbConnector(dbConnector)
{
    ui->setupUi(this);

    connect(ui->listWidgetTables, &QListWidget::itemSelectionChanged, this, &connectedmenu::updateButtonStates);
    connect(ui->createTableButton, &QPushButton::clicked, this, &connectedmenu::on_createTableButton_clicked);
    connect(ui->editTableButton, &QPushButton::clicked, this, &connectedmenu::on_editTableButton_clicked);
    connect(ui->deleteTableButton, &QPushButton::clicked, this, &connectedmenu::on_deleteTableButton_clicked);
    connect(ui->logoutButton, &QPushButton::clicked, this, &connectedmenu::on_logoutButton_clicked);

}

connectedmenu::~connectedmenu()
{
    delete ui;
}

void connectedmenu::populateTableList() {
    auto tableNames = dbConnector->getTableNames();
    ui->listWidgetTables->clear();
    for (const auto& tableName : tableNames) {
        ui->listWidgetTables->addItem(QString::fromStdString(tableName));
    }
}

void connectedmenu::updateButtonStates() {
    bool isSelected = !ui->listWidgetTables->selectedItems().isEmpty();
    ui->editTableButton->setEnabled(isSelected);
    ui->deleteTableButton->setEnabled(isSelected);
}

void connectedmenu::createTable(const QString& tableName) {
    std::string createStatement = "CREATE TABLE " + tableName.toStdString() + " (id INT PRIMARY KEY);";
    if (dbConnector->createTable(createStatement)) {
        QMessageBox::information(this, "Success", "Table '" + tableName + "' created successfully.");
        populateTableList();
    } else {
        QMessageBox::warning(this, "Error", "Failed to create table '" + tableName + "'.");
    }
}

void connectedmenu::on_createTableButton_clicked() {
    ui->createTableButton->setEnabled(false);

    bool ok;
    QString tableName = QInputDialog::getText(this, tr("Create Table"),
                                              tr("Table Name:"), QLineEdit::Normal,
                                              "", &ok);
    if (ok && !tableName.isEmpty()) {
        createTable(tableName);
    }

    ui->createTableButton->setEnabled(true);
}

void connectedmenu::on_editTableButton_clicked() {
    if (auto selectedItem = ui->listWidgetTables->currentItem()) {
        QString tableName = selectedItem->text();
        emit editTableScreen(tableName);
    }
}

void connectedmenu::on_deleteTableButton_clicked() {
    if (auto selectedItem = ui->listWidgetTables->currentItem()) {
        QString tableName = selectedItem->text();
        QMessageBox::StandardButton confirm = QMessageBox::question(this, "Confirm Deletion", "Delete table " + tableName + "?", QMessageBox::Yes|QMessageBox::No);
        if (confirm == QMessageBox::Yes) {
            dbConnector->deleteTable(tableName.toStdString());
            populateTableList();
        }
    }
}

void connectedmenu::on_logoutButton_clicked() {
    dbConnector->disconnectFromDatabase();
    emit returnToStart();
}
