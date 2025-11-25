#include "mainwindow.h"
#include "ui_mainwindow.h"



// конструктор окна
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {

    // окно всегда наверху
    setWindowFlags(this->windowFlags() | Qt::WindowStaysOnTopHint);

    // инициализация
    ui->setupUi(this);
    ui->l_memory->setText("");
    ui->l_formula->setText("");
    SetText("0");

    // привязка диспетчера к кнопкам
    for (const QPushButton *btn : findChildren<QPushButton*>()) {
        connect(btn, &QPushButton::clicked, this, &MainWindow::InputDispatcher);
    }
}

// деструктор окна
MainWindow::~MainWindow() {
    delete ui;
}

// диспетчер ввода
void MainWindow::InputDispatcher() {

    // ссылка на кнопку
    const QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    // ввод чисел
    if (btn->text().at(0).isDigit()) {
        const QChar digit = btn->text().at(0);
        // запрет ввода нуля, когда введен -0 или 0
        if (digit == '0' && ui->l_result->text().startsWith("0")) return;
        if (digit == '0' && ui->l_result->text().startsWith("-0")) return;
        // ввод чисел 1-9, когда установлен -0 или 0
        if (ui->l_result->text() == ("-0") || ui->l_result->text() == "0") {
            // удалить ноль для замены на введенное число
            input_number_.chop(1);
        }
        AddText(digit);
        return;
    }

    // ввод точки
    if (btn == ui->btn_dot) {
        // запрет ввода более одной точки
        if (ui->l_result->text().contains('.')) return;
        AddText(".");
        return;
    }

    // смена знака
    if (btn == ui->btn_sign) {
        if (ui->l_result->text().startsWith("-")) {
            input_number_.remove(0, 1);
        } else {
            input_number_.prepend('-');
        }
        SetText(input_number_);
        return;
    }

    // удаление символа
    if (btn == ui->btn_bs) {
        input_number_.chop(1);
        // нормализаия при удалении символов
        if (input_number_ == "-" || input_number_ == "-0" || input_number_ == "") input_number_ = "0";
        SetText(input_number_);
        return;
    }

    // задать операцию
    if (SetOperation(btn)) return;

    // выполнить операцию
    if (btn == ui->btn_result) Calculate();

    // сброс значения
    if (btn == ui->btn_reset) {
        current_operation_ = Operation::NO_OPERATION;
        ui->l_formula->setText("");
        SetText("0");
        return;
    }

    // сохранить в память
    if (btn == ui->btn_ms) {
        memory_number_ = active_number_;
        ui->l_memory->setText("M");
        return;
    }

    // загрузить из памяти
    if (btn == ui->btn_mr) {
        if (ui->l_memory->text() == "") return;
        active_number_ = memory_number_;
        ui->l_result->setText(QString::number(active_number_));
        input_number_ = "";
        return;
    }

    // очистить память
    if (btn == ui->btn_mc) {
        ui->l_memory->setText("");
        return;
    }
}

// сохранить результат ввода в input_number_ и l_result
void MainWindow::SetText(const QString& text) {
    input_number_ = text;
    active_number_ = input_number_.toDouble();
    ui->l_result->setText(input_number_);
}

// дописать к input_number_ нужный текст и вызвать SetText
void MainWindow::AddText(const QString& suffix) {
    input_number_ += suffix;
    SetText(input_number_);
}

// репрезентация операции в формуле
QString OperationToString(Operation operation) {
    switch(operation) {
    case Operation::NO_OPERATION: return "";
    case Operation::ADDITION: return "+";
    case Operation::DIVISION: return "÷";
    case Operation::MULTIPLICATION: return "×";
    case Operation::SUBTRACTION: return "−";
    case Operation::POWER: return "^";
    }
}

// задать операцию
bool MainWindow::SetOperation(const QPushButton *btn) {

    // определение операции
    Operation operation = Operation::NO_OPERATION;
    if (btn == ui->btn_addition) operation = Operation::ADDITION;
    if (btn == ui->btn_substraction) operation = Operation::SUBTRACTION;
    if (btn == ui->btn_multiplication) operation = Operation::MULTIPLICATION;
    if (btn == ui->btn_division) operation = Operation::DIVISION;
    if (btn == ui->btn_power) operation = Operation::POWER;
    if (operation == Operation::NO_OPERATION) return false;

    // задать первый операнд
    if (current_operation_ == Operation::NO_OPERATION) calculator_.Set(active_number_);

    current_operation_ = operation;

    // обновление формулы
    QString tmp = "%1 %2";
    ui->l_formula->setText(tmp.
        arg(calculator_.GetNumber()).
        arg(OperationToString(operation))
    );

    // сброс для следующего ввода
    input_number_ = "";

    return true;
}

// выполнение операции
void MainWindow::Calculate() {

    // операция не задана
    if (current_operation_ == Operation::NO_OPERATION) return;

    // обновление формулы
    QString tmp = "%1 %2 %3 =";
    ui->l_formula->setText(tmp.
        arg(calculator_.GetNumber()).
        arg(OperationToString(current_operation_)).
        arg(active_number_)
    );

    // выполнить операцию
    switch (current_operation_) {
        case Operation::ADDITION: calculator_.Add(active_number_); break;
        case Operation::SUBTRACTION: calculator_.Sub(active_number_); break;
        case Operation::MULTIPLICATION: calculator_.Mul(active_number_); break;
        case Operation::DIVISION: calculator_.Div(active_number_); break;
        case Operation::POWER: calculator_.Pow(active_number_); break;
        default: break;
    };

    // получить результат
    active_number_ = calculator_.GetNumber();
    ui->l_result->setText(QString::number(active_number_));

    // сброс для следующего ввода
    current_operation_ = Operation::NO_OPERATION;
    input_number_ = "";
}

