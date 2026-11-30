#pragma once

#include <QMarginsF>
#include <QObject>
#include <QPointer>
#include <QWindow>
#include <QtQml/qqmlregistration.h>

// Space the system UI (status bar, navigation / gesture bar, notch) takes out of the app window,
// in device-independent pixels. Zero on desktop and wherever the platform already keeps the
// window clear of the system bars.
class DeviceInsets : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(qreal top READ top NOTIFY changed)
    Q_PROPERTY(qreal bottom READ bottom NOTIFY changed)
    Q_PROPERTY(qreal left READ left NOTIFY changed)
    Q_PROPERTY(qreal right READ right NOTIFY changed)
    Q_PROPERTY(bool mobile READ mobile CONSTANT)

public:
    explicit DeviceInsets(QObject* parent = nullptr);

    qreal top() const { return margins_.top(); }
    qreal bottom() const { return margins_.bottom(); }
    qreal left() const { return margins_.left(); }
    qreal right() const { return margins_.right(); }
    static bool mobile();

    // Starts tracking the given top-level window.
    Q_INVOKABLE void attach(QWindow* window);
    void setMargins(const QMarginsF& margins);

signals:
    void changed();

private:
    void refresh();
    void watchScreen(QScreen* screen);

    QPointer<QWindow> window_;
    QMetaObject::Connection screenGeometry_;
    QMetaObject::Connection screenOrientation_;
    QMarginsF margins_;
};
