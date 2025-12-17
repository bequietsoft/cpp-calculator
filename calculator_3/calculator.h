#pragma once

#include <string>
#include <optional>
#include <cmath>

#include "rational.h"
#include "pow.h"



// класс шаблонного калькулятора

using Error = std::string;

template <typename Number>
class Calculator {

public:
    Calculator() = default;

    // методы доступа:
    void Set(const Number n) {
        value_ = n;
    };

    Number GetNumber() const {
        return value_;
    }

    bool GetHasMem() const {
        return mem_.has_value();
    }

    // методы работы с памятью:
    void Save() {
        mem_.emplace(value_);
    }

    void Load() {
        value_ = mem_.value();
    }

    // операции:
    std::optional<Error> Add(const Number n) {
        value_ += n;
        return std::nullopt;
    };

    std::optional<Error> Sub(const Number n) {
        value_ -= n;
        return std::nullopt;
    };

    std::optional<Error> Div(const Number n) {

        // целочисленный тип
        if constexpr (std::is_integral_v<Number>) {
            if(n == 0) { return Error("Division by zero"); }
        }

        // дробный тип
        if constexpr (std::is_same_v<Number, Rational>) {
            if (n == 0) { return Error("Division by zero"); }
        }

        // допускается деление на ноль для чисел с поавающей точкой
        value_ /= n;
        return std::nullopt;
    };

    std::optional<Error> Mul(const Number n) {
        value_ *= n;
        return std::nullopt;
    };

    std::optional<Error> Pow(const Number n) {

        // целочисленный тип
        if constexpr (std::is_integral_v<Number>) {

            if (value_ == 0 && n == 0) {
                return Error("Zero power to zero");
            }

            if (n < 0) {
                return Error("Integer negative power");
            }

            value_ = IntegerPow(value_, n);
            return std::nullopt;
        }

        // дробный тип
        if constexpr (std::is_same_v<Number, Rational>) {

            if (value_ == 0 && n == 0) {
                return Error("Zero power to zero");
            }

            if (n.GetDenominator() != 1) {
                return Error("Fractional power is not supported");
            }

            value_ = ::Pow(value_, n);
            return std::nullopt;
        }

        // число с поавающей точкой
        if constexpr (!std::is_same_v<Number, Rational>) {
            value_ = std::pow(value_, n);
        }

        return std::nullopt;
    }

private:
    Number value_{};
    std::optional<Number> mem_{};
};
