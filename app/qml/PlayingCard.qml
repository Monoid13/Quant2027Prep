import QtQuick
import QtQuick.Controls

Rectangle {
    id: card
    property string label: ""
    property bool faceDown: label === ""
    readonly property bool red: label.indexOf("♥") >= 0 || label.indexOf("♦") >= 0

    implicitWidth: 46
    implicitHeight: 64
    radius: 8
    color: faceDown ? Theme.surfaceHigh : "#F7F8FA"
    border.color: faceDown ? Theme.border : "#D5DAE1"

    Label {
        anchors.centerIn: parent
        visible: !card.faceDown
        text: card.label
        color: card.red ? "#D93A3A" : "#141821"
        font.pixelSize: 17
        font.bold: true
    }

    Label {
        anchors.centerIn: parent
        visible: card.faceDown
        text: "?"
        color: Theme.textMuted
        font.pixelSize: 20
        font.bold: true
    }
}
