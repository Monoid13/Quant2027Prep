#include "quantcore/arithmetic.hpp"
#include "quantcore/eighty_in_eight.hpp"
#include "quantcore/kelly.hpp"
#include "quantcore/market_making.hpp"
#include "quantcore/rational.hpp"
#include "quantcore/sequences.hpp"

#include <cmath>
#include <functional>
#include <iostream>
#include <set>
#include <string>
#include <vector>

namespace {

int failures = 0;
int checks = 0;

void check(bool condition, const std::string& what)
{
    ++checks;
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << what << '\n';
    }
}

void testRational()
{
    using qp::Rational;
    check(Rational(2, 4) == Rational(1, 2), "2/4 normalises to 1/2");
    check(Rational(1, -3).num() == -1 && Rational(1, -3).den() == 3, "sign moves to numerator");
    check(Rational::fromScaled(1, 1) + Rational::fromScaled(2, 1) == Rational::fromScaled(3, 1), "0.1 + 0.2 == 0.3");
    check(Rational(3, 8).toString() == "0.375", "3/8 prints as 0.375");
    check(Rational(1, 3).toString() == "1/3", "1/3 prints as fraction");
    check(Rational(-5, 4).toDecimalString() == "-1.25", "negative decimals");
    check(Rational(7).toString() == "7", "integers print plainly");
    check(Rational::fromScaled(5, 2).toString() == "0.05", "leading zeros in fraction part");
    check((Rational(2, 3) * Rational(9, 4)) == Rational(3, 2), "multiplication");
    check((Rational(2, 3) / Rational(4, 9)) == Rational(3, 2), "division");
    check(Rational(1, 3) < Rational(1, 2), "comparison");

    check(Rational::parse("1.25") == Rational(5, 4), "parse decimal");
    check(Rational::parse("-3/4") == Rational(-3, 4), "parse fraction");
    check(Rational::parse(".5") == Rational(1, 2), "parse leading point");
    check(Rational::parse("\xE2\x88\x92" "2") == Rational(-2), "parse unicode minus");
    check(!Rational::parse("abc").has_value(), "reject garbage");
    check(!Rational::parse("1/0").has_value(), "reject zero denominator");
    check(!Rational::parse("").has_value(), "reject empty");
}

void testArithmetic()
{
    qp::Random rng(42);
    qp::ArithmeticGenerator gen;
    for (int i = 0; i < 2000; ++i) {
        const auto p = gen.next(rng);
        check(p.answer >= 0, "zetamac answers are non-negative");
        if (p.operation == '+' || p.operation == '-')
            check(p.answer >= 2 && p.answer <= 200, "add/sub answer range");
        if (p.operation == '*')
            check(p.answer >= 4 && p.answer <= 1200, "mul answer range");
        if (p.operation == '/')
            check(p.answer >= 2 && p.answer <= 100, "div answer range");
    }

    qp::ArithmeticSettings onlyDivision;
    onlyDivision.addition = onlyDivision.subtraction = onlyDivision.multiplication = false;
    onlyDivision.mulLeftMin = 0;
    gen.setSettings(onlyDivision);
    for (int i = 0; i < 200; ++i)
        check(gen.next(rng).operation == '/', "only division when configured");

    qp::ArithmeticSettings none;
    none.addition = none.subtraction = none.multiplication = none.division = false;
    gen.setSettings(none);
    check(gen.next(rng).operation == '+', "falls back to addition when nothing enabled");
}

void testEightyInEight()
{
    qp::Random rng(7);
    qp::EightyInEightGenerator gen;
    std::set<std::string> categories;
    for (int i = 0; i < 3000; ++i) {
        const auto q = gen.next(rng, 4);
        categories.insert(q.category);
        check(q.options.size() == 4, "four options");
        check(q.correctIndex >= 0 && q.correctIndex < 4, "correct index in range");
        std::set<std::string> unique(q.options.begin(), q.options.end());
        check(unique.size() == q.options.size(), "options are distinct: " + q.text);
        const auto parsed = qp::Rational::parse(q.options[static_cast<std::size_t>(q.correctIndex)]);
        check(parsed.has_value() && *parsed == q.answer, "correct option equals answer: " + q.text);
    }
    check(categories.size() >= 8, "question variety");

    qp::EightyInEightSettings settings;
    settings.questionCount = 10;
    qp::EightyInEightSession session;
    session.start(settings, rng);
    check(session.total() == 10 && !session.finished(), "session starts");
    session.answer(session.current().correctIndex);
    session.answer((session.current().correctIndex + 1) % 4);
    session.skip();
    check(session.correct() == 1 && session.wrong() == 1 && session.skipped() == 1, "tallies");
    check(session.score() == 0, "negative marking");
    while (!session.finished())
        session.skip();
    check(session.index() == 10, "session runs to the end");
}

void testSequences()
{
    qp::Random rng(99);
    qp::SequenceGenerator gen;
    std::set<std::string> rules;
    for (int i = 0; i < 2000; ++i) {
        const auto p = gen.next(rng);
        check(p.terms.size() >= 5, "enough terms shown");
        check(!p.rule.empty(), "rule described");
        check(std::llabs(p.answer) < 10000000, "answers stay manageable");
        rules.insert(p.rule.substr(0, 10));
    }
    check(rules.size() >= 8, "sequence variety");
    check(qp::SequenceGenerator::formatTerms({1, 2, 3}) == "1, 2, 3", "formatting");
}

void testMarketMaking()
{
    qp::Random rng(5);
    qp::MarketMakingGame game;
    qp::MarketMakingSettings settings;
    game.start(settings, rng);
    check(std::fabs(game.fairValue() - 35.0) < 1e-9, "prior fair value of five cards is 35");
    check(game.minimumValue() == 5 && game.maximumValue() == 65, "value bounds");

    check(!game.submitQuote(40, 30, rng).accepted, "crossed market rejected");
    check(!game.submitQuote(30, 40, rng).accepted, "too wide market rejected");

    while (!game.finished()) {
        const double fv = game.fairValue();
        const auto r = game.submitQuote(fv - 2, fv + 2, rng);
        check(r.accepted, "valid quote accepted");
    }
    check(game.revealedCards().size() == 5, "all cards revealed");
    double expectedPnl = game.cash() + game.position() * game.settlementValue();
    check(std::fabs(game.pnl() - expectedPnl) < 1e-9, "pnl marks to settlement");
    check(!game.submitQuote(1, 2, rng).accepted, "no quotes after finish");

    // A hopelessly mispriced market is traded against.
    game.start(settings, rng);
    const auto r = game.submitQuote(1, 2, rng);
    check(r.trade.playerQuantity < 0, "counterparty lifts a cheap offer");
}

void testKelly()
{
    qp::KellyBet bet{0.6, 1.0};
    check(std::fabs(bet.kellyFraction() - 0.2) < 1e-9, "kelly for 60% even money");
    qp::KellyBet bad{0.4, 1.0};
    check(bad.kellyFraction() == 0.0, "no bet with negative edge");
    qp::KellyBet longshot{0.3, 3.0};
    check(std::fabs(longshot.kellyFraction() - (0.9 - 0.7) / 3.0) < 1e-9, "kelly with odds");

    qp::Random rng(3);
    qp::KellyGame game;
    qp::KellySettings settings;
    settings.rounds = 15;
    game.start(settings, rng);
    while (!game.finished())
        game.placeBet(game.currentBet().kellyFraction(), rng);
    check(std::fabs(game.bankroll() - game.kellyBankroll()) < 1e-6, "kelly strategy matches benchmark");

    game.start(settings, rng);
    while (!game.finished())
        game.placeBet(1.0, rng);
    check(game.round() <= 15, "all-in game ends");
}

} // namespace

int main()
{
    testRational();
    testArithmetic();
    testEightyInEight();
    testSequences();
    testMarketMaking();
    testKelly();
    std::cout << checks - failures << "/" << checks << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
