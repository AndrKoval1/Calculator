#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->textBrowser->clear();
    ui->textBrowser_2->setText("0");
    ui->textBrowser_2->setAlignment(Qt::AlignRight);
    ui->textBrowser->setAlignment(Qt::AlignRight);

    // Цифры 0-9
    QPushButton *numButtons[10] = {
        ui->Number_0, ui->Number_1, ui->Number_2, ui->Number_3, ui->Number_4,
        ui->Number_5, ui->Number_6, ui->Number_7, ui->Number_8, ui->Number_9
    };
    for (int i = 0; i < 10; ++i) {
        connect(numButtons[i], &QPushButton::clicked, this, &MainWindow::digitPressed);
    }

    // Основные операции
    connect(ui->Button_Plus,  &QPushButton::clicked, this, &MainWindow::operationPressed); // +
    connect(ui->Button_Minus, &QPushButton::clicked, this, &MainWindow::operationPressed); // -
    connect(ui->Button_Proz,  &QPushButton::clicked, this, &MainWindow::operationPressed); // *
    connect(ui->Button_Del,   &QPushButton::clicked, this, &MainWindow::operationPressed); // /

    // Вспомогательные кнопки
    connect(ui->Button_Desat,      &QPushButton::clicked, this, &MainWindow::dotPressed);    // .
    connect(ui->Button_plus_minus, &QPushButton::clicked, this, &MainWindow::signPressed);   // +/-
    connect(ui->Button_SQRT,       &QPushButton::clicked, this, &MainWindow::sqrtPressed);   // SQRT
    connect(ui->Button_Result,     &QPushButton::clicked, this, &MainWindow::equalsPressed); // =
    connect(ui->Button_Clear,      &QPushButton::clicked, this, &MainWindow::clearPressed);  // C
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::digitPressed()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    QString digitValue = button->text();
    QString currentText = ui->textBrowser_2->toPlainText();

    if (waitingForSecondNum || currentText == "0") {
        ui->textBrowser_2->setText(digitValue);
        waitingForSecondNum = false;
    } else {
        ui->textBrowser_2->setText(currentText + digitValue);
    }
    ui->textBrowser_2->setAlignment(Qt::AlignRight);
}

void MainWindow::dotPressed()
{
    if (waitingForSecondNum) {
        ui->textBrowser_2->setText("0.");
        waitingForSecondNum = false;
        ui->textBrowser_2->setAlignment(Qt::AlignRight);
        return;
    }

    QString currentText = ui->textBrowser_2->toPlainText();
    if (!currentText.contains('.')) {
        ui->textBrowser_2->setText(currentText + ".");
        ui->textBrowser_2->setAlignment(Qt::AlignRight);
    }
}

void MainWindow::signPressed()
{
    QString currentText = ui->textBrowser_2->toPlainText();
    double value = currentText.toDouble();

    if (value != 0.0) {
        value = -value;
        ui->textBrowser_2->setText(QString::number(value, 'g', 15));
        ui->textBrowser_2->setAlignment(Qt::AlignRight);
    }
}

void MainWindow::sqrtPressed()
{
    double value = ui->textBrowser_2->toPlainText().toDouble();

    if (value < 0.0) {
        QMessageBox::critical(this, "Ошибка", "Нельзя извлечь корень из отрицательного числа!");
        clearPressed();
        return;
    }

    double result = std::sqrt(value);

    if (currentOp.isEmpty()) {
        ui->textBrowser->setText("√(" + QString::number(value, 'g', 15) + ")");
    } else {
        ui->textBrowser->setText(QString::number(firstNum, 'g', 15) + " " + currentOp + " √(" + QString::number(value, 'g', 15) + ")");
    }
    ui->textBrowser->setAlignment(Qt::AlignRight);

    ui->textBrowser_2->setText(QString::number(result, 'g', 15));
    ui->textBrowser_2->setAlignment(Qt::AlignRight);

    waitingForSecondNum = true;
}

void MainWindow::operationPressed()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    QString newOp = button->text();

    if (!currentOp.isEmpty() && !waitingForSecondNum) {
        equalsPressed();
        if (currentOp.isEmpty() && ui->textBrowser_2->toPlainText() == "0" && ui->textBrowser->toPlainText().isEmpty()) {
            return;
        }
    }

    firstNum = ui->textBrowser_2->toPlainText().toDouble();
    currentOp = newOp;
    waitingForSecondNum = true;

    ui->textBrowser->setText(QString::number(firstNum, 'g', 15) + " " + currentOp);
    ui->textBrowser->setAlignment(Qt::AlignRight);
}

void MainWindow::equalsPressed()
{
    if (currentOp.isEmpty()) {
        return;
    }

    double secondNum = ui->textBrowser_2->toPlainText().toDouble();
    double result = 0.0;

    if (currentOp == "+") {
        result = firstNum + secondNum;
    } else if (currentOp == "-") {
        result = firstNum - secondNum;
    } else if (currentOp == "*") {
        result = firstNum * secondNum;
    } else if (currentOp == "/") {
        if (secondNum == 0.0) {
            QMessageBox::critical(this, "Ошибка", "Деление на ноль невозможно!");
                clearPressed();
            return;
        }
        result = firstNum / secondNum;
    }

    ui->textBrowser->setText(QString::number(firstNum, 'g', 15) + " " + currentOp + " " + QString::number(secondNum, 'g', 15) + " =");
    ui->textBrowser->setAlignment(Qt::AlignRight);

    ui->textBrowser_2->setText(QString::number(result, 'g', 15));
    ui->textBrowser_2->setAlignment(Qt::AlignRight);

    currentOp = "";
    waitingForSecondNum = true;
}

void MainWindow::clearPressed()
{
    firstNum = 0.0;
    currentOp = "";
    waitingForSecondNum = false;
    ui->textBrowser->clear();
    ui->textBrowser_2->setText("0");
    ui->textBrowser_2->setAlignment(Qt::AlignRight);
}
