import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

GridLayout {
    id: pad
    signal keyTapped(string key)

    columns: 3
    rowSpacing: 8
    columnSpacing: 8

    Repeater {
        model: ["7", "8", "9", "4", "5", "6", "1", "2", "3"]
        KeypadButton {
            label: modelData
            onTapped: pad.keyTapped(modelData)
        }
    }

    KeypadButton {
        emphasised: true
        label: "C"
        onTapped: pad.keyTapped("clear")
    }
    KeypadButton {
        label: "0"
        onTapped: pad.keyTapped("0")
    }
    KeypadButton {
        emphasised: true
        label: "⌫"
        onTapped: pad.keyTapped("back")
    }
}
