import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

AbstractButton {
    id: control
    property color fill: Theme.accent
    property color textColor: Theme.accentText
    property color outlineTextColor: Theme.text
    property bool outlined: false

    implicitHeight: 52
    implicitWidth: Math.max(120, label.implicitWidth + 40)
    Layout.fillWidth: true
    font.pixelSize: 16
    font.bold: true

    background: Rectangle {
        radius: 12
        color: control.outlined ? (control.down ? Theme.surfaceHigh : "transparent")
                                : (!control.enabled ? Theme.surfaceHigh
                                                    : control.down ? Qt.darker(control.fill, 1.2) : control.fill)
        border.width: control.outlined ? 1 : 0
        border.color: Theme.border
    }

    contentItem: Label {
        id: label
        text: control.text
        font: control.font
        color: control.outlined ? control.outlineTextColor : (control.enabled ? control.textColor : Theme.textMuted)
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }
}
