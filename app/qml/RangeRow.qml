import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// "(a to b) op (c to d)" editor for Zetamac operand ranges.
RowLayout {
    id: row
    property string symbol: "+"
    property int leftMin: 0
    property int leftMax: 0
    property int rightMin: 0
    property int rightMax: 0
    signal edited(int leftMin, int leftMax, int rightMin, int rightMax)

    spacing: 4

    component NumberField: TextField {
        implicitWidth: 52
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
    Label { text: "to"; color: Theme.textMuted; font.pixelSize: 12 }
    NumberField { id: lMax; text: row.leftMax }
    Label { text: ")"; color: Theme.textMuted }
    Label { text: row.symbol; color: Theme.accent; font.bold: true; font.pixelSize: 16 }
    Label { text: "("; color: Theme.textMuted }
    NumberField { id: rMin; text: row.rightMin }
    Label { text: "to"; color: Theme.textMuted; font.pixelSize: 12 }
    NumberField { id: rMax; text: row.rightMax }
    Label { text: ")"; color: Theme.textMuted }
}
