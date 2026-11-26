import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QuantPrep

Page {
    id: page
    title: "Bet Sizing"
    background: Rectangle { color: Theme.background }

    property bool newBest: false

    function handleBack() {
        if (game.running) {
            game.reset()
            return true
        }
        return false
    }

    function oddsText(odds) {
        if (Math.abs(odds - Math.round(odds)) < 1e-9)
            return Math.round(odds) + " : 1"
        return (odds * 2).toFixed(0) + " : 2"
    }

    function bankrollSeries(key) {
        const values = [game.startingBankroll]
        for (const h of game.history)
            values.push(h[key])
        return values
    }

    KellyGame {
        id: game
        onGameOver: page.newBest = StatsStore.record("kelly", bankroll, { rounds: totalRounds, kelly: kellyBankroll })
    }

    StackLayout {
        anchors.fill: parent
        currentIndex: game.running ? 1 : game.finished ? 2 : 0

        // ---- Set-up ----
        Flickable {
            contentHeight: setup.implicitHeight + 32
            clip: true

            ColumnLayout {
                id: setup
                x: Theme.gutter
                width: parent.width - Theme.gutter * 2
                spacing: 12

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    color: Theme.textMuted
                    text: "You start with " + Theme.money(game.startingBankroll) + ". Each round offers a bet "
                          + "with a known win probability and payout. Choose what fraction of your bankroll to "
                          + "stake. Some bets have negative expectation, so sometimes the right stake is zero. "
                          + "At the end you are compared with a Kelly bettor who saw exactly the same outcomes."
                }

                SectionCard {
                    title: "Game"
                    RowLayout {
                        Layout.fillWidth: true
                        Label { text: "Rounds"; Layout.fillWidth: true }
                        SpinBox {
                            from: 5; to: 100; stepSize: 5
                            value: game.rounds
                            onValueModified: game.rounds = value
                        }
                    }
                }

                SectionCard {
                    title: "Kelly criterion"
                    Label {
                        Layout.fillWidth: true
                        wrapMode: Text.WordWrap
                        color: Theme.textMuted
                        font.pixelSize: 13
                        text: "For a bet paying b : 1 that wins with probability p, the growth-optimal stake is "
                              + "f* = (bp − q) / b, where q = 1 − p. Stake nothing when bp < q."
                    }
                }

                AccentButton {
                    text: "Start"
                    fill: Theme.pink
                    onClicked: game.start()
                }
            }
        }

        // ---- Playing ----
        Flickable {
            contentHeight: play.implicitHeight + 32
            clip: true

            ColumnLayout {
                id: play
                x: Theme.gutter
                width: parent.width - Theme.gutter * 2
                spacing: 12

                RowLayout {
                    spacing: 10
                    StatTile { label: "Round"; value: (game.round + 1) + " / " + game.totalRounds }
                    StatTile {
                        label: "Bankroll"
                        value: Theme.money(game.bankroll)
                        valueColor: game.bankroll >= game.startingBankroll ? Theme.accent : Theme.danger
                    }
                }

                SectionCard {
                    title: "This bet"
                    RowLayout {
                        Layout.fillWidth: true
                        ColumnLayout {
                            Layout.fillWidth: true
                            Layout.preferredWidth: 1
                            Label { Layout.fillWidth: true; text: "Win probability"; color: Theme.textMuted; font.pixelSize: 12 }
                            Label { text: Math.round(game.winProbability * 100) + "%"; font.pixelSize: 30; font.bold: true }
                        }
                        ColumnLayout {
                            Layout.fillWidth: true
                            Layout.preferredWidth: 1
                            Label { Layout.fillWidth: true; text: "Pays"; color: Theme.textMuted; font.pixelSize: 12 }
                            Label { text: page.oddsText(game.odds); font.pixelSize: 30; font.bold: true }
                        }
                    }
                }

                SectionCard {
                    title: "Your stake"
                    Label {
                        text: Math.round(stake.value * 100) + "%  ·  " + Theme.money(game.bankroll * stake.value)
                        font.pixelSize: 22
                        font.bold: true
                        color: Theme.pink
                    }
                    Slider {
                        id: stake
                        Layout.fillWidth: true
                        from: 0; to: 1; stepSize: 0.01
                        value: 0.1
                    }
                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 6
                        Repeater {
                            model: [0, 0.05, 0.1, 0.25, 0.5]
                            AccentButton {
                                implicitWidth: 40
                                implicitHeight: 38
                                outlined: true
                                font.pixelSize: 13
                                text: Math.round(modelData * 100) + "%"
                                onClicked: stake.value = modelData
                            }
                        }
                    }
                    AccentButton {
                        text: "Place bet"
                        fill: Theme.pink
                        onClicked: game.bet(stake.value)
                    }
                }

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    visible: game.lastMessage !== ""
                    text: game.lastMessage
                    color: game.lastWon ? Theme.accent : Theme.warning
                }

                SectionCard {
                    title: "Bankroll"
                    visible: game.history.length > 0
                    LineChart {
                        Layout.fillWidth: true
                        referenceValue: game.startingBankroll
                        series: [{ values: page.bankrollSeries("bankrollAfter"), color: Theme.pink }]
                    }
                }
            }
        }

        // ---- Results ----
        Flickable {
            contentHeight: results.implicitHeight + 32
            clip: true

            ColumnLayout {
                id: results
                x: Theme.gutter
                width: parent.width - Theme.gutter * 2
                spacing: 12

                ResultHeader {
                    Layout.topMargin: 8
                    label: "Final bankroll"
                    value: Theme.money(game.bankroll)
                    valueColor: game.bankroll >= game.startingBankroll ? Theme.accent : Theme.danger
                    highlight: page.newBest
                    caption: (page.newBest ? "New personal best! " : "")
                             + "Kelly bettor finished with " + Theme.money(game.kellyBankroll)
                }

                RowLayout {
                    spacing: 10
                    StatTile {
                        label: "Your return"
                        value: Theme.signed((game.bankroll / game.startingBankroll - 1) * 100, 0) + "%"
                    }
                    StatTile {
                        label: "Kelly return"
                        value: Theme.signed((game.kellyBankroll / game.startingBankroll - 1) * 100, 0) + "%"
                    }
                    StatTile {
                        label: "Rounds"
                        value: game.round
                    }
                }

                SectionCard {
                    title: "Bankroll vs Kelly"
                    LineChart {
                        Layout.fillWidth: true
                        referenceValue: game.startingBankroll
                        series: [
                            { values: page.bankrollSeries("kellyBankrollAfter"), color: Theme.blue },
                            { values: page.bankrollSeries("bankrollAfter"), color: Theme.pink }
                        ]
                    }
                    RowLayout {
                        spacing: 16
                        Label { text: "● You"; color: Theme.pink; font.pixelSize: 12 }
                        Label { text: "● Kelly"; color: Theme.blue; font.pixelSize: 12 }
                    }
                }

                AccentButton {
                    text: "Play again"
                    fill: Theme.pink
                    onClicked: game.start()
                }
                AccentButton {
                    outlined: true
                    text: "Settings"
                    onClicked: game.reset()
                }

                SectionCard {
                    title: "Rounds"
                    spacing: 8
                    Repeater {
                        model: game.history
                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 10
                            Label {
                                text: index + 1
                                color: Theme.textMuted
                                font.pixelSize: 12
                                Layout.preferredWidth: 20
                            }
                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 0
                                Label {
                                    text: Math.round(modelData.winProbability * 100) + "% at " + page.oddsText(modelData.odds)
                                    font.bold: true
                                }
                                Label {
                                    font.pixelSize: 12
                                    color: Theme.textMuted
                                    text: "Staked " + Math.round(modelData.fraction * 100) + "%  ·  Kelly "
                                          + Math.round(modelData.kellyFraction * 100) + "%"
                                }
                            }
                            Label {
                                text: (modelData.won ? "Won  " : "Lost  ") + Theme.money(modelData.bankrollAfter)
                                color: modelData.won ? Theme.accent : Theme.danger
                                font.pixelSize: 13
                            }
                        }
                    }
                }
            }
        }
    }
}
