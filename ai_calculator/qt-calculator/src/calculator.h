#pragma once

#include <QWidget>
#include <QLineEdit>

class Calculator : public QWidget
{
    Q_OBJECT

public:
    explicit Calculator(QWidget *parent = nullptr);


private slots:
    void digitClicked();
    void operatorClicked();
    void equalsClicked();
    void clearClicked();
    void squareClicked();
    void sqrtClicked();

private:
    QLineEdit *display;
    double leftOperand = 0;
    QString pendingOperator;
    bool waitingForOperand = true;
};