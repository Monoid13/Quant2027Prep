#pragma once

#include <QElapsedTimer>
#include <QObject>
#include <QTimer>
#include <QtQml/qqmlregistration.h>

#include "quantcore/random.hpp"

// Shared countdown behaviour for the timed drills.
class TimedGame : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    Q_PROPERTY(bool running READ running NOTIFY runningChanged)
    Q_PROPERTY(bool finished READ finished NOTIFY finishedChanged)
    Q_PROPERTY(double timeLeft READ timeLeft NOTIFY timeLeftChanged)
    Q_PROPERTY(double elapsedSeconds READ elapsedSeconds NOTIFY timeLeftChanged)
    Q_PROPERTY(int durationSeconds READ durationSeconds WRITE setDurationSeconds NOTIFY durationSecondsChanged)

public:
    explicit TimedGame(QObject* parent = nullptr);

    bool running() const { return running_; }
    bool finished() const { return finished_; }
    double timeLeft() const;
    double elapsedSeconds() const;

    int durationSeconds() const { return durationSeconds_; }
    void setDurationSeconds(int seconds);

    // Ends the current game early; results are still produced.
    Q_INVOKABLE void stop();
    // Returns to the set-up screen without producing results.
    Q_INVOKABLE void reset();

signals:
    void runningChanged();
    void finishedChanged();
    void timeLeftChanged();
    void durationSecondsChanged();
    void gameOver();

protected:
    void beginClock();
    void endGame();
    virtual void onGameOver() {}

    qp::Random rng_;

private:
    void tick();
    void setRunning(bool value);
    void setFinished(bool value);

    QTimer ticker_;
    QElapsedTimer clock_;
    int durationSeconds_ = 120;
    double frozenElapsed_ = 0.0;
    bool running_ = false;
    bool finished_ = false;
};
