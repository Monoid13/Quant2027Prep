#include "quantcore/eighty_in_eight.hpp"

#include <algorithm>
#include <functional>
#include <numeric>
#include <set>
#include <stdexcept>

namespace qp {

namespace {

const std::string kTimes = " \xC3\x97 ";
const std::string kDivide = " \xC3\xB7 ";
const std::string kMinus = " \xE2\x88\x92 ";
const std::string kSquared = "\xC2\xB2";

enum class Style { Decimal, Fraction };

struct RawQuestion {
    std::string text;
    Rational answer;
    Style style = Style::Decimal;
    std::string category;
    bool decimalShiftPlausible = false;
};

long long noTrailingZero(Random& rng, long long lo, long long hi)
{
    long long value = rng.uniformLong(lo, hi);
    while (value % 10 == 0)
        value = rng.uniformLong(lo, hi);
    return value;
}

int coprimeNumerator(Random& rng, int lo, int hi, int denominator)
{
    int value = rng.uniformInt(lo, hi);
    for (int i = 0; i < 50 && std::gcd(value, denominator) != 1; ++i)
        value = rng.uniformInt(lo, hi);
    return value;
}

std::string fraction(long long n, long long d)
{
    return std::to_string(n) + "/" + std::to_string(d);
}

RawQuestion integerMultiply(Random& rng)
{
    long long a = 0;
    long long b = 0;
    if (rng.chance(0.6)) {
        a = noTrailingZero(rng, 12, 99);
        b = noTrailingZero(rng, 12, 99);
    } else {
        a = noTrailingZero(rng, 101, 999);
        b = rng.uniformInt(3, 9);
    }
    return {std::to_string(a) + kTimes + std::to_string(b), Rational(a * b), Style::Decimal, "Multiplication", false};
}

RawQuestion decimalMultiply(Random& rng)
{
    const Rational a = Rational::fromScaled(noTrailingZero(rng, 2, 99), 1);
    const int bDecimals = rng.uniformInt(1, 2);
    const Rational b = Rational::fromScaled(noTrailingZero(rng, 11, 99), bDecimals);
    const bool swap = rng.chance(0.5);
    const Rational& left = swap ? b : a;
    const Rational& right = swap ? a : b;
    return {left.toString() + kTimes + right.toString(), a * b, Style::Decimal, "Decimals", true};
}

RawQuestion integerDivide(Random& rng)
{
    const long long divisor = rng.uniformInt(3, 25);
    const long long quotient = rng.uniformInt(12, 199);
    return {std::to_string(divisor * quotient) + kDivide + std::to_string(divisor), Rational(quotient),
        Style::Decimal, "Division", false};
}

RawQuestion decimalDivide(Random& rng)
{
    static const std::vector<std::pair<long long, int>> divisors = {
        {2, 1}, {25, 2}, {4, 1}, {5, 1}, {5, 2}, {8, 2}, {125, 3}, {15, 1}, {25, 1}, {3, 1}, {6, 1}, {12, 1}, {4, 2}};
    const auto& pick = rng.pick(divisors);
    const Rational divisor = Rational::fromScaled(pick.first, pick.second);
    const Rational quotient = Rational::fromScaled(noTrailingZero(rng, 2, 99), rng.uniformInt(0, 1));
    const Rational dividend = divisor * quotient;
    return {dividend.toString() + kDivide + divisor.toString(), quotient, Style::Decimal, "Decimals", true};
}

RawQuestion percentage(Random& rng)
{
    static const std::vector<std::pair<long long, int>> percents = {{5, 0}, {10, 0}, {125, 1}, {15, 0}, {20, 0},
        {25, 0}, {30, 0}, {35, 0}, {40, 0}, {45, 0}, {60, 0}, {65, 0}, {75, 0}, {80, 0}, {120, 0}, {150, 0},
        {175, 1}, {2, 0}, {8, 0}};
    static const std::vector<long long> multipliers = {4, 8, 10, 20, 1};
    const auto& p = rng.pick(percents);
    const Rational percent = Rational::fromScaled(p.first, p.second);
    const long long base = rng.uniformInt(3, 99) * rng.pick(multipliers);
    return {percent.toString() + "% of " + std::to_string(base), percent * Rational(base) / Rational(100),
        Style::Decimal, "Percentages", true};
}

RawQuestion fractionAddSub(Random& rng)
{
    int b = rng.uniformInt(2, 12);
    int d = rng.uniformInt(2, 12);
    while (d == b)
        d = rng.uniformInt(2, 12);
    int a = coprimeNumerator(rng, 1, b - 1, b);
    int c = coprimeNumerator(rng, 1, d - 1, d);
    const bool add = rng.chance(0.55);
    if (!add && Rational(a, b) < Rational(c, d)) {
        std::swap(a, c);
        std::swap(b, d);
    }
    const Rational result = add ? Rational(a, b) + Rational(c, d) : Rational(a, b) - Rational(c, d);
    return {fraction(a, b) + (add ? " + " : kMinus) + fraction(c, d), result, Style::Fraction, "Fractions", false};
}

RawQuestion fractionMulDiv(Random& rng)
{
    const int b = rng.uniformInt(2, 12);
    const int d = rng.uniformInt(2, 12);
    const int a = coprimeNumerator(rng, 1, b + 3, b);
    const int c = coprimeNumerator(rng, 1, d + 3, d);
    const bool multiply = rng.chance(0.6);
    const Rational result = multiply ? Rational(a, b) * Rational(c, d) : Rational(a, b) / Rational(c, d);
    return {fraction(a, b) + (multiply ? kTimes : kDivide) + fraction(c, d), result, Style::Fraction, "Fractions",
        false};
}

RawQuestion fractionOf(Random& rng)
{
    static const std::vector<int> denominators = {3, 4, 5, 6, 7, 8, 9, 12, 16};
    const int d = rng.pick(denominators);
    const int n = coprimeNumerator(rng, 1, d - 1, d);
    const long long base = static_cast<long long>(d) * rng.uniformInt(3, 30);
    return {fraction(n, d) + " of " + std::to_string(base), Rational(n * base, d), Style::Decimal, "Fractions",
        false};
}

RawQuestion fractionToDecimal(Random& rng)
{
    static const std::vector<int> denominators = {4, 8, 16, 20, 25, 40, 32, 50, 80};
    const int d = rng.pick(denominators);
    const int n = coprimeNumerator(rng, 1, d + d / 2, d);
    return {fraction(n, d) + " as a decimal", Rational(n, d), Style::Decimal, "Conversions", true};
}

RawQuestion decimalAdd(Random& rng)
{
    const Rational a = Rational::fromScaled(noTrailingZero(rng, 101, 9999), rng.uniformInt(1, 3));
    const Rational b = Rational::fromScaled(noTrailingZero(rng, 101, 9999), rng.uniformInt(1, 3));
    return {a.toString() + " + " + b.toString(), a + b, Style::Decimal, "Addition", false};
}

RawQuestion decimalSubtract(Random& rng)
{
    Rational a;
    Rational b;
    if (rng.chance(0.35)) {
        static const std::vector<long long> rounds = {1, 10, 100, 1000};
        a = Rational(rng.pick(rounds) * rng.uniformInt(1, 9));
        b = Rational::fromScaled(noTrailingZero(rng, 1, a.num() * 100 - 1), 2);
    } else {
        a = Rational::fromScaled(noTrailingZero(rng, 1001, 99999), rng.uniformInt(1, 3));
        b = Rational::fromScaled(noTrailingZero(rng, 101, 9999), rng.uniformInt(1, 3));
        if (a < b)
            std::swap(a, b);
    }
    return {a.toString() + kMinus + b.toString(), a - b, Style::Decimal, "Subtraction", false};
}

RawQuestion square(Random& rng)
{
    if (rng.chance(0.25)) {
        const Rational x = Rational::fromScaled(noTrailingZero(rng, 11, 99), 1);
        return {x.toString() + kSquared, x * x, Style::Decimal, "Squares", true};
    }
    const long long n = rng.uniformInt(11, 99);
    return {std::to_string(n) + kSquared, Rational(n * n), Style::Decimal, "Squares", false};
}

RawQuestion mixed(Random& rng)
{
    const long long a = rng.uniformInt(11, 39);
    const long long b = rng.uniformInt(3, 12);
    const long long c = rng.uniformInt(10, 199);
    if (rng.chance(0.5) && a * b > c)
        return {std::to_string(a) + kTimes + std::to_string(b) + kMinus + std::to_string(c), Rational(a * b - c),
            Style::Decimal, "Mixed", false};
    return {std::to_string(a) + kTimes + std::to_string(b) + " + " + std::to_string(c), Rational(a * b + c),
        Style::Decimal, "Mixed", false};
}

std::string display(const Rational& value, Style style)
{
    return style == Style::Fraction ? value.toFractionString() : value.toString();
}

std::vector<Rational> decimalDistractors(const Rational& x, bool shiftPlausible, Random& rng)
{
    const int places = std::max(0, x.decimalPlaces());
    const Rational unit(1, pow10(places));

    std::vector<Rational> close;
    for (int k = 1; k <= 9; ++k) {
        close.push_back(x + unit * Rational(k));
        close.push_back(x - unit * Rational(k));
    }
    std::vector<Rational> far = {x + unit * Rational(10), x - unit * Rational(10), x + unit * Rational(100),
        x - unit * Rational(100), x + unit * Rational(20), x - unit * Rational(20)};
    std::vector<Rational> shifted = {x * Rational(10), x / Rational(10)};

    rng.shuffle(close.begin(), close.end());
    rng.shuffle(far.begin(), far.end());
    rng.shuffle(shifted.begin(), shifted.end());

    std::vector<Rational> ordered;
    if (shiftPlausible && rng.chance(0.6))
        ordered.push_back(shifted.front());
    if (rng.chance(0.5))
        ordered.push_back(far.front());
    ordered.insert(ordered.end(), close.begin(), close.end());
    ordered.insert(ordered.end(), far.begin(), far.end());
    ordered.insert(ordered.end(), shifted.begin(), shifted.end());
    return ordered;
}

std::vector<Rational> fractionDistractors(const Rational& x, Random& rng)
{
    const long long n = x.num();
    const long long d = x.den();
    std::vector<Rational> out;
    auto add = [&](long long num, long long den) {
        if (den > 0 && num > 0)
            out.emplace_back(num, den);
    };
    add(n + 1, d);
    add(n - 1, d);
    add(n, d + 1);
    add(n, d - 1);
    add(n + 2, d);
    add(n, d + 2);
    add(n + 1, d + 1);
    add(n - 1, d + 1);
    add(d, n);
    add(n * 2, d * 3);
    rng.shuffle(out.begin(), out.end());
    return out;
}

} // namespace

MultipleChoiceQuestion EightyInEightGenerator::next(Random& rng, int optionCount) const
{
    using Factory = std::function<RawQuestion(Random&)>;
    static const std::vector<std::pair<Factory, int>> factories = {
        {integerMultiply, 4},
        {decimalMultiply, 4},
        {integerDivide, 2},
        {decimalDivide, 3},
        {percentage, 3},
        {fractionAddSub, 3},
        {fractionMulDiv, 2},
        {fractionOf, 2},
        {fractionToDecimal, 2},
        {decimalAdd, 3},
        {decimalSubtract, 3},
        {square, 2},
        {mixed, 2},
    };

    int totalWeight = 0;
    for (const auto& f : factories)
        totalWeight += f.second;
    int roll = rng.uniformInt(1, totalWeight);
    const Factory* chosen = &factories.front().first;
    for (const auto& f : factories) {
        roll -= f.second;
        if (roll <= 0) {
            chosen = &f.first;
            break;
        }
    }

    const RawQuestion raw = (*chosen)(rng);
    optionCount = std::clamp(optionCount, 2, 6);

    std::vector<Rational> candidates = raw.style == Style::Fraction
        ? fractionDistractors(raw.answer, rng)
        : decimalDistractors(raw.answer, raw.decimalShiftPlausible, rng);

    const std::string correctText = display(raw.answer, raw.style);
    std::set<std::string> used = {correctText};
    std::vector<std::string> wrong;
    for (const Rational& c : candidates) {
        if (static_cast<int>(wrong.size()) >= optionCount - 1)
            break;
        if (raw.answer > Rational(0) && c <= Rational(0))
            continue;
        const std::string text = display(c, raw.style);
        if (used.insert(text).second)
            wrong.push_back(text);
    }
    for (long long k = 11; static_cast<int>(wrong.size()) < optionCount - 1; ++k) {
        const std::string text = display(raw.answer + Rational(k), raw.style);
        if (used.insert(text).second)
            wrong.push_back(text);
    }

    MultipleChoiceQuestion q;
    q.text = raw.text;
    q.category = raw.category;
    q.answer = raw.answer;
    q.options = wrong;
    q.options.push_back(correctText);
    rng.shuffle(q.options.begin(), q.options.end());
    q.correctIndex = static_cast<int>(
        std::find(q.options.begin(), q.options.end(), correctText) - q.options.begin());
    return q;
}

void EightyInEightSession::start(const EightyInEightSettings& settings, Random& rng)
{
    settings_ = settings;
    settings_.questionCount = std::max(1, settings_.questionCount);
    questions_.clear();
    EightyInEightGenerator generator;
    while (static_cast<int>(questions_.size()) < settings_.questionCount) {
        MultipleChoiceQuestion q = generator.next(rng, settings_.optionCount);
        if (!questions_.empty() && questions_.back().text == q.text)
            continue;
        questions_.push_back(std::move(q));
    }
    responses_.assign(questions_.size(), NotReached);
    index_ = 0;
    finished_ = false;
}

const MultipleChoiceQuestion& EightyInEightSession::current() const
{
    if (questions_.empty())
        throw std::logic_error("EightyInEightSession has not been started");
    return questions_[static_cast<std::size_t>(std::min(index_, total() - 1))];
}

bool EightyInEightSession::answer(int optionIndex)
{
    if (finished_)
        return false;
    responses_[static_cast<std::size_t>(index_)] = optionIndex;
    const bool correct = optionIndex == questions_[static_cast<std::size_t>(index_)].correctIndex;
    advance();
    return correct;
}

void EightyInEightSession::skip()
{
    if (finished_)
        return;
    responses_[static_cast<std::size_t>(index_)] = Skipped;
    advance();
}

void EightyInEightSession::finish()
{
    finished_ = true;
}

void EightyInEightSession::advance()
{
    ++index_;
    if (index_ >= total())
        finished_ = true;
}

int EightyInEightSession::correct() const
{
    int count = 0;
    for (std::size_t i = 0; i < questions_.size(); ++i)
        if (responses_[i] == questions_[i].correctIndex)
            ++count;
    return count;
}

int EightyInEightSession::wrong() const
{
    int count = 0;
    for (std::size_t i = 0; i < questions_.size(); ++i)
        if (responses_[i] >= 0 && responses_[i] != questions_[i].correctIndex)
            ++count;
    return count;
}

int EightyInEightSession::skipped() const
{
    return static_cast<int>(std::count(responses_.begin(), responses_.end(), Skipped));
}

int EightyInEightSession::score() const
{
    return correct() - (settings_.negativeMarking ? wrong() : 0);
}

} // namespace qp
