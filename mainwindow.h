#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "edittable.h"
#include "servertype.h"
#include "DatabaseConnector.h"

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
    ServerType selectedServerType;

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    DatabaseConnector* dbConnector;
    ServerType currentServerType;
    edittable* editTableScreen;
    void showLoginScreen();
    void showConnectedMenuScreen();
};
#endif // MAINWINDOW_H
