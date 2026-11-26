import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: key
    property string label: ""
    property bool emphasised: false
    signal tapped()

    Layout.fillWidth: true
    Layout.preferredHeight: 56
    implicitWidth: 80
    radius: 12
    color: area.pressed ? Theme.border : (emphasised ? Theme.surfaceHigh : Theme.surface)
    border.color: Theme.border

    Label {
        anchors.centerIn: parent
        text: key.label
        color: Theme.text
        font.pixelSize: 24
        font.bold: !key.emphasised
    }

    MouseArea {
        id: area
        anchors.fill: parent
        // Fire on press rather than release: speed matters in timed drills.
        onPressed: key.tapped()
    }
}
