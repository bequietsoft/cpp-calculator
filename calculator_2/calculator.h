#pragma once

using Number = double;



// калькулятор
class Calculator {

public:
    Calculator() = default; // конструктор

    void Set(Number n); // сброс, заменяет текущее число (результат) на число n

    void Add(Number n); // прибавляет число n к текущему результату
    void Sub(Number n); // вычитает число n из текущего результата
    void Div(Number n); // делит текущий результат на n
    void Mul(Number n); // умножает текущий результат на n
    void Pow(Number n); // возводит текущий результат в степень n

    Number GetNumber() const; // возвращает текущий результат

private:
    Number value_ {}; // текущее значение
};
