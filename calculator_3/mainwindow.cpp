#include "mainwindow.h"
#include "ui_mainwindow.h"



// класс главного окна (определения)

// конструктор
MainWindow::MainWindow(QWidget* parent)
 : QMainWindow(parent), ui(new Ui::MainWindow) {

    // окно всегда наверху
    setWindowFlags(this->windowFlags() | Qt::WindowStaysOnTopHint);

    // инициализация
    ui->setupUi(this);

    ui->l_memory->setText("");
    ui->l_formula->setText("");

    ControllerSignal();

    // привязка обработчиков сигналов:
    // числовых кнопок (от '0' до '9'):
    connect(ui->tb_0, &QPushButton::clicked, this, &MainWindow::DigitKeySignal);
    connect(ui->tb_1, &QPushButton::clicked, this, &MainWindow::DigitKeySignal);
    connect(ui->tb_2, &QPushButton::clicked, this, &MainWindow::DigitKeySignal);
    connect(ui->tb_3, &QPushButton::clicked, this, &MainWindow::DigitKeySignal);
    connect(ui->tb_4, &QPushButton::clicked, this, &MainWindow::DigitKeySignal);
    connect(ui->tb_5, &QPushButton::clicked, this, &MainWindow::DigitKeySignal);
    connect(ui->tb_6, &QPushButton::clicked, this, &MainWindow::DigitKeySignal);
    connect(ui->tb_7, &QPushButton::clicked, this, &MainWindow::DigitKeySignal);
    connect(ui->tb_8, &QPushButton::clicked, this, &MainWindow::DigitKeySignal);
    connect(ui->tb_9, &QPushButton::clicked, this, &MainWindow::DigitKeySignal);
    // кнопок операций ('+', '-', '*', '/'):
    connect(ui->tb_addition, &QPushButton::clicked, this, &MainWindow::ProcessOperationKeySignal);
    connect(ui->tb_subtraction, &QPushButton::clicked, this, &MainWindow::ProcessOperationKeySignal);
    connect(ui->tb_multiplication, &QPushButton::clicked, this, &MainWindow::ProcessOperationKeySignal);
    connect(ui->tb_division, &QPushButton::clicked, this, &MainWindow::ProcessOperationKeySignal);
    connect(ui->tb_power, &QPushButton::clicked, this, &MainWindow::ProcessOperationKeySignal);
    // другие кнопки ():
    connect(ui->tb_equals, &QPushButton::clicked, this, &MainWindow::ProcessControlKeySignal);
    connect(ui->tb_clear, &QPushButton::clicked, this, &MainWindow::ProcessControlKeySignal);
    connect(ui->tb_mem_save, &QPushButton::clicked, this, &MainWindow::ProcessControlKeySignal);
    connect(ui->tb_mem_load, &QPushButton::clicked, this, &MainWindow::ProcessControlKeySignal);
    connect(ui->tb_mem_clear, &QPushButton::clicked, this, &MainWindow::ProcessControlKeySignal);
    connect(ui->tb_plus_minus, &QPushButton::clicked, this, &MainWindow::ProcessControlKeySignal);
    connect(ui->tb_backspace, &QPushButton::clicked, this, &MainWindow::ProcessControlKeySignal);
    connect(ui->tb_extra, &QPushButton::clicked, this, &MainWindow::ProcessControlKeySignal);
    // контроллера смены типов (cmb_controller)
    connect(ui->cmb_controller, &QComboBox::currentIndexChanged, this, &MainWindow::ControllerSignal);
}

// деструктор
MainWindow::~MainWindow() {
    delete ui;
}



// методы изменения текста:

// устанавливает вводимое число или результат вычисления
void MainWindow::SetInputText(const std::string& text) {
    ui->l_result->setStyleSheet(""); // восстановить цвет и шрифт
    ui->l_result->setText(QString::fromStdString(text));
}

// устанавливает текст ошибки
void MainWindow::SetErrorText(const std::string& text) {
    ui->l_result->setStyleSheet("color: red; font-size: 12pt;"); // установить красный цвет и шрифт 12pt
    ui->l_result->setText(QString::fromStdString(text));
}

// устанавливает текст формулы
void MainWindow::SetFormulaText(const std::string& text) {
    ui->l_formula->setText(QString::fromStdString(text));
}

// устанавливает индикатор памяти
void MainWindow::SetMemText(const std::string& text) {
    ui->l_memory->setText(QString::fromStdString(text));
}

// устанавливает текст экстра-кнопки (если передано nullopt скрыть экстра-кнопку)
void MainWindow::SetExtraKey(const std::optional<std::string>& key) {
    bool visible{false};
    if(key.has_value()) {
        ui->tb_extra->setText(QString::fromStdString(key.value()));
        visible = true;
    }
    ui->tb_extra->setVisible(visible);
}



// методы установки колбэк-функций:

void MainWindow::SetDigitKeyCallback(std::function<void(int key)> cb) {
    digit_cb_ = cb;
}

void MainWindow::SetProcessOperationKeyCallback(std::function<void(Operation key)> cb) {
    operation_cb_ = cb;
}

void MainWindow::SetProcessControlKeyCallback(std::function<void(ControlKey key)> cb) {
    control_cb_ = cb;
}

void MainWindow::SetControllerCallback(std::function<void(ControllerType controller)> cb) {
    controller_cb_ = cb;
}



// обработчики сигналов:

void MainWindow::DigitKeySignal() {
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    if (btn == ui->tb_0) digit_cb_(0);
    if (btn == ui->tb_1) digit_cb_(1);
    if (btn == ui->tb_2) digit_cb_(2);
    if (btn == ui->tb_3) digit_cb_(3);
    if (btn == ui->tb_4) digit_cb_(4);
    if (btn == ui->tb_5) digit_cb_(5);
    if (btn == ui->tb_6) digit_cb_(6);
    if (btn == ui->tb_7) digit_cb_(7);
    if (btn == ui->tb_8) digit_cb_(8);
    if (btn == ui->tb_9) digit_cb_(9);
}

void MainWindow::ProcessOperationKeySignal() {
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    if (btn == ui->tb_multiplication) operation_cb_(Operation::MULTIPLICATION);
    if (btn == ui->tb_division) operation_cb_(Operation::DIVISION);
    if (btn == ui->tb_subtraction) operation_cb_(Operation::SUBTRACTION);
    if (btn == ui->tb_addition) operation_cb_(Operation::ADDITION);
    if (btn == ui->tb_power) operation_cb_(Operation::POWER);
}

void MainWindow::ProcessControlKeySignal() {
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    if (btn == ui->tb_equals)  control_cb_(ControlKey::EQUALS);
    if (btn == ui->tb_clear)  control_cb_(ControlKey::CLEAR);
    if (btn == ui->tb_mem_save) control_cb_(ControlKey::MEM_SAVE);
    if (btn == ui->tb_mem_load) control_cb_(ControlKey::MEM_LOAD);
    if (btn == ui->tb_mem_clear) control_cb_(ControlKey::MEM_CLEAR);
    if (btn == ui->tb_plus_minus)  control_cb_(ControlKey::PLUS_MINUS);
    if (btn == ui->tb_backspace) control_cb_(ControlKey::BACKSPACE);
    if (btn == ui->tb_extra) control_cb_(ControlKey::EXTRA_KEY);
}

void MainWindow::ControllerSignal() {
    QComboBox* cb = qobject_cast<QComboBox*>(sender());
    if (!cb) return;

    if (cb->currentText() == "uint8_t") controller_cb_(ControllerType::UINT8_T);
    if (cb->currentText() == "int") controller_cb_(ControllerType::INT);
    if (cb->currentText() == "int64_t") controller_cb_(ControllerType::INT64_T);
    if (cb->currentText() == "size_t") controller_cb_(ControllerType::SIZE_T);
    if (cb->currentText() == "double") controller_cb_(ControllerType::DOUBLE);
    if (cb->currentText() == "float") controller_cb_(ControllerType::FLOAT);
    if (cb->currentText() == "Rational") controller_cb_(ControllerType::RATIONAL);
}
