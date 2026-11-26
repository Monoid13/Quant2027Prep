#include "kellygame.h"

#include <QSettings>
#include <QVariantMap>

#include <algorithm>
#include <cmath>

KellyGame::KellyGame(QObject* parent)
    : QObject(parent)
{
    settings_.rounds = QSettings().value(QStringLiteral("kelly/rounds"), 20).toInt();
}

void KellyGame::setRounds(int value)
{
    value = std::clamp(value, 5, 100);
    if (value == settings_.rounds)
        return;
    settings_.rounds = value;
    emit settingsChanged();
    if (!game_.started())
        emit stateChanged();
}

QVariantList KellyGame::history() const
{
    QVariantList list;
    for (const qp::KellyRound& r : game_.history()) {
        QVariantMap m;
        m["winProbability"] = r.bet.winProbability;
        m["odds"] = r.bet.odds;
        m["fraction"] = r.fraction;
        m["kellyFraction"] = r.bet.kellyFraction();
        m["won"] = r.won;
        m["bankrollBefore"] = r.bankrollBefore;
        m["bankrollAfter"] = r.bankrollAfter;
        m["kellyBankrollAfter"] = r.kellyBankrollAfter;
        list << m;
    }
    return list;
}

void KellyGame::start()
{
    QSettings().setValue(QStringLiteral("kelly/rounds"), settings_.rounds);
    game_.start(settings_, rng_);
    lastMessage_.clear();
    emit stateChanged();
}

void KellyGame::reset()
{
    game_ = qp::KellyGame();
    lastMessage_.clear();
    emit stateChanged();
}

void KellyGame::bet(double fraction)
{
    if (!running())
        return;
    const qp::KellyRound r = game_.placeBet(fraction, rng_);
    const double change = r.bankrollAfter - r.bankrollBefore;
    const QString amount = QString::number(std::fabs(change), 'f', 2);
    const QString kelly = QString::number(std::lround(r.bet.kellyFraction() * 100));
    lastWon_ = r.won;
    if (r.fraction <= 0.0)
        lastMessage_ = QStringLiteral("You sat out and the bet %1. Kelly stake was %2%.")
                           .arg(r.won ? QStringLiteral("won") : QStringLiteral("lost"), kelly);
    else
        lastMessage_ = QStringLiteral("%1 %2%3. Kelly stake was %4%.")
                           .arg(r.won ? QStringLiteral("Won!") : QStringLiteral("Lost."),
                               change >= 0 ? QStringLiteral("+$") : QStringLiteral("−$"), amount, kelly);
    emit stateChanged();
    if (game_.finished())
        emit gameOver();
}
