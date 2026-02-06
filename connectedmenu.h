#ifndef CONNECTEDMENU_H
#define CONNECTEDMENU_H

#include "DatabaseConnector.h"
#include <QWidget>

namespace Ui {
class connectedmenu;
}

class connectedmenu : public QWidget
{
    Q_OBJECT

public:
    explicit connectedmenu(DatabaseConnector* dbConnector, QWidget *parent = nullptr);
    ~connectedmenu();

    void populateTableList();

public slots:
    void updateButtonStates();

private slots:
    void on_createTableButton_clicked();
    void on_editTableButton_clicked();
    void on_deleteTableButton_clicked();
    void on_logoutButton_clicked();

private:
    Ui::connectedmenu *ui;
    DatabaseConnector* dbConnector;
    void createTable(const QString& tableName);

signals:
    void editTableScreen(const QString& tableName);
    void returnToStart();
};

#endif // CONNECTEDMENU_H
