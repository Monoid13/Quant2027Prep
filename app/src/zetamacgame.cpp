#include "zetamacgame.h"

#include <QSettings>

ZetamacGame::ZetamacGame(QObject* parent)
    : TimedGame(parent)
{
    setDurationSeconds(120);
    loadSettings();
    connect(this, &TimedGame::durationSecondsChanged, this, &ZetamacGame::settingsChanged);
}

bool ZetamacGame::usingDefaults() const
{
    const qp::ArithmeticSettings d;
    return settings_.addition == d.addition && settings_.subtraction == d.subtraction
        && settings_.multiplication == d.multiplication && settings_.division == d.division
        && settings_.addLeftMin == d.addLeftMin && settings_.addLeftMax == d.addLeftMax
        && settings_.addRightMin == d.addRightMin && settings_.addRightMax == d.addRightMax
        && settings_.mulLeftMin == d.mulLeftMin && settings_.mulLeftMax == d.mulLeftMax
        && settings_.mulRightMin == d.mulRightMin && settings_.mulRightMax == d.mulRightMax
        && durationSeconds() == d.durationSeconds;
}

void ZetamacGame::setInput(const QString& text)
{
    if (text == input_)
        return;
    input_ = text.left(12);
    emit inputChanged();

    if (!running())
        return;
    bool ok = false;
    const long long value = input_.toLongLong(&ok);
    if (ok && value == answer_) {
        ++score_;
        emit scoreChanged();
        emit solved();
        nextProblem();
    }
}

void ZetamacGame::pressKey(const QString& key)
{
    if (!running())
        return;
    if (key == QLatin1String("back"))
        setInput(input_.left(input_.size() - 1));
    else if (key == QLatin1String("clear"))
        setInput(QString());
    else if (key.size() == 1 && key.at(0).isDigit())
        setInput(input_ + key);
}

void ZetamacGame::start()
{
    settings_.durationSeconds = durationSeconds();
    generator_.setSettings(settings_);
    settings_ = generator_.settings();
    emit settingsChanged();
    saveSettings();

    score_ = 0;
    emit scoreChanged();
    beginClock();
    nextProblem();
}

void ZetamacGame::restoreDefaults()
{
    settings_ = qp::ArithmeticSettings();
    setDurationSeconds(settings_.durationSeconds);
    emit settingsChanged();
    saveSettings();
}

void ZetamacGame::nextProblem()
{
    const qp::ArithmeticProblem p = generator_.next(rng_);
    answer_ = p.answer;
    problem_ = QString::fromStdString(p.text);
    emit problemChanged();
    input_.clear();
    emit inputChanged();
}

void ZetamacGame::loadSettings()
{
    QSettings s;
    s.beginGroup(QStringLiteral("zetamac"));
    const qp::ArithmeticSettings d;
    settings_.addition = s.value("addition", d.addition).toBool();
    settings_.subtraction = s.value("subtraction", d.subtraction).toBool();
    settings_.multiplication = s.value("multiplication", d.multiplication).toBool();
    settings_.division = s.value("division", d.division).toBool();
    settings_.addLeftMin = s.value("addLeftMin", d.addLeftMin).toInt();
    settings_.addLeftMax = s.value("addLeftMax", d.addLeftMax).toInt();
    settings_.addRightMin = s.value("addRightMin", d.addRightMin).toInt();
    settings_.addRightMax = s.value("addRightMax", d.addRightMax).toInt();
    settings_.mulLeftMin = s.value("mulLeftMin", d.mulLeftMin).toInt();
    settings_.mulLeftMax = s.value("mulLeftMax", d.mulLeftMax).toInt();
    settings_.mulRightMin = s.value("mulRightMin", d.mulRightMin).toInt();
    settings_.mulRightMax = s.value("mulRightMax", d.mulRightMax).toInt();
    setDurationSeconds(s.value("duration", d.durationSeconds).toInt());
    s.endGroup();
}

void ZetamacGame::saveSettings() const
{
    QSettings s;
    s.beginGroup(QStringLiteral("zetamac"));
    s.setValue("addition", settings_.addition);
    s.setValue("subtraction", settings_.subtraction);
    s.setValue("multiplication", settings_.multiplication);
    s.setValue("division", settings_.division);
    s.setValue("addLeftMin", settings_.addLeftMin);
    s.setValue("addLeftMax", settings_.addLeftMax);
    s.setValue("addRightMin", settings_.addRightMin);
    s.setValue("addRightMax", settings_.addRightMax);
    s.setValue("mulLeftMin", settings_.mulLeftMin);
    s.setValue("mulLeftMax", settings_.mulLeftMax);
    s.setValue("mulRightMin", settings_.mulRightMin);
    s.setValue("mulRightMax", settings_.mulRightMax);
    s.setValue("duration", durationSeconds());
    s.endGroup();
}
