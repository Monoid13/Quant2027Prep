#include "sequencegame.h"

#include "quantcore/rational.hpp"

#include <QSettings>
#include <QVariantMap>

SequenceGame::SequenceGame(QObject* parent)
    : TimedGame(parent)
{
    QSettings s;
    setDurationSeconds(s.value(QStringLiteral("sequences/duration"), 180).toInt());
}

void SequenceGame::setInput(const QString& text)
{
    const QString trimmed = text.left(14);
    if (trimmed == input_)
        return;
    input_ = trimmed;
    emit inputChanged();
}

void SequenceGame::pressKey(const QString& key)
{
    if (!running())
        return;
    if (key == QLatin1String("back"))
        setInput(input_.left(input_.size() - 1));
    else if (key == QLatin1String("clear"))
        setInput(QString());
    else if (key == QLatin1String("-"))
        setInput(input_.startsWith('-') ? input_.mid(1) : QStringLiteral("-") + input_);
    else if (key == QLatin1String("enter"))
        submit();
    else if (key.size() == 1 && key.at(0).isDigit())
        setInput(input_ + key);
}

void SequenceGame::start()
{
    QSettings().setValue(QStringLiteral("sequences/duration"), durationSeconds());
    correct_ = wrong_ = skipped_ = 0;
    misses_.clear();
    lastOutcome_.clear();
    lastFeedback_.clear();
    emit scoreChanged();
    emit feedbackChanged();
    beginClock();
    nextProblem();
}

void SequenceGame::submit()
{
    if (!running() || input_.isEmpty() || input_ == QLatin1String("-"))
        return;
    const auto value = qp::Rational::parse(input_.toStdString());
    if (value && *value == qp::Rational(problem_.answer)) {
        ++correct_;
        record(QStringLiteral("correct"), input_);
    } else {
        ++wrong_;
        record(QStringLiteral("wrong"), input_);
    }
}

void SequenceGame::skip()
{
    if (!running())
        return;
    ++skipped_;
    record(QStringLiteral("skipped"), QString());
}

void SequenceGame::record(const QString& outcome, const QString& given)
{
    const QString rule = QString::fromStdString(problem_.rule);
    const QString answer = QString::number(problem_.answer);
    lastOutcome_ = outcome;
    if (outcome == QLatin1String("correct"))
        lastFeedback_ = QStringLiteral("Correct — %1").arg(rule);
    else
        lastFeedback_ = QStringLiteral("Answer was %1 — %2").arg(answer, rule);

    if (outcome != QLatin1String("correct")) {
        QVariantMap miss;
        miss["terms"] = termsText_;
        miss["answer"] = answer;
        miss["given"] = given;
        miss["rule"] = rule;
        miss["status"] = outcome;
        misses_ << miss;
    }
    emit scoreChanged();
    emit feedbackChanged();
    nextProblem();
}

void SequenceGame::nextProblem()
{
    problem_ = generator_.next(rng_);
    termsText_ = QString::fromStdString(qp::SequenceGenerator::formatTerms(problem_.terms)) + QStringLiteral(", ?");
    emit problemChanged();
    setInput(QString());
}
