#pragma once

#include "timedgame.h"

#include "quantcore/sequences.hpp"

#include <QVariantList>

class SequenceGame : public TimedGame {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString termsText READ termsText NOTIFY problemChanged)
    Q_PROPERTY(QString input READ input WRITE setInput NOTIFY inputChanged)
    Q_PROPERTY(int correctCount READ correctCount NOTIFY scoreChanged)
    Q_PROPERTY(int wrongCount READ wrongCount NOTIFY scoreChanged)
    Q_PROPERTY(int skippedCount READ skippedCount NOTIFY scoreChanged)
    Q_PROPERTY(QString lastOutcome READ lastOutcome NOTIFY feedbackChanged)
    Q_PROPERTY(QString lastFeedback READ lastFeedback NOTIFY feedbackChanged)

public:
    explicit SequenceGame(QObject* parent = nullptr);

    QString termsText() const { return termsText_; }
    QString input() const { return input_; }
    void setInput(const QString& text);
    int correctCount() const { return correct_; }
    int wrongCount() const { return wrong_; }
    int skippedCount() const { return skipped_; }
    QString lastOutcome() const { return lastOutcome_; }
    QString lastFeedback() const { return lastFeedback_; }

    Q_INVOKABLE void start();
    Q_INVOKABLE void pressKey(const QString& key);
    Q_INVOKABLE void submit();
    Q_INVOKABLE void skip();
    Q_INVOKABLE QVariantList review() const { return misses_; }

signals:
    void problemChanged();
    void inputChanged();
    void scoreChanged();
    void feedbackChanged();

private:
    void record(const QString& outcome, const QString& given);
    void nextProblem();

    qp::SequenceGenerator generator_;
    qp::SequenceProblem problem_;
    QString termsText_;
    QString input_;
    int correct_ = 0;
    int wrong_ = 0;
    int skipped_ = 0;
    QString lastOutcome_;
    QString lastFeedback_;
    QVariantList misses_;
};
