import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QuantPrep

Page {
    id: page
    title: "Progress"
    background: Rectangle { color: Theme.background }

    readonly property var games: [
        { key: "zetamac", name: "Zetamac Arithmetic", color: Theme.accent, format: v => v.toFixed(0) },
        { key: "eightyInEight", name: "80 in 8", color: Theme.blue, format: v => v.toFixed(0) },
        { key: "sequences", name: "Number Sequences", color: Theme.purple, format: v => v.toFixed(0) },
        { key: "marketMaking", name: "Market Making P&L", color: Theme.orange, format: v => Theme.signed(v, 1) },
        { key: "kelly", name: "Bet Sizing bankroll", color: Theme.pink, format: v => Theme.money(v) }
    ]

    Dialog {
        id: confirmReset
        anchors.centerIn: parent
        modal: true
        title: "Reset all statistics?"
        standardButtons: Dialog.Cancel | Dialog.Reset
        onReset: {
            StatsStore.clear()
            QuestionBank.resetProgress()
            close()
        }
        Label {
            width: 260
            wrapMode: Text.WordWrap
            text: "Scores for every game and question-bank progress will be erased."
        }
    }

    Flickable {
        anchors.fill: parent
        contentHeight: column.implicitHeight + 32
        clip: true

        ColumnLayout {
            id: column
            x: Theme.gutter
            width: parent.width - Theme.gutter * 2
            spacing: 12

            Repeater {
                model: page.games
                SectionCard {
                    id: gameCard
                    title: modelData.name
                    readonly property bool hasData: { StatsStore.revision; return StatsStore.hasScores(modelData.key) }

                    Label {
                        visible: !gameCard.hasData
                        text: "No games played yet."
                        color: Theme.textMuted
                    }
                    RowLayout {
                        visible: gameCard.hasData
                        spacing: 8
                        StatTile {
                            label: "Best"
                            valueColor: modelData.color
                            value: { StatsStore.revision; return modelData.format(StatsStore.best(modelData.key)) }
                        }
                        StatTile {
                            label: "Avg (last 10)"
                            value: { StatsStore.revision; return modelData.format(StatsStore.average(modelData.key, 10)) }
                        }
                        StatTile {
                            label: "Played"
                            value: { StatsStore.revision; return StatsStore.plays(modelData.key) }
                        }
                    }
                    LineChart {
                        Layout.fillWidth: true
                        implicitHeight: 110
                        visible: gameCard.hasData
                        series: { StatsStore.revision; return [{ values: StatsStore.recentScores(modelData.key, 30), color: modelData.color }] }
                    }
                }
            }

            SectionCard {
                title: "Question bank"
                RowLayout {
                    spacing: 8
                    StatTile { label: "Questions"; value: QuestionBank.totalCount }
                    StatTile { label: "Solved"; value: QuestionBank.solvedCount; valueColor: Theme.accent }
                }
            }

            AccentButton {
                outlined: true
                text: "Reset all statistics"
                onClicked: confirmReset.open()
            }
        }
    }
}
