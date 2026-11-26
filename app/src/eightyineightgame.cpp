#include "eightyineightgame.h"

#include <QSettings>
#include <QVariantMap>

#include <algorithm>

EightyInEightGame::EightyInEightGame(QObject* parent)
    : TimedGame(parent)
{
    QSettings s;
    s.beginGroup(QStringLiteral("eightyInEight"));
    settings_.questionCount = s.value("questionCount", 80).toInt();
    settings_.negativeMarking = s.value("negativeMarking", true).toBool();
    showFeedback_ = s.value("showFeedback", true).toBool();
    setDurationSeconds(s.value("duration", 480).toInt());
    s.endGroup();
}

void EightyInEightGame::setQuestionCount(int count)
{
    count = std::clamp(count, 5, 200);
    if (count == settings_.questionCount || running())
        return;
    settings_.questionCount = count;
    emit settingsChanged();
}

void EightyInEightGame::setNegativeMarking(bool value)
{
    if (value == settings_.negativeMarking || running())
        return;
    settings_.negativeMarking = value;
    emit settingsChanged();
}

void EightyInEightGame::setShowFeedback(bool value)
{
    if (value == showFeedback_)
        return;
    showFeedback_ = value;
    emit settingsChanged();
}

int EightyInEightGame::questionIndex() const
{
    return std::min(session_.index(), std::max(0, session_.total() - 1));
}

QString EightyInEightGame::questionText() const
{
    return session_.total() ? QString::fromStdString(session_.current().text) : QString();
}

QString EightyInEightGame::category() const
{
    return session_.total() ? QString::fromStdString(session_.current().category) : QString();
}

QStringList EightyInEightGame::options() const
{
    QStringList list;
    if (session_.total())
        for (const std::string& o : session_.current().options)
            list << QString::fromStdString(o);
    return list;
}

void EightyInEightGame::start()
{
    settings_.durationSeconds = durationSeconds();
    saveSettings();
    session_.start(settings_, rng_);
    emit questionChanged();
    emit scoreChanged();
    beginClock();
}

void EightyInEightGame::answer(int optionIndex)
{
    if (!running())
        return;
    const bool correct = session_.answer(optionIndex);
    emit answered(correct);
    afterResponse();
}

void EightyInEightGame::skip()
{
    if (!running())
        return;
    session_.skip();
    afterResponse();
}

void EightyInEightGame::afterResponse()
{
    emit scoreChanged();
    if (session_.finished())
        endGame();
    else
        emit questionChanged();
}

void EightyInEightGame::onGameOver()
{
    session_.finish();
    emit scoreChanged();
}

QVariantList EightyInEightGame::review() const
{
    QVariantList list;
    const auto& questions = session_.questions();
    const auto& responses = session_.responses();
    for (std::size_t i = 0; i < questions.size(); ++i) {
        const auto& q = questions[i];
        const int response = responses[i];
        if (response == q.correctIndex || response == qp::EightyInEightSession::NotReached)
            continue;
        QVariantMap item;
        item["number"] = static_cast<int>(i) + 1;
        item["question"] = QString::fromStdString(q.text);
        item["correct"] = QString::fromStdString(q.options[static_cast<std::size_t>(q.correctIndex)]);
        if (response >= 0)
            item["given"] = QString::fromStdString(q.options[static_cast<std::size_t>(response)]);
        item["status"] = response >= 0 ? QStringLiteral("wrong") : QStringLiteral("skipped");
        list << item;
    }
    return list;
}

void EightyInEightGame::saveSettings() const
{
    QSettings s;
    s.beginGroup(QStringLiteral("eightyInEight"));
    s.setValue("questionCount", settings_.questionCount);
    s.setValue("negativeMarking", settings_.negativeMarking);
    s.setValue("showFeedback", showFeedback_);
    s.setValue("duration", durationSeconds());
    s.endGroup();
}
