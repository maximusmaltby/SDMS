#include "edittable.h"
#include "ui_edittable.h"

edittable::edittable(DatabaseConnector* dbConnector, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::edittable)
    , dbConnector(dbConnector)
{
    ui->setupUi(this);

    connect(ui->addRowButton, &QPushButton::clicked, this, &edittable::addRow);
    connect(ui->deleteRowButton, &QPushButton::clicked, this, &edittable::deleteRow);

}

#include <QStandardItemModel>

void edittable::setupModel(const QString& tableName) {
    m_tableName = tableName;

    std::string sqlQuery = "SELECT * FROM " + tableName.toStdString(); // Safe if tableName is sanitized
    SAString querySA(sqlQuery.c_str()); // Convert std::string to SAString

    auto *model = new QStandardItemModel(this);
    SACommand select(&dbConnector->getConnection(), querySA); // Use SAString directly

    try {
        select.Execute();

        // Setup headers based on the number of fields
        for (int i = 0; i < select.FieldCount(); ++i) {
            model->setHorizontalHeaderItem(i, new QStandardItem(QString::fromStdString(select.Field(i+1).Name().GetMultiByteChars())));
        }

        // Fetch rows and populate the model
        int row = 0;
        while (select.FetchNext()) {
            QList<QStandardItem*> rowData;
            for (int i = 0; i < select.FieldCount(); ++i) {
                rowData.append(new QStandardItem(QString::fromStdString(select[i + 1].asString().GetMultiByteChars())));
            }
            model->insertRow(row++, rowData);
        }
        ui->tableView->setModel(model);
    } catch (SAException &e) {
        QMessageBox::critical(this, "Database Error", QString::fromStdString(e.ErrText().GetMultiByteChars()));
    }
}

void edittable::addRow() {
    if (dbConnector->addRowToTable(m_tableName.toStdString())) {
        setupModel(m_tableName); // Reload data
    } else {
        QMessageBox::warning(this, "Error", "Failed to add row.");
    }
}

void edittable::deleteRow() {
    auto selectionModel = ui->tableView->selectionModel();
    if (selectionModel->hasSelection()) {
        int rowIndex = selectionModel->selectedRows().first().row();
        // Retrieve the primary key from the hidden column
        QVariant primaryKey = model->item(rowIndex, 0)->text(); // Assuming primary key is stored as text

        if (dbConnector->deleteRowFromTable(m_tableName.toStdString(), primaryKey.toInt())) {
            setupModel(m_tableName); // Reload data
        } else {
            QMessageBox::warning(this, "Error", "Failed to delete row.");
        }
    } else {
        QMessageBox::warning(this, "Selection Required", "Please select a row to delete.");
    }
}


edittable::~edittable()
{
    delete ui;
}
