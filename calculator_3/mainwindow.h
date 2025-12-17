#pragma once

#include <QMainWindow>
#include <QPushButton>

#include "enums.h"


// класс главного окна

QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE



class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

    // методы изменения текста:
    void SetInputText(const std::string& text);
    void SetErrorText(const std::string& text);
    void SetFormulaText(const std::string& text);
    void SetMemText(const std::string& text);
    void SetExtraKey(const std::optional<std::string>& key);

    // методы установки колбэк-функций:
    void SetDigitKeyCallback(std::function<void(int key)> cb);
    void SetProcessOperationKeyCallback(std::function<void(Operation key)> cb);
    void SetProcessControlKeyCallback(std::function<void(ControlKey key)> cb);
    void SetControllerCallback(std::function<void(ControllerType controller)> cb);

private slots:
    // обработчики сигналов кнопок (привязка в конструкторе окна):
    void DigitKeySignal();
    void ProcessOperationKeySignal();
    void ProcessControlKeySignal();
    void ControllerSignal();

private:
    Ui::MainWindow* ui; // указатель на класс UI (инициализация в конструкторе окна)

    // колбэк-функции:
    std::function<void(int key)> digit_cb_;                        // параметр — числовое значение кнопки
    std::function<void(Operation key)> operation_cb_;              // параметр — тип арифметической операции
    std::function<void(ControlKey key)> control_cb_;               // параметр — тип нажатой управляющей кнопки
    std::function<void(ControllerType controller)> controller_cb_; // параметр — тип выбранного типа чисел
};
