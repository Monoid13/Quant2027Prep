#include "quantcore/rational.hpp"

#include <cctype>
#include <cmath>
#include <iomanip>
#include <numeric>
#include <sstream>
#include <stdexcept>

namespace qp {

long long pow10(int exponent)
{
    long long result = 1;
    for (int i = 0; i < exponent; ++i)
        result *= 10;
    return result;
}

Rational::Rational(long long numerator, long long denominator)
    : num_(numerator)
    , den_(denominator)
{
    if (den_ == 0)
        throw std::domain_error("Rational with zero denominator");
    normalize();
}

void Rational::normalize()
{
    if (den_ < 0) {
        num_ = -num_;
        den_ = -den_;
    }
    const long long g = std::gcd(num_, den_);
    if (g > 1) {
        num_ /= g;
        den_ /= g;
    }
    if (num_ == 0)
        den_ = 1;
}

Rational Rational::fromScaled(long long scaled, int decimals)
{
    return Rational(scaled, pow10(decimals));
}

bool Rational::isTerminating() const
{
    long long d = den_;
    while (d % 2 == 0)
        d /= 2;
    while (d % 5 == 0)
        d /= 5;
    return d == 1;
}

int Rational::decimalPlaces() const
{
    if (!isTerminating())
        return -1;
    int twos = 0;
    int fives = 0;
    long long d = den_;
    while (d % 2 == 0) {
        d /= 2;
        ++twos;
    }
    while (d % 5 == 0) {
        d /= 5;
        ++fives;
    }
    return twos > fives ? twos : fives;
}

double Rational::toDouble() const
{
    return static_cast<double>(num_) / static_cast<double>(den_);
}

std::string Rational::toDecimalString() const
{
    const int places = decimalPlaces();
    if (places < 0) {
        std::ostringstream out;
        out << std::setprecision(6) << toDouble();
        return out.str();
    }
    const long long scale = pow10(places);
    const long long scaled = num_ * (scale / den_);
    const bool negative = scaled < 0;
    const long long magnitude = negative ? -scaled : scaled;

    std::string text = std::to_string(magnitude / scale);
    if (places > 0) {
        std::string fraction = std::to_string(magnitude % scale);
        fraction.insert(0, static_cast<std::size_t>(places) - fraction.size(), '0');
        text += "." + fraction;
    }
    return negative ? "-" + text : text;
}

std::string Rational::toFractionString() const
{
    if (den_ == 1)
        return std::to_string(num_);
    return std::to_string(num_) + "/" + std::to_string(den_);
}

std::string Rational::toString() const
{
    return isTerminating() ? toDecimalString() : toFractionString();
}

namespace {

std::string normalizeInput(const std::string& text)
{
    std::string out;
    for (std::size_t i = 0; i < text.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(text[i]);
        // U+2212 MINUS SIGN (E2 88 92)
        if (c == 0xE2 && i + 2 < text.size() && static_cast<unsigned char>(text[i + 1]) == 0x88
            && static_cast<unsigned char>(text[i + 2]) == 0x92) {
            out += '-';
            i += 2;
        } else if (c == ',' || std::isspace(c)) {
            continue;
        } else {
            out += static_cast<char>(c);
        }
    }
    return out;
}

std::optional<Rational> parseDecimal(const std::string& text)
{
    if (text.empty())
        return std::nullopt;
    std::size_t pos = 0;
    bool negative = false;
    if (text[pos] == '-' || text[pos] == '+') {
        negative = text[pos] == '-';
        ++pos;
    }
    long long scaled = 0;
    int decimals = 0;
    bool seenPoint = false;
    bool seenDigit = false;
    for (; pos < text.size(); ++pos) {
        const char c = text[pos];
        if (c == '.') {
            if (seenPoint)
                return std::nullopt;
            seenPoint = true;
        } else if (std::isdigit(static_cast<unsigned char>(c))) {
            if (scaled > 100000000000000LL)
                return std::nullopt;
            scaled = scaled * 10 + (c - '0');
            seenDigit = true;
            if (seenPoint)
                ++decimals;
        } else {
            return std::nullopt;
        }
    }
    if (!seenDigit || decimals > 15)
        return std::nullopt;
    return Rational::fromScaled(negative ? -scaled : scaled, decimals);
}

} // namespace

std::optional<Rational> Rational::parse(const std::string& raw)
{
    const std::string text = normalizeInput(raw);
    const std::size_t slash = text.find('/');
    if (slash == std::string::npos)
        return parseDecimal(text);

    const auto top = parseDecimal(text.substr(0, slash));
    const auto bottom = parseDecimal(text.substr(slash + 1));
    if (!top || !bottom || bottom->num() == 0)
        return std::nullopt;
    return *top / *bottom;
}

Rational operator+(const Rational& a, const Rational& b)
{
    const long long g = std::gcd(a.den_, b.den_);
    return Rational(a.num_ * (b.den_ / g) + b.num_ * (a.den_ / g), a.den_ / g * b.den_);
}

Rational operator-(const Rational& a, const Rational& b)
{
    return a + (-b);
}

Rational operator*(const Rational& a, const Rational& b)
{
    const long long g1 = std::gcd(a.num_, b.den_);
    const long long g2 = std::gcd(b.num_, a.den_);
    const long long n1 = g1 ? a.num_ / g1 : a.num_;
    const long long d2 = g1 ? b.den_ / g1 : b.den_;
    const long long n2 = g2 ? b.num_ / g2 : b.num_;
    const long long d1 = g2 ? a.den_ / g2 : a.den_;
    return Rational(n1 * n2, d1 * d2);
}

Rational operator/(const Rational& a, const Rational& b)
{
    if (b.num_ == 0)
        throw std::domain_error("Rational division by zero");
    return a * Rational(b.den_, b.num_);
}

bool operator<(const Rational& a, const Rational& b)
{
    return a.num_ * b.den_ < b.num_ * a.den_;
}

} // namespace qp
