#ifndef EDITTABLE_H
#define EDITTABLE_H

#include "DatabaseConnector.h"

#include <QWidget>
#include <QMessageBox>
#include <QStandardItemModel>

namespace Ui {
class edittable;
}

class edittable : public QWidget
{
    Q_OBJECT

public:
    explicit edittable(DatabaseConnector* dbConnector, QWidget *parent = nullptr);
    ~edittable();

    void setupModel(const QString& tableName);
    void loadData();

private:
    Ui::edittable *ui;
    DatabaseConnector* dbConnector;
    QString m_tableName;
    QStandardItemModel *model;

public slots:
    void addRow();
    void deleteRow();
};

#endif // EDITTABLE_H
