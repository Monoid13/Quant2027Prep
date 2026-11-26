import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: card
    default property alias content: column.data
    property string title: ""
    property int spacing: 10

    Layout.fillWidth: true
    implicitHeight: column.implicitHeight + 32
    radius: Theme.radius
    color: Theme.surface
    border.color: Theme.border

    ColumnLayout {
        id: column
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.margins: 16
        spacing: card.spacing

        Label {
            visible: card.title !== ""
            text: card.title
            color: Theme.textMuted
            font.pixelSize: 12
            font.bold: true
            font.letterSpacing: 1.2
            font.capitalization: Font.AllUppercase
        }
    }
}
