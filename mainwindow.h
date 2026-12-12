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
    void digitPressed();       // Цифры 0-9
    void dotPressed();         // Точка (Button_Desat)
    void signPressed();        // Смена знака (+/-)
    void sqrtPressed();        // Квадратный корень (pushButton_3)
    void operationPressed();   // Операции (+, -, *, /)
    void equalsPressed();      // Равно (=)
    void clearPressed();       // Очистка (C)

private:
    Ui::MainWindow *ui;

    double firstNum = 0.0;
    QString currentOp = "";
    bool waitingForSecondNum = false;
};

#endif // MAINWINDOW_H