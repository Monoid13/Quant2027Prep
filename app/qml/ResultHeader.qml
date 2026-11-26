import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: header
    property string label: "Score"
    property string value: ""
    property string caption: ""
    property bool highlight: false
    property color valueColor: Theme.accent

    Layout.fillWidth: true
    implicitHeight: column.implicitHeight + 40
    radius: Theme.radius
    color: Theme.surface
    border.color: highlight ? Theme.accent : Theme.border
    border.width: highlight ? 2 : 1

    ColumnLayout {
        id: column
        anchors.centerIn: parent
        width: parent.width - 32
        spacing: 4

        Label {
            Layout.alignment: Qt.AlignHCenter
            text: header.label
            color: Theme.textMuted
            font.pixelSize: 14
        }
        Label {
            Layout.alignment: Qt.AlignHCenter
            text: header.value
            color: header.valueColor
            font.pixelSize: 56
            font.bold: true
        }
        Label {
            Layout.fillWidth: true
            visible: header.caption !== ""
            horizontalAlignment: Text.AlignHCenter
            text: header.caption
            color: header.highlight ? Theme.accent : Theme.textMuted
            font.pixelSize: 14
            font.bold: header.highlight
            wrapMode: Text.WordWrap
        }
    }
}
