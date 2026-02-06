#ifndef SELECTDATABASE_H
#define SELECTDATABASE_H

#include "DatabaseConnector.h"

#include <QWidget>

namespace Ui {
class selectdatabase;
}

class selectdatabase : public QWidget
{
    Q_OBJECT

public:
    explicit selectdatabase(DatabaseConnector* dbConnector, QWidget *parent = nullptr);
    ~selectdatabase();

    void populateDatabaseList();

public slots:
    void updateButtonStates();
    void on_logoutButton_clicked();

private:
    Ui::selectdatabase *ui;
    DatabaseConnector* dbConnector;

private slots:
    void on_databaseConnectButton_clicked();

signals:
    void returnToStart();
    void connectedMenuScreen();
};



#endif // SELECTDATABASE_H
