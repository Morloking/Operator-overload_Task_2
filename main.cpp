#include <iostream>
#include <string>
#include <numeric>
#include <stdexcept>

class Fraction {
public:
    Fraction(int numerator, int denominator) {
        if (denominator == 0) {
            throw std::invalid_argument("Denominator can't be zero");
        }
        numerator_ = numerator;
        denominator_ = denominator;
        if (denominator_ < 0) { //нормализация дроби (чтобы код не дублировать и реализовать сравнение через перекрёстное умножение)
            denominator_ *= -1;
            numerator_ *= -1;
        }
        reduce();
    }

    std::string print() const { return std::to_string(numerator_) + "/" + std::to_string(denominator_); }

    bool operator==(const Fraction& otherFr) const { return (numerator_ * otherFr.denominator_) == (otherFr.numerator_ * denominator_); }
    bool operator!=(const Fraction& otherFr) const { return !(*this == otherFr); }
    bool operator<(const Fraction& otherFr) const { return (numerator_ * otherFr.denominator_) < (otherFr.numerator_ * denominator_); }
    bool operator>(const Fraction& otherFr) const { return otherFr < *this; }
    bool operator<=(const Fraction& otherFr) const { return !(otherFr < *this); }
    bool operator>=(const Fraction& otherFr) const { return !(*this < otherFr); }

    Fraction operator+(const Fraction& other) const {
        int tempCommonDenom = denominator_ * other.denominator_;
        int tempFinalNum = numerator_ * other.denominator_ + denominator_ * other.numerator_;
        return Fraction(tempFinalNum, tempCommonDenom);
    }
    Fraction operator-(const Fraction& other) const {
        int tempCommonDenom = denominator_ * other.denominator_;
        int tempFinalNum = numerator_ * other.denominator_ - denominator_ * other.numerator_;
        return Fraction(tempFinalNum, tempCommonDenom);
    }
    Fraction operator*(const Fraction& other) const {
        int tempCommonNum = numerator_ * other.numerator_;
        int tempCommonDenom = denominator_ * other.denominator_;
        return Fraction(tempCommonNum, tempCommonDenom);
    }
    Fraction operator/(const Fraction& other) const {
        if (other.numerator_ == 0) {
            throw std::invalid_argument("Division by zero");
        }
        int tempFinalNum = numerator_ * other.denominator_;
        int tempFinalDenom = denominator_ * other.numerator_;
        return Fraction(tempFinalNum, tempFinalDenom);
    }

    Fraction operator-() const { return Fraction(-numerator_, denominator_); }

    Fraction& operator++() {
        numerator_ = numerator_ + denominator_;
        reduce();
        return *this;
    }
    Fraction& operator--() {
        numerator_ = numerator_ - denominator_;
        reduce();
        return *this;
    }
    Fraction operator++(int) {
        Fraction temp = *this;
        numerator_ = numerator_ + denominator_;
        reduce();
        return temp;
    }
    Fraction operator--(int) {
        Fraction temp = *this;
        numerator_ = numerator_ - denominator_;
        reduce();
        return temp;
    }

private:
    void reduce() {
        int commonDivisor = std::gcd(numerator_, denominator_);
        numerator_ /= commonDivisor;
        denominator_ /= commonDivisor;
    }

    int numerator_;
    int denominator_;
};

int main() {
    setlocale(LC_ALL, "RUSSIAN");
    int numer1{ 0 }, numer2{ 0 }, denom1{ 0 }, denom2{ 0 };
    std::cout << "Введите числитель дроби 1:";
    std::cin >> numer1;
    std::cout << "Введите знаменатель дроби 1:";
    std::cin >> denom1;
    std::cout << "Введите числитель дроби 2:";
    std::cin >> numer2;
    std::cout << "Введите знаменатель дроби 2:";
    std::cin >> denom2;

    try {
        Fraction f1(numer1, denom1);
        Fraction f2(numer2, denom2);

        std::cout << f1.print() << " + " << f2.print() << " = " << (f1 + f2).print() << "\n";
        std::cout << f1.print() << " - " << f2.print() << " = " << (f1 - f2).print() << "\n";
        std::cout << f1.print() << " * " << f2.print() << " = " << (f1 * f2).print() << "\n";
        std::cout << f1.print() << " / " << f2.print() << " = " << (f1 / f2).print() << "\n";
        std::cout << "++" << f1.print() << " - " << f2.print() << " = " << (++f1 * f2).print() << "\n";
        std::cout << "Значение дроби 1 = " << f1.print() << "\n";
        std::cout << f1.print() << "--" << " - " << f2.print() << " = " << ((f1--) * f2).print() << "\n";
        std::cout << "Значение дроби 1 = " << f1.print() << "\n";
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
