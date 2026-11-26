#pragma once

#include "quantcore/kelly.hpp"

#include <QObject>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>

class KellyGame : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int rounds READ rounds WRITE setRounds NOTIFY settingsChanged)

    Q_PROPERTY(bool running READ running NOTIFY stateChanged)
    Q_PROPERTY(bool finished READ finished NOTIFY stateChanged)
    Q_PROPERTY(int round READ round NOTIFY stateChanged)
    Q_PROPERTY(int totalRounds READ totalRounds NOTIFY stateChanged)
    Q_PROPERTY(double bankroll READ bankroll NOTIFY stateChanged)
    Q_PROPERTY(double kellyBankroll READ kellyBankroll NOTIFY stateChanged)
    Q_PROPERTY(double startingBankroll READ startingBankroll CONSTANT)
    Q_PROPERTY(double winProbability READ winProbability NOTIFY stateChanged)
    Q_PROPERTY(double odds READ odds NOTIFY stateChanged)
    Q_PROPERTY(QVariantList history READ history NOTIFY stateChanged)
    Q_PROPERTY(QString lastMessage READ lastMessage NOTIFY stateChanged)
    Q_PROPERTY(bool lastWon READ lastWon NOTIFY stateChanged)

public:
    explicit KellyGame(QObject* parent = nullptr);

    int rounds() const { return settings_.rounds; }
    void setRounds(int value);

    bool running() const { return game_.started() && !game_.finished(); }
    bool finished() const { return game_.finished(); }
    int round() const { return game_.round(); }
    int totalRounds() const { return game_.started() ? game_.totalRounds() : settings_.rounds; }
    double bankroll() const { return game_.started() ? game_.bankroll() : settings_.startingBankroll; }
    double kellyBankroll() const { return game_.started() ? game_.kellyBankroll() : settings_.startingBankroll; }
    double startingBankroll() const { return settings_.startingBankroll; }
    double winProbability() const { return game_.currentBet().winProbability; }
    double odds() const { return game_.currentBet().odds; }
    QVariantList history() const;
    QString lastMessage() const { return lastMessage_; }
    bool lastWon() const { return lastWon_; }

    Q_INVOKABLE void start();
    Q_INVOKABLE void reset();
    Q_INVOKABLE void bet(double fraction);

signals:
    void settingsChanged();
    void stateChanged();
    void gameOver();

private:
    qp::KellySettings settings_;
    qp::KellyGame game_;
    qp::Random rng_;
    QString lastMessage_;
    bool lastWon_ = false;
};
