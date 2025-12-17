#pragma once

#include <iostream>
#include <numeric>


class Rational {
public:


    // конструкторы:

    Rational(const int numerator = 0, const int denominator = 1)
     : numerator_(numerator), denominator_(denominator) {
        if (denominator_ == 0) {
            throw std::invalid_argument("Denominator cannot be zero");
        }
        Reduction();
    }

    Rational(const Rational& r)
     : numerator_(r.numerator_), denominator_(r.denominator_) {}



    // методы доступа:

    int GetNumerator() const {
        return numerator_;
    }

    int GetDenominator() const {
        return denominator_;
    }



    // вспомогательные методы:

    // нормализация знака и приведение дроби к несократимому виду
    void Reduction() {

        // Нормализация знака
        if (denominator_ < 0) {
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }

        // Наибольший общий делитель
        const int gcd = std::gcd(numerator_, denominator_);

        // Исключение лишних делений на 1
        if (gcd == 1) return;

        numerator_ /= gcd;
        denominator_ /= gcd;
    }

    // инверсия дроби
    Rational Inv() const {
        if (numerator_ == 0) {
            throw std::invalid_argument("Denominator cannot be zero");
        }
        return Rational {denominator_, numerator_};
    }



    // бинарные арифметические (+, -, *, /) операторы:

    Rational operator+(const Rational& r) const {
        int m1 = SafeMultiplication_(numerator_, r.denominator_);
        int m2 = SafeMultiplication_(r.numerator_, denominator_);
        int numerator = SafeAddition_(m1, m2);
        int denominator = SafeMultiplication_(denominator_, r.denominator_);
        return Rational{ numerator, denominator };
    }

    Rational operator-(const Rational& r) const {
        int m1 = SafeMultiplication_(numerator_, r.denominator_);
        int m2 = SafeMultiplication_(r.numerator_, denominator_);
        int numerator = SafeAddition_(m1, -m2);
        int denominator = SafeMultiplication_(denominator_, r.denominator_);
        return Rational{ numerator, denominator };
    }

    Rational operator*(const Rational& r) const {
        int numerator = SafeMultiplication_(numerator_, r.numerator_);
        int denominator = SafeMultiplication_(denominator_, r.denominator_);
        return Rational{ numerator, denominator };
    }

    Rational operator/(const Rational& r) const {
        int numerator = SafeMultiplication_(numerator_, r.denominator_);
        int denominator = SafeMultiplication_(denominator_, r.numerator_);
        return Rational{ numerator, denominator };
    }



    // присваивающие арифметические (+=, -=, *=, /=):

    Rational& operator+=(const Rational& r) {
        int m1 = SafeMultiplication_(numerator_, r.denominator_);
        int m2 = SafeMultiplication_(r.numerator_, denominator_);
        numerator_ = SafeAddition_(m1, m2);
        denominator_ = SafeMultiplication_(denominator_, r.denominator_);
        Reduction();
        return *this;
    }

    Rational& operator-=(const Rational& r) {
        int m1 = SafeMultiplication_(numerator_, r.denominator_);
        int m2 = SafeMultiplication_(r.numerator_, denominator_);
        numerator_ = SafeAddition_(m1, -m2);
        denominator_ = SafeMultiplication_(denominator_, r.denominator_);
        Reduction();
        return *this;
    }

    Rational& operator*=(const Rational& r) {
        numerator_ = SafeMultiplication_(numerator_, r.numerator_);
        denominator_ = SafeMultiplication_(denominator_, r.denominator_);
        Reduction();
        return *this;
    }

    Rational& operator/=(const Rational& r) {
        numerator_ = SafeMultiplication_(numerator_, r.denominator_);
        denominator_ = SafeMultiplication_(denominator_, r.numerator_);
        Reduction();
        return *this;
    }



    // операция присваивания (=):

    Rational& operator=(const Rational& r) {
        if (this == &r) return *this; // Защита от самоприсваивания
        numerator_ = r.numerator_;
        denominator_ = r.denominator_;
        Reduction();
        return *this;
    }

    Rational& operator=(const int value) {
        numerator_ = value;
        denominator_ = 1;
        Reduction();
        return *this;
    }



    // унарные (+, -):

    Rational operator+() const {
        return *this;
    }

    Rational operator-() const {
        return Rational{ SafeSignChange_(numerator_), denominator_ };
    }



    // ввод - вывод (<<, >>):

    friend std::ostream& operator<<(std::ostream& os, const Rational& r);

    friend std::istream& operator>>(std::istream& is, Rational& r);



    // проверки на равенство и трёхстороннего сравнения (==, <=>):

    bool operator==(const Rational& r) const {
        return (*this <=> r) == std::strong_ordering::equal;
    }

    std::strong_ordering operator<=>(const Rational& r) const {
        long long m1 = static_cast<long long>(numerator_) * r.denominator_;
        long long m2 = static_cast<long long>(r.numerator_) * denominator_;
        return m1 <=> m2;
    }


private:
    int numerator_;
    int denominator_;


    // методы защит от переполнения:

    int SafeAddition_(const int a, const int b) const {
        int result;
        if (__builtin_add_overflow(a, b, &result)) {
            throw std::overflow_error("Addition overflow");
        }
        return result;
    }

    int SafeMultiplication_(const int a, const int b) const {
        int result;
        if (__builtin_mul_overflow(a, b, &result)) {
            throw std::overflow_error("Multiplication overflow");
        }
        return result;
    }

    int SafeSignChange_(const int a) const {
        if (a == std::numeric_limits<int>::min()) {
            throw std::overflow_error("Сannot negate minimum int");
        }
        return -a;
    }
};



// ввод - вывод (<<, >>):

inline std::istream& operator>>(std::istream& is, Rational& r) {
    int numerator, denominator;
    char div_sign;

    if (!(is >> numerator)) {
        return is;
    }

    if (!(is >> std::ws >> div_sign)) {
        r = Rational(numerator, 1);
        is.clear();
        return is;
    }

    if (div_sign != '/') {
        r = Rational(numerator, 1);
        is.unget();
        return is;
    }

    if (!(is >> denominator) || (denominator == 0)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    r = Rational(numerator, denominator);

    return is;
}

inline std::ostream& operator<<(std::ostream& os, const Rational& r) {
    using namespace std::literals;
    os << r.numerator_;
    if (r.denominator_ != 1) {
        os << " / "s << r.denominator_;
    }
    return os;
}
