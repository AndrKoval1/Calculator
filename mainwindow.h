#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void digitPressed();       // цифры 0-9
    void dotPressed();         // точка десятых
    void signPressed();        // смена знака
    void sqrtPressed();        // корень
    void operationPressed();   // операции
    void equalsPressed();      // результат
    void clearPressed();       // очистка

private:
    Ui::MainWindow *ui;

    double firstNum = 0.0;
    QString currentOp = "";
    bool waitingForSecondNum = false;
};

#endif // MAINWINDOW_H
