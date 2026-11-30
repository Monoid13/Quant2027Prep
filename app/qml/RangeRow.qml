import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// "(a – b) op (c – d)" editor for Zetamac operand ranges. Shrinks to fit narrow phones.
RowLayout {
    id: row
    property string symbol: "+"
    property int leftMin: 0
    property int leftMax: 0
    property int rightMin: 0
    property int rightMax: 0
    signal edited(int leftMin, int leftMax, int rightMin, int rightMax)

    Layout.fillWidth: true
    spacing: 3

    component NumberField: TextField {
        Layout.fillWidth: true
        Layout.minimumWidth: 40
        Layout.preferredWidth: 60
        Layout.maximumWidth: 84
        // Material 3 text fields pad 16 px on each side, which leaves no room for the digits.
        leftPadding: 4
        rightPadding: 4
        horizontalAlignment: Text.AlignHCenter
        inputMethodHints: Qt.ImhDigitsOnly
        validator: IntValidator { bottom: 0; top: 9999 }
        selectByMouse: true
        font.pixelSize: 15
        onEditingFinished: row.emitEdit()
    }

    function emitEdit() {
        edited(parseInt(lMin.text) || 0, parseInt(lMax.text) || 0,
               parseInt(rMin.text) || 0, parseInt(rMax.text) || 0)
    }

    Label { text: "("; color: Theme.textMuted }
    NumberField { id: lMin; text: row.leftMin }
    Label { text: "–"; color: Theme.textMuted }
    NumberField { id: lMax; text: row.leftMax }
    Label { text: ")"; color: Theme.textMuted }
    Label {
        Layout.leftMargin: 2
        Layout.rightMargin: 2
        text: row.symbol
        color: Theme.accent
        font.bold: true
        font.pixelSize: 16
    }
    Label { text: "("; color: Theme.textMuted }
    NumberField { id: rMin; text: row.rightMin }
    Label { text: "–"; color: Theme.textMuted }
    NumberField { id: rMax; text: row.rightMax }
    Label { text: ")"; color: Theme.textMuted }
}
