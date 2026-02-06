#include <QIcon>

#include "mainwindow.h"
#include "start.h"
#include "serverselection.h"
#include "login.h"
#include "selectdatabase.h"
#include "servertype.h"
#include "connectedmenu.h"
#include "edittable.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("SDMS");

    dbConnector = new DatabaseConnector();

    start* startScreen = new start(this);
    ui->stackedWidget->addWidget(startScreen);

    serverselection* serverSelectionScreen = new serverselection(dbConnector, this);
    ui->stackedWidget->addWidget(serverSelectionScreen);

    login* loginScreen = new login(dbConnector, this);
    ui->stackedWidget->addWidget(loginScreen);

    selectdatabase* selectDatabaseScreen = new selectdatabase(dbConnector, this);
    ui->stackedWidget->addWidget(selectDatabaseScreen);

    connectedmenu* connectedMenuScreen = new connectedmenu(dbConnector, this);
    ui->stackedWidget->addWidget(connectedMenuScreen);

    edittable* editTableScreen = new edittable(dbConnector, this);
    ui->stackedWidget->addWidget(editTableScreen);

    ui->stackedWidget->setCurrentWidget(startScreen);

    connect(startScreen, &start::serverSelectionScreen, this, [this, serverSelectionScreen]() {
        ui->stackedWidget->setCurrentWidget(serverSelectionScreen);
    });

    connect(serverSelectionScreen, &serverselection::loginScreen, this, [this, loginScreen]() {
        ui->stackedWidget->setCurrentWidget(loginScreen);
    });

    connect(serverSelectionScreen, &serverselection::previousScreen, this, [this, startScreen]() {
        ui->stackedWidget->setCurrentWidget(startScreen);
    });

    connect(serverSelectionScreen, &serverselection::serverTypeSelected, this, [this, loginScreen](ServerType type) {
        loginScreen->setServerType(type);
    });

    connect(loginScreen, &login::connectedMenuScreen, this, [this, connectedMenuScreen]() {
        ui->stackedWidget->setCurrentWidget(connectedMenuScreen);
        connectedMenuScreen->populateTableList();
    });

    connect(loginScreen, &login::selectDatabaseScreen, this, [this, selectDatabaseScreen]() {
        ui->stackedWidget->setCurrentWidget(selectDatabaseScreen);
        selectDatabaseScreen->populateDatabaseList();
    });

    connect(loginScreen, &login::previousScreen, this, [this, serverSelectionScreen]() {
        ui->stackedWidget->setCurrentWidget(serverSelectionScreen);
    });

    connect(connectedMenuScreen, &connectedmenu::editTableScreen, this, [this, editTableScreen](const QString& tableName) {
        editTableScreen->setupModel(tableName);
        ui->stackedWidget->setCurrentWidget(editTableScreen);
    });

    connect(connectedMenuScreen, &connectedmenu::returnToStart, this, [this, startScreen]() {
        ui->stackedWidget->setCurrentWidget(startScreen);
    });

    connect(selectDatabaseScreen, &selectdatabase::returnToStart, this, [this, startScreen]() {
        ui->stackedWidget->setCurrentWidget(startScreen);
    });

    connect(selectDatabaseScreen, &selectdatabase::connectedMenuScreen, this, [this, connectedMenuScreen]() {
        ui->stackedWidget->setCurrentWidget(connectedMenuScreen);
        connectedMenuScreen->populateTableList();
    });


}


MainWindow::~MainWindow()
{
    delete ui;
}
