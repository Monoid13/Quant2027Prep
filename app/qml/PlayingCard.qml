import QtQuick
import QtQuick.Controls
import QuantPrep

// A playing card from a code such as "As" or "Td". "??" or "?" draws the back of a card.
Rectangle {
    id: card
    property string code: ""
    property real cardWidth: 40
    property bool fourColor: PokerData.settings.fourColor === true
    property bool dimmed: false
    property bool highlighted: false

    readonly property bool hidden: code.length < 2 || code.charAt(0) === "?"
    readonly property string rank: hidden ? "" : (code.charAt(0) === "T" ? "10" : code.charAt(0))
    readonly property int suit: hidden ? 0 : "cdhs".indexOf(code.charAt(1))
    readonly property var suitGlyphs: ["♣", "♦", "♥", "♠"]
    readonly property color ink: {
        if (fourColor)
            return ["#1E8E3E", "#1A73E8", "#D93025", "#202124"][suit]
        return suit === 1 || suit === 2 ? "#D93025" : "#202124"
    }

    implicitWidth: cardWidth
    implicitHeight: Math.round(cardWidth * 1.4)
    radius: Math.max(3, cardWidth * 0.1)
    color: hidden ? "#2B4C7E" : "#FAFAF7"
    border.color: highlighted ? Theme.warning : (hidden ? "#9DB4D6" : "#C9CED6")
    border.width: highlighted ? 2 : 1
    opacity: dimmed ? 0.45 : 1

    Rectangle {
        visible: card.hidden
        anchors.fill: parent
        anchors.margins: Math.max(2, card.cardWidth * 0.1)
        radius: card.radius * 0.6
        color: "transparent"
        border.color: "#6F8FBF"
        border.width: 1
    }

    Column {
        visible: !card.hidden
        anchors.centerIn: parent
        spacing: -card.cardWidth * 0.08
        Label {
            anchors.horizontalCenter: parent.horizontalCenter
            text: card.rank
            color: card.ink
            font.pixelSize: card.cardWidth * (card.rank.length > 1 ? 0.42 : 0.5)
            font.bold: true
        }
        Label {
            anchors.horizontalCenter: parent.horizontalCenter
            text: card.suitGlyphs[card.suit] || ""
            color: card.ink
            font.pixelSize: card.cardWidth * 0.45
        }
    }
}
