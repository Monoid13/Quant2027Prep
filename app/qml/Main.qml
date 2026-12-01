import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts
import QuantPrep

ApplicationWindow {
    id: window
    readonly property bool mobile: DeviceInsets.mobile

    // Phones and tablets always get the whole screen. On desktop, open a phone-shaped window
    // that fits on the monitor.
    width: mobile ? Screen.width : 412
    height: mobile ? Screen.height : Math.max(560, Math.min(880, Screen.desktopAvailableHeight - 64))
    minimumWidth: mobile ? 0 : 320
    minimumHeight: mobile ? 0 : 480
    visible: true
    title: "QuantPrep"
    color: Theme.background
    // The bundled font (see main.cpp) has every symbol the app draws; controls inherit it.
    font.family: "DejaVu Sans"

    Material.theme: Material.Dark
    Material.accent: Theme.accent
    Material.primary: Theme.surface
    Material.background: Theme.background
    Material.foreground: Theme.text

    Component.onCompleted: DeviceInsets.attach(window)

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
        // Keep the title clear of the status bar and any notch.
        implicitHeight: 56 + DeviceInsets.top

        RowLayout {
            anchors.fill: parent
            anchors.topMargin: DeviceInsets.top
            anchors.leftMargin: 4 + DeviceInsets.left
            anchors.rightMargin: 4 + DeviceInsets.right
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
            // Pages can put actions here with `property Component headerActions`.
            Loader {
                sourceComponent: stack.currentItem && stack.currentItem.headerActions
                                 ? stack.currentItem.headerActions : null
            }
        }
    }

    StackView {
        id: stack
        anchors.fill: parent
        // Keep content above the navigation / gesture bar.
        anchors.bottomMargin: DeviceInsets.bottom
        anchors.leftMargin: DeviceInsets.left
        anchors.rightMargin: DeviceInsets.right
        initialItem: HomePage {}
    }
}
