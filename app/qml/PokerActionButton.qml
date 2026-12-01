import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Fold / call / raise button with an optional plain-language caption and a "suggested" glow.
AbstractButton {
    id: control
    property color fill: Theme.accent
    property string caption: ""
    property bool suggested: false

    Layout.fillWidth: true
    implicitHeight: caption !== "" ? 56 : 48
    implicitWidth: 90

    background: Rectangle {
        radius: 12
        color: !control.enabled ? Theme.surfaceHigh : control.down ? Qt.darker(control.fill, 1.25) : control.fill
        border.width: control.suggested ? 3 : 0
        border.color: Theme.text
    }

    contentItem: Item {
      Column {
        anchors.centerIn: parent
        width: parent.width
        spacing: 0
        Label {
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
            text: control.text
            color: control.enabled ? "#0B0F16" : Theme.textMuted
            font.pixelSize: 15
            font.bold: true
            elide: Text.ElideRight
        }
        Label {
            width: parent.width
            visible: control.caption !== ""
            horizontalAlignment: Text.AlignHCenter
            text: control.caption
            color: control.enabled ? "#1B2433" : Theme.textMuted
            font.pixelSize: 11
            elide: Text.ElideRight
        }
      }
    }
}
