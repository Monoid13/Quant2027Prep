#pragma once

#include "timedgame.h"

#include "quantcore/eighty_in_eight.hpp"

#include <QStringList>
#include <QVariantList>

class EightyInEightGame : public TimedGame {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int questionCount READ questionCount WRITE setQuestionCount NOTIFY settingsChanged)
    Q_PROPERTY(bool negativeMarking READ negativeMarking WRITE setNegativeMarking NOTIFY settingsChanged)
    Q_PROPERTY(bool showFeedback READ showFeedback WRITE setShowFeedback NOTIFY settingsChanged)

    Q_PROPERTY(int questionIndex READ questionIndex NOTIFY questionChanged)
    Q_PROPERTY(int totalQuestions READ totalQuestions NOTIFY questionChanged)
    Q_PROPERTY(QString questionText READ questionText NOTIFY questionChanged)
    Q_PROPERTY(QString category READ category NOTIFY questionChanged)
    Q_PROPERTY(QStringList options READ options NOTIFY questionChanged)

    Q_PROPERTY(int correctCount READ correctCount NOTIFY scoreChanged)
    Q_PROPERTY(int wrongCount READ wrongCount NOTIFY scoreChanged)
    Q_PROPERTY(int skippedCount READ skippedCount NOTIFY scoreChanged)
    Q_PROPERTY(int score READ score NOTIFY scoreChanged)

public:
    explicit EightyInEightGame(QObject* parent = nullptr);

    int questionCount() const { return settings_.questionCount; }
    void setQuestionCount(int count);
    bool negativeMarking() const { return settings_.negativeMarking; }
    void setNegativeMarking(bool value);
    bool showFeedback() const { return showFeedback_; }
    void setShowFeedback(bool value);

    int questionIndex() const;
    int totalQuestions() const { return session_.total(); }
    QString questionText() const;
    QString category() const;
    QStringList options() const;

    int correctCount() const { return session_.correct(); }
    int wrongCount() const { return session_.wrong(); }
    int skippedCount() const { return session_.skipped(); }
    int score() const { return session_.score(); }

    Q_INVOKABLE void start();
    Q_INVOKABLE void answer(int optionIndex);
    Q_INVOKABLE void skip();
    // Every question that was answered wrongly or skipped.
    Q_INVOKABLE QVariantList review() const;

signals:
    void settingsChanged();
    void questionChanged();
    void scoreChanged();
    void answered(bool correct);

protected:
    void onGameOver() override;

private:
    void afterResponse();
    void saveSettings() const;

    qp::EightyInEightSettings settings_;
    qp::EightyInEightSession session_;
    bool showFeedback_ = true;
};
