#ifndef SERVERSELECTION_H
#define SERVERSELECTION_H

#include "servertype.h"
#include "DatabaseConnector.h"

#include <QWidget>

namespace Ui {
class serverselection;
}

class serverselection : public QWidget
{
    Q_OBJECT

public:
    explicit serverselection(DatabaseConnector* dbConnector, QWidget *parent = nullptr);
    ~serverselection();

private:
    Ui::serverselection *ui;
    DatabaseConnector* dbConnector;

signals:
    void loginScreen();
    void previousScreen();
    void serverTypeSelected(ServerType type);
};

#endif // SERVERSELECTION_H
