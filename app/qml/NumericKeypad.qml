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
        // Phone layout: 1 2 3 on top, 7 8 9 at the bottom.
        model: ["1", "2", "3", "4", "5", "6", "7", "8", "9"]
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
