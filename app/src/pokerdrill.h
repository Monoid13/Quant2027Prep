#pragma once

#include <QObject>
#include <QVariantList>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

#include <memory>

namespace hl {
struct DrillQuestion;
class Rng;
} // namespace hl

// Hold'em training drills: preflop decisions, equity estimates, pot odds, counting outs and reading
// showdowns. Questions and grading come from the poker engine; results feed the progress screen.
class PokerDrill : public QObject {
    Q_OBJECT
    QML_ELEMENT

    // "preflop", "equity", "potodds", "outs" or "showdown"
    Q_PROPERTY(QString kind READ kind WRITE setKind NOTIFY kindChanged)
    Q_PROPERTY(QVariantMap question READ question NOTIFY questionChanged)
    // Empty until answered: { correct, score, best, explanation[], streak, bestStreak }
    Q_PROPERTY(QVariantMap result READ result NOTIFY resultChanged)

public:
    explicit PokerDrill(QObject* parent = nullptr);
    ~PokerDrill() override;

    QString kind() const { return kind_; }
    void setKind(const QString& kind);
    QVariantMap question() const { return question_; }
    QVariantMap result() const { return result_; }

    Q_INVOKABLE static QVariantList drills();
    Q_INVOKABLE void next();
    // Preflop: choice index (0 fold, 1 call, 2 raise). Equity: percent 0-100. Pot odds: the option's
    // percent. Outs: the count. Showdown: player index, or -1 for a split pot.
    Q_INVOKABLE void answer(int value);

signals:
    void kindChanged();
    void questionChanged();
    void resultChanged();

private:
    QString kind_ = QStringLiteral("preflop");
    std::unique_ptr<hl::DrillQuestion> q_;
    std::unique_ptr<hl::Rng> rng_;
    QVariantMap question_;
    QVariantMap result_;
};
