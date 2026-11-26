#include "marketmakinggame.h"

#include "quantcore/rational.hpp"

#include <QSettings>
#include <QVariantMap>

#include <algorithm>
#include <cmath>

namespace {

double noiseForDifficulty(int level)
{
    switch (level) {
    case 0:
        return 3.5;
    case 2:
        return 1.0;
    default:
        return 2.0;
    }
}

QString price(double value)
{
    return QString::number(value, 'g', 10);
}

} // namespace

MarketMakingGame::MarketMakingGame(QObject* parent)
    : QObject(parent)
{
    QSettings s;
    s.beginGroup(QStringLiteral("marketMaking"));
    settings_.hiddenCards = s.value("hiddenCards", 5).toInt();
    settings_.maxSpread = s.value("maxSpread", 4.0).toDouble();
    difficulty_ = std::clamp(s.value("difficulty", 1).toInt(), 0, 2);
    s.endGroup();
    settings_.counterpartyNoise = noiseForDifficulty(difficulty_);
}

void MarketMakingGame::setHiddenCards(int count)
{
    count = std::clamp(count, 2, 10);
    if (count == settings_.hiddenCards)
        return;
    settings_.hiddenCards = count;
    emit settingsChanged();
    if (!game_.started())
        emit stateChanged();
}

void MarketMakingGame::setMaxSpread(double spread)
{
    spread = std::clamp(spread, 0.5, 20.0);
    if (spread == settings_.maxSpread)
        return;
    settings_.maxSpread = spread;
    emit settingsChanged();
}

void MarketMakingGame::setDifficulty(int level)
{
    level = std::clamp(level, 0, 2);
    if (level == difficulty_)
        return;
    difficulty_ = level;
    settings_.counterpartyNoise = noiseForDifficulty(level);
    emit settingsChanged();
}

QStringList MarketMakingGame::revealedCards() const
{
    QStringList list;
    for (const qp::Card& c : game_.revealedCards())
        list << QString::fromStdString(c.label());
    return list;
}

QStringList MarketMakingGame::allCards() const
{
    QStringList list;
    if (finished())
        for (const qp::Card& c : game_.allCards())
            list << QString::fromStdString(c.label());
    return list;
}

QVariantList MarketMakingGame::trades() const
{
    QVariantList list;
    for (const qp::MarketTrade& t : game_.trades()) {
        QVariantMap m;
        m["quote"] = t.quoteNumber;
        m["bid"] = t.bid;
        m["ask"] = t.ask;
        m["quantity"] = t.playerQuantity;
        m["price"] = t.price;
        m["fairValue"] = t.fairValue;
        list << m;
    }
    return list;
}

void MarketMakingGame::start()
{
    saveSettings();
    game_.start(settings_, rng_);
    lastMessage_ = QStringLiteral("Make your first market.");
    emit stateChanged();
}

void MarketMakingGame::reset()
{
    game_ = qp::MarketMakingGame();
    lastMessage_.clear();
    emit stateChanged();
}

QString MarketMakingGame::submitQuote(const QString& bidText, const QString& askText)
{
    const auto bid = qp::Rational::parse(bidText.toStdString());
    const auto ask = qp::Rational::parse(askText.toStdString());
    if (!bid || !ask)
        return QStringLiteral("Enter a number for both the bid and the offer.");

    const qp::QuoteResult r = game_.submitQuote(bid->toDouble(), ask->toDouble(), rng_);
    if (!r.accepted)
        return QString::fromStdString(r.error);

    const qp::MarketTrade& t = r.trade;
    const QString fv = QString::number(t.fairValue, 'f', 2);
    if (t.playerQuantity > 0)
        lastMessage_ = QStringLiteral("Counterparty sold you %1 @ %2 (fair value was %3)")
                           .arg(t.playerQuantity)
                           .arg(price(t.price), fv);
    else if (t.playerQuantity < 0)
        lastMessage_ = QStringLiteral("Counterparty bought %1 from you @ %2 (fair value was %3)")
                           .arg(-t.playerQuantity)
                           .arg(price(t.price), fv);
    else
        lastMessage_ = QStringLiteral("No trade (fair value was %1)").arg(fv);

    emit stateChanged();
    if (game_.finished())
        emit gameOver();
    return QString();
}

void MarketMakingGame::saveSettings() const
{
    QSettings s;
    s.beginGroup(QStringLiteral("marketMaking"));
    s.setValue("hiddenCards", settings_.hiddenCards);
    s.setValue("maxSpread", settings_.maxSpread);
    s.setValue("difficulty", difficulty_);
    s.endGroup();
}
