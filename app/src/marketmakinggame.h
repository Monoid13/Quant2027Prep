#pragma once

#include "quantcore/market_making.hpp"

#include <QObject>
#include <QStringList>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>

class MarketMakingGame : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int hiddenCards READ hiddenCards WRITE setHiddenCards NOTIFY settingsChanged)
    Q_PROPERTY(double maxSpread READ maxSpread WRITE setMaxSpread NOTIFY settingsChanged)
    // 0 = relaxed, 1 = standard, 2 = sharp counterparty
    Q_PROPERTY(int difficulty READ difficulty WRITE setDifficulty NOTIFY settingsChanged)

    Q_PROPERTY(bool running READ running NOTIFY stateChanged)
    Q_PROPERTY(bool finished READ finished NOTIFY stateChanged)
    Q_PROPERTY(int quoteNumber READ quoteNumber NOTIFY stateChanged)
    Q_PROPERTY(int totalQuotes READ totalQuotes NOTIFY stateChanged)
    Q_PROPERTY(QStringList revealedCards READ revealedCards NOTIFY stateChanged)
    Q_PROPERTY(QStringList allCards READ allCards NOTIFY stateChanged)
    Q_PROPERTY(int minimumValue READ minimumValue NOTIFY stateChanged)
    Q_PROPERTY(int maximumValue READ maximumValue NOTIFY stateChanged)
    Q_PROPERTY(int position READ position NOTIFY stateChanged)
    Q_PROPERTY(double cash READ cash NOTIFY stateChanged)
    Q_PROPERTY(double pnl READ pnl NOTIFY stateChanged)
    Q_PROPERTY(double edgeCaptured READ edgeCaptured NOTIFY stateChanged)
    Q_PROPERTY(int settlementValue READ settlementValue NOTIFY stateChanged)
    Q_PROPERTY(QVariantList trades READ trades NOTIFY stateChanged)
    Q_PROPERTY(QString lastMessage READ lastMessage NOTIFY stateChanged)

public:
    explicit MarketMakingGame(QObject* parent = nullptr);

    int hiddenCards() const { return settings_.hiddenCards; }
    void setHiddenCards(int count);
    double maxSpread() const { return settings_.maxSpread; }
    void setMaxSpread(double spread);
    int difficulty() const { return difficulty_; }
    void setDifficulty(int level);

    bool running() const { return game_.started() && !game_.finished(); }
    bool finished() const { return game_.finished(); }
    int quoteNumber() const { return game_.quoteNumber(); }
    int totalQuotes() const { return game_.started() ? game_.totalQuotes() : settings_.hiddenCards; }
    QStringList revealedCards() const;
    QStringList allCards() const;
    int minimumValue() const { return game_.started() ? game_.minimumValue() : 0; }
    int maximumValue() const { return game_.started() ? game_.maximumValue() : 0; }
    int position() const { return game_.position(); }
    double cash() const { return game_.cash(); }
    double pnl() const { return game_.started() ? game_.pnl() : 0.0; }
    double edgeCaptured() const { return game_.edgeCaptured(); }
    int settlementValue() const { return finished() ? game_.settlementValue() : 0; }
    QVariantList trades() const;
    QString lastMessage() const { return lastMessage_; }

    Q_INVOKABLE void start();
    Q_INVOKABLE void reset();
    // Returns an empty string when the quote was accepted, otherwise the reason it was rejected.
    Q_INVOKABLE QString submitQuote(const QString& bid, const QString& ask);

signals:
    void settingsChanged();
    void stateChanged();
    void gameOver();

private:
    void saveSettings() const;

    qp::MarketMakingSettings settings_;
    qp::MarketMakingGame game_;
    qp::Random rng_;
    int difficulty_ = 1;
    QString lastMessage_;
};
