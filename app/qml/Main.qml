import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

ApplicationWindow {
    id: window
    width: 420
    height: 860
    visible: true
    title: "QuantPrep"
    color: Theme.background

    Material.theme: Material.Dark
    Material.accent: Theme.accent
    Material.primary: Theme.surface
    Material.background: Theme.background
    Material.foreground: Theme.text

    function openPage(name, properties) {
        stack.push(Qt.resolvedUrl(name + ".qml"), properties || {})
    }

    function goBack() {
        const page = stack.currentItem
        if (page && page.handleBack && page.handleBack())
            return
        if (stack.depth > 1)
            stack.pop()
    }

    // Android's system back button arrives as a close request: navigate back instead of exiting.
    onClosing: (close) => {
        if (Qt.platform.os === "android" && stack.depth > 1) {
            close.accepted = false
            goBack()
        }
    }

    header: ToolBar {
        Material.background: Theme.background
        Material.elevation: 0
        implicitHeight: 56

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 4
            anchors.rightMargin: 12
            spacing: 0

            ToolButton {
                visible: stack.depth > 1
                text: "‹"
                font.pixelSize: 32
                onClicked: window.goBack()
            }
            Label {
                Layout.fillWidth: true
                leftPadding: stack.depth > 1 ? 0 : 12
                text: stack.currentItem ? stack.currentItem.title : ""
                font.pixelSize: 20
                font.bold: true
                elide: Text.ElideRight
            }
        }
    }

    StackView {
        id: stack
        anchors.fill: parent
        initialItem: HomePage {}
    }
}
