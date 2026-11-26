#pragma once

#include <optional>
#include <string>

namespace qp {

// Exact rational number used for mental-maths answers so that decimals such
// as 0.1 + 0.2 compare exactly and fractions can be displayed verbatim.
class Rational {
public:
    Rational() = default;
    Rational(long long value) : num_(value) {} // NOLINT: implicit by design
    Rational(long long numerator, long long denominator);

    // fromScaled(125, 2) == 1.25
    static Rational fromScaled(long long scaled, int decimals);
    static std::optional<Rational> parse(const std::string& text);

    long long num() const { return num_; }
    long long den() const { return den_; }

    bool isInteger() const { return den_ == 1; }
    bool isTerminating() const;
    // Number of digits after the decimal point, or -1 for repeating decimals.
    int decimalPlaces() const;
    double toDouble() const;

    std::string toDecimalString() const;
    std::string toFractionString() const;
    // Integer, terminating decimal, or fraction - whichever is exact.
    std::string toString() const;

    friend Rational operator+(const Rational& a, const Rational& b);
    friend Rational operator-(const Rational& a, const Rational& b);
    friend Rational operator*(const Rational& a, const Rational& b);
    friend Rational operator/(const Rational& a, const Rational& b);
    Rational operator-() const { return Rational(-num_, den_); }

    friend bool operator==(const Rational& a, const Rational& b) { return a.num_ == b.num_ && a.den_ == b.den_; }
    friend bool operator!=(const Rational& a, const Rational& b) { return !(a == b); }
    friend bool operator<(const Rational& a, const Rational& b);
    friend bool operator>(const Rational& a, const Rational& b) { return b < a; }
    friend bool operator<=(const Rational& a, const Rational& b) { return !(b < a); }
    friend bool operator>=(const Rational& a, const Rational& b) { return !(a < b); }

private:
    void normalize();

    long long num_ = 0;
    long long den_ = 1;
};

long long pow10(int exponent);

} // namespace qp
