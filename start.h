#ifndef START_H
#define START_H

#include <QWidget>

namespace Ui {
class start;
}

class start : public QWidget
{
    Q_OBJECT

public:
    explicit start(QWidget *parent = nullptr);
    ~start();

private:
    Ui::start *ui;

signals:
    void serverSelectionScreen();
};

#endif // START_H
