import QtQuick
import QuantPrep

// A row of playing cards, e.g. hole cards or a board. Empty slots up to `slots` are drawn as outlines.
Row {
    id: row
    property var cards: []
    property int slots: 0
    property real cardWidth: 40
    property bool dimmed: false
    spacing: Math.max(2, cardWidth * 0.1)

    Repeater {
        model: Math.max(row.cards.length, row.slots)
        delegate: Item {
            implicitWidth: row.cardWidth
            implicitHeight: Math.round(row.cardWidth * 1.4)
            PlayingCard {
                visible: index < row.cards.length
                code: row.cards[index] || ""
                cardWidth: row.cardWidth
                dimmed: row.dimmed
            }
            Rectangle {
                visible: index >= row.cards.length
                anchors.fill: parent
                radius: Math.max(3, row.cardWidth * 0.1)
                color: "transparent"
                border.color: Theme.tint(Theme.text, 0.18)
            }
        }
    }
}
