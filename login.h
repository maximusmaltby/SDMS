#ifndef LOGIN_H
#define LOGIN_H

#include "DatabaseConnector.h"
#include "servertype.h"

#include <QWidget>

namespace Ui {
class login;
}

class login : public QWidget
{
    Q_OBJECT

public:
    explicit login(DatabaseConnector* dbConnector, QWidget *parent = nullptr);
    ~login();

    void setServerType(ServerType type);

private:
    Ui::login *ui;
    std::string dbType;
    DatabaseConnector* dbConnector;
    ServerType serverType;

signals:
    void previousScreen();
    void connectedMenuScreen();
    void selectDatabaseScreen();
};



#endif // LOGIN_H
