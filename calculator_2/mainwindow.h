#pragma once

#include "calculator.h"

#include <QMainWindow>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE



// наименование операций
enum Operation {
    NO_OPERATION,
    ADDITION,
    SUBTRACTION,
    MULTIPLICATION,
    DIVISION,
    POWER
};


// класс основного окна
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

    

private slots:
    void InputDispatcher(); // диспетчер ввода

private:
    Ui::MainWindow* ui; // класс пользовательского интерфейса

    Calculator calculator_; // класс калькулятор

    QString input_number_{"0"}; // строка ввода текущего значения
    Number active_number_{0}; // текущий операнд
    Operation current_operation_{Operation::NO_OPERATION}; // текущая операция

    // замечание 2 "использовать Number", выполнено (иных вхождений double нет)
    Number memory_number_; // число в памяти

    // замечание 1 "перенести методы в private", выполнено
    void SetText(const QString &text); // сохранить результат ввода в input_number_ и l_result
    void AddText(const QString &suffix); // дописать к input_number_ нужный текст и вызвать SetText
    bool SetOperation(const QPushButton *btn); // задать операцию
    void Calculate(); // выполнение операции
};
