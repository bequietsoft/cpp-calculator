#include <sstream>
#include <iostream>
#include <string>
#include <vector>
#include <cmath>


#include "calculator.h"


// Переменная current_token сделана глобальной (в ReadNumber нет входной сигнатуры)
std::string current_token;


// Перевод строки в число
bool StringToNumber(std::string& str, Number& result) {
    try {
        result = std::stod(str);
        return true;
    }
    catch (const std::invalid_argument& e) {
        // std::cerr << "Error: cant recognize value in \"" << str << "\"" << std::endl;
        std::cerr << "Error: Numeric operand expected" << std::endl;
    }
    catch (const std::out_of_range& e) {
        //std::cerr << "Error: Value out of rane in \"" << str << "\"" << std::endl;
        std::cerr << "Error: Numeric operand expected" << std::endl;
    }
    return false;
}

// Перевод строки в вектор
std::vector<std::string> SplitString(std::string& str, char delimiter = ' ') {
    std::istringstream stream(str);
    std::vector<std::string> tokens;
    std::string token;

    while (std::getline(stream, token, delimiter)) {
        if (token.length()) tokens.push_back(token);
    }

    return tokens;
}

// Обрезка лишних символов по краям строки 
bool TrimString(std::string& str) {
    if (str.empty()) return false;

    // Находим первый символ
    auto first = str.find_first_not_of(" \t\n\r\v\f");

    // вся строка — пробелы
    if (first == std::string::npos) return "";  

    // Находим последний непробельный символ
    auto last  = str.find_last_not_of(" \t\n\r\v\f");
    str = str.substr(first, last - first + 1);
    
    return true;
}

// Перенос буфера в вектор
void ProcessBuffer(std::string& buffer, std::vector<std::string>& tokens) {
    std::vector<std::string> expressions = SplitString(buffer, '=');
    for (size_t i = 0; i < expressions.size(); ++i) {
        std::vector<std::string> new_tokens = SplitString(expressions[i], ' ');
        for (std::string token : new_tokens) tokens.push_back(token);
        tokens.push_back("="); 
    }

    buffer = "";
}

// Обработка ввода
void ProcessInput(std::string& buffer) {
    std::string input;
    std::getline(std::cin, input);

    if (buffer.length()) buffer += " "; 
    
    buffer += input;
    TrimString(buffer);
}

// Возвращает true, если удалось прочитать число и сохранить его в Number
// ! условие задачи - неизменная сигнатура
bool ReadNumber(Number& result) {
    if (StringToNumber(current_token, result)) return true;
    return false;
}

// Возвращает true, если работа завершилась штатно командой q. Если из-за ошибки, возвращает false
// ! условие задачи - неизменная сигнатура
bool RunCalculatorCycle() {

    std::string buffer = ":";
    std::vector<std::string> tokens;
    
    Number current_token_value;
    Number value = 0.0;
    Number memory = 0.0;

    bool is_memory_set = false;
    std::string current_operator = "undefined";     

    while (true) {

        // обработка ввода
        ProcessInput(buffer);
        ProcessBuffer(buffer, tokens);

        // цикл обработки вектора токенов
        for (size_t i = 0; i < tokens.size(); ++i) {

            current_token = tokens[i];
            

            // блок обработки комманд:
            
            if (current_token == "q") { 
               return true;
            }

            if (current_token == "s") { 
                memory = value; 
                is_memory_set = true; 
                continue;
            }

            if (current_token == "l") {
                if (is_memory_set) {
                    value = memory;
                    continue;
                } else {
                    std::cerr << "Error: Memory is empty" << std::endl;
                    return false;
                }
            }

            if (current_token == "c") { 
                value = 0.; 
                is_memory_set = false;
                continue; 
            }

            if (current_token == "=") {
                std::cout << value << std::endl;
                continue;
            }


            // блок обработки математических операций:

            if(current_operator != "undefined") {

                // оператор определен и ожидается число:
                if (!ReadNumber(current_token_value)) return false;

                if (current_operator == "+")  value += current_token_value;
                if (current_operator == "-")  value -= current_token_value;
                if (current_operator == "/")  value /= current_token_value;
                if (current_operator == "*")  value *= current_token_value;
                if (current_operator == ":")  value  = current_token_value;
                if (current_operator == "=")  std::cout << value << std::endl;
                if (current_operator == "**") value = std::pow(value, current_token_value);
                current_operator = "undefined";

            } else {
                // определение оператора:
                if (current_token == "+" || current_token == "-" || current_token == "/" || current_token == "*" ||
                    current_token == ":" || current_token == "=" || current_token == "**") 
                    current_operator = current_token;
                else {
                    if (current_operator == "undefined" ) {
                        std:: cerr << "Error: Unknown token " + current_token; 
                        return false;
                    }
                }
            }
        }

        tokens.clear();
    }

    return true;
}