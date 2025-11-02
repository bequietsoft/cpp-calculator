#include <string>
#include <vector>

using Number = double;

// Перевод строки в число
bool StringToNumber(std::string& str, Number& result);

// Перевод строки в вектор
std::vector<std::string> SplitString(std::string& str, char delimiter);

// Обрезка лишних символов по краям строки 
bool TrimString(std::string& str);


// Перенос буфера в вектор
void ProcessBuffer(std::string& buffer, std::vector<std::string>& tokens);

// Обработка ввода
void ProcessInput(std::vector<std::string>& tokens);


// Возвращает true, если удалось прочитать число и сохранить его в Number
// ! условие задачи - неизменная сигнатура
bool ReadNumber(Number& result);

// Возвращает true, если работа завершилась штатно командой q. Если из-за ошибки, возвращает false
// ! условие задачи - неизменная сигнатура
bool RunCalculatorCycle();