import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// One player at the poker table: name, stack, position, cards, current bet, last action and chat.
Rectangle {
    id: tile
    property var seat: ({})
    property real cardWidth: 24

    readonly property bool folded: seat.folded === true
    readonly property color actionColor: {
        const f = (seat.flash || "").toLowerCase()
        if (f.indexOf("all-in") >= 0) return Theme.danger
        if (f.indexOf("fold") === 0) return Theme.textMuted
        if (f.indexOf("check") === 0 || f.indexOf("call") === 0) return Theme.accent
        return Theme.warning
    }

    implicitHeight: body.implicitHeight + 16
    radius: 12
    color: seat.won > 0 ? Theme.tint(Theme.accent, 0.14) : Theme.surface
    border.color: seat.toAct ? Theme.warning : seat.won > 0 ? Theme.accent : Theme.border
    border.width: seat.toAct || seat.won > 0 ? 2 : 1
    opacity: seat.out ? 0.35 : 1

    ColumnLayout {
        id: body
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.margins: 8
        spacing: 3

        RowLayout {
            Layout.fillWidth: true
            spacing: 5
            Rectangle {
                implicitWidth: 10
                implicitHeight: 10
                radius: 5
                color: tile.seat.color || Theme.accent
            }
            Label {
                Layout.fillWidth: true
                text: tile.seat.name || ""
                font.pixelSize: 13
                font.bold: true
                elide: Text.ElideRight
                opacity: tile.folded ? 0.5 : 1
            }
            Rectangle {
                visible: tile.seat.button === true
                implicitWidth: 18
                implicitHeight: 18
                radius: 9
                color: "#F5F5F5"
                Label {
                    anchors.centerIn: parent
                    text: "D"
                    color: "#111"
                    font.pixelSize: 10
                    font.bold: true
                }
            }
        }

        Label {
            Layout.fillWidth: true
            text: (tile.seat.position ? tile.seat.position + " · " : "") + (tile.seat.stack !== undefined ? tile.seat.stack : "")
                  + (tile.seat.allIn ? " · ALL-IN" : "")
            color: Theme.textMuted
            font.pixelSize: 12
            elide: Text.ElideRight
        }

        CardRow {
            visible: (tile.seat.cards || []).length > 0
            cards: tile.seat.cards || []
            cardWidth: tile.cardWidth
            dimmed: tile.folded
        }

        Label {
            Layout.fillWidth: true
            visible: text !== ""
            text: tile.seat.won > 0 ? "Wins " + tile.seat.won : (tile.seat.flash || "")
            color: tile.seat.won > 0 ? Theme.accent : tile.actionColor
            font.pixelSize: 12
            font.bold: true
            elide: Text.ElideRight
        }
        Label {
            Layout.fillWidth: true
            visible: !!tile.seat.handName
            text: tile.seat.handName || ""
            font.pixelSize: 11
            color: Theme.text
            wrapMode: Text.WordWrap
        }
        Label {
            Layout.fillWidth: true
            visible: tile.seat.bet > 0 && !tile.seat.won
            text: "Bet " + tile.seat.bet
            font.pixelSize: 11
            color: Theme.warning
        }
        Label {
            Layout.fillWidth: true
            visible: tile.seat.equity >= 0
            text: "Equity " + Math.round((tile.seat.equity || 0) * 100) + "%"
            font.pixelSize: 11
            color: Theme.blue
        }
        Rectangle {
            Layout.fillWidth: true
            visible: tile.seat.thinking === true
            implicitHeight: 4
            radius: 2
            color: Theme.surfaceHigh
            Rectangle {
                width: parent.width * (1 - (tile.seat.thinkProgress || 0))
                height: parent.height
                radius: 2
                color: Theme.warning
            }
        }
        Label {
            Layout.fillWidth: true
            visible: !!tile.seat.chat
            text: "“" + (tile.seat.chat || "") + "”"
            font.pixelSize: 11
            font.italic: true
            color: Theme.textMuted
            wrapMode: Text.WordWrap
            maximumLineCount: 2
            elide: Text.ElideRight
        }
        Label {
            Layout.fillWidth: true
            visible: !!tile.seat.profile || !!tile.seat.hud
            text: [tile.seat.profile || "", tile.seat.hud || ""].filter(x => x !== "").join(" · ")
            font.pixelSize: 10
            color: Theme.textMuted
            elide: Text.ElideRight
        }
    }
}
