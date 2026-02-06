#include "start.h"
#include "ui_start.h"

#include <QPixmap>

start::start(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::start)
{
    ui->setupUi(this);

    connect(ui->continueButton, &QPushButton::clicked, this, &start::serverSelectionScreen);
}

start::~start()
{
    delete ui;
}
