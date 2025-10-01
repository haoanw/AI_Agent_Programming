#include "calculator.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QGridLayout>
#include <cmath>

Calculator::Calculator(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    display = new QLineEdit("0", this);
    display->setReadOnly(true);
    display->setAlignment(Qt::AlignRight);
    display->setMaxLength(15);
    mainLayout->addWidget(display);

    QGridLayout *buttonLayout = new QGridLayout;

    // Top row: sqrt, square, clear, divide
    QPushButton *sqrtButton = new QPushButton("√", this);
    buttonLayout->addWidget(sqrtButton, 0, 0);
    connect(sqrtButton, &QPushButton::clicked, this, &Calculator::sqrtClicked);

    QPushButton *squareButton = new QPushButton("x²", this);
    buttonLayout->addWidget(squareButton, 0, 1);
    connect(squareButton, &QPushButton::clicked, this, &Calculator::squareClicked);

    QPushButton *clearButton = new QPushButton("C", this);
    buttonLayout->addWidget(clearButton, 0, 2);
    connect(clearButton, &QPushButton::clicked, this, &Calculator::clearClicked);

    QPushButton *divButton = new QPushButton("/", this);
    buttonLayout->addWidget(divButton, 0, 3);
    connect(divButton, &QPushButton::clicked, this, &Calculator::operatorClicked);

    // Digits and operators
    QStringList digitButtons{"7", "8", "9", "4", "5", "6", "1", "2", "3", "0"};
    int pos = 0;
    for (int row = 1; row <= 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            if (pos < digitButtons.size()) {
                QPushButton *button = new QPushButton(digitButtons[pos], this);
                buttonLayout->addWidget(button, row, col);
                connect(button, &QPushButton::clicked, this, &Calculator::digitClicked);
                ++pos;
            }
        }
    }

    // Operators: x, -, +
    QPushButton *mulButton = new QPushButton("x", this);
    buttonLayout->addWidget(mulButton, 1, 3);
    connect(mulButton, &QPushButton::clicked, this, &Calculator::operatorClicked);

    QPushButton *subButton = new QPushButton("-", this);
    buttonLayout->addWidget(subButton, 2, 3);
    connect(subButton, &QPushButton::clicked, this, &Calculator::operatorClicked);

    QPushButton *addButton = new QPushButton("+", this);
    buttonLayout->addWidget(addButton, 3, 3);
    connect(addButton, &QPushButton::clicked, this, &Calculator::operatorClicked);

    // Bottom row: 0, =
    QPushButton *zeroButton = new QPushButton("0", this);
    buttonLayout->addWidget(zeroButton, 4, 0, 1, 2);
    connect(zeroButton, &QPushButton::clicked, this, &Calculator::digitClicked);

    QPushButton *equalsButton = new QPushButton("=", this);
    buttonLayout->addWidget(equalsButton, 4, 2, 1, 2);
    connect(equalsButton, &QPushButton::clicked, this, &Calculator::equalsClicked);

    mainLayout->addLayout(buttonLayout);
    setLayout(mainLayout);
}

void Calculator::digitClicked() {
    QPushButton *clickedButton = qobject_cast<QPushButton *>(sender());
    QString digitValue = clickedButton->text();
    if (display->text() == "0" || waitingForOperand) {
        display->setText(digitValue);
        waitingForOperand = false;
    } else {
        display->setText(display->text() + digitValue);
    }
}

void Calculator::operatorClicked() {
    QPushButton *clickedButton = qobject_cast<QPushButton *>(sender());
    QString clickedOperator = clickedButton->text();

    double operand = display->text().toDouble();
    if (!pendingOperator.isEmpty()) {
        if (pendingOperator == "+")
            leftOperand += operand;
        else if (pendingOperator == "-")
            leftOperand -= operand;
        else if (pendingOperator == "x")
            leftOperand *= operand;
        else if (pendingOperator == "/")
            leftOperand = operand == 0 ? 0 : leftOperand / operand;
        display->setText(QString::number(leftOperand));
    } else {
        leftOperand = operand;
    }
    pendingOperator = clickedOperator;
    waitingForOperand = true;
}

void Calculator::equalsClicked() {
    double operand = display->text().toDouble();
    if (!pendingOperator.isEmpty()) {
        if (pendingOperator == "+")
            leftOperand += operand;
        else if (pendingOperator == "-")
            leftOperand -= operand;
        else if (pendingOperator == "x")
            leftOperand *= operand;
        else if (pendingOperator == "/")
            leftOperand = operand == 0 ? 0 : leftOperand / operand;
        display->setText(QString::number(leftOperand));
        pendingOperator.clear();
    }
    waitingForOperand = true;
}

void Calculator::clearClicked() {
    leftOperand = 0;
    pendingOperator.clear();
    display->setText("0");
    waitingForOperand = true;
}

void Calculator::squareClicked() {
    double value = display->text().toDouble();
    value = value * value;
    display->setText(QString::number(value));
    waitingForOperand = true;
}

void Calculator::sqrtClicked() {
    double value = display->text().toDouble();
    if (value < 0) {
        display->setText("Error");
    } else {
        value = std::sqrt(value);
        display->setText(QString::number(value));
    }
    waitingForOperand = true;
}