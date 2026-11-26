import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QuantPrep

Page {
    id: page
    title: "Number Sequences"
    background: Rectangle { color: Theme.background }

    property bool newBest: false
    property var reviewItems: []
    readonly property var durations: [60, 120, 180, 300, 600]

    function handleBack() {
        if (game.running) {
            game.reset()
            return true
        }
        return false
    }

    function begin() {
        game.start()
        page.forceActiveFocus()
    }

    SequenceGame {
        id: game
        onGameOver: {
            page.reviewItems = review()
            page.newBest = StatsStore.record("sequences", correctCount,
                                             { wrong: wrongCount, skipped: skippedCount, duration: durationSeconds })
        }
    }

    focus: true
    Keys.onPressed: (event) => {
        if (!game.running)
            return
        if (event.key >= Qt.Key_0 && event.key <= Qt.Key_9) {
            game.pressKey(String(event.key - Qt.Key_0))
        } else if (event.key === Qt.Key_Minus) {
            game.pressKey("-")
        } else if (event.key === Qt.Key_Backspace) {
            game.pressKey("back")
        } else if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
            game.submit()
        } else if (event.key === Qt.Key_Tab || event.key === Qt.Key_Space) {
            game.skip()
        } else {
            return
        }
        event.accepted = true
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
                    text: "Find the next number. Rules include arithmetic and geometric progressions, "
                          + "growing differences, Fibonacci-style sums, interleaved sequences, alternating "
                          + "operations, powers and primes. Skipping shows you the rule."
                }

                SectionCard {
                    title: "Duration"
                    ComboBox {
                        Layout.fillWidth: true
                        model: page.durations.map(s => (s / 60) + (s === 60 ? " minute" : " minutes"))
                        currentIndex: Math.max(0, page.durations.indexOf(game.durationSeconds))
                        onActivated: (index) => game.durationSeconds = page.durations[index]
                    }
                }

                AccentButton {
                    text: "Start"
                    fill: Theme.purple
                    onClicked: page.begin()
                }
                Label {
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    color: Theme.textMuted
                    text: {
                        StatsStore.revision
                        return StatsStore.hasScores("sequences")
                               ? "Personal best " + StatsStore.best("sequences") + " correct"
                               : ""
                    }
                }
            }
        }

        // ---- Playing ----
        ColumnLayout {
            spacing: 12

            TimerBar {
                Layout.fillWidth: true
                Layout.leftMargin: Theme.gutter
                Layout.rightMargin: Theme.gutter
                Layout.topMargin: 4
                timeLeft: game.timeLeft
                total: game.durationSeconds
            }

            RowLayout {
                Layout.leftMargin: Theme.gutter
                Layout.rightMargin: Theme.gutter
                Label { text: "Correct"; color: Theme.textMuted }
                Label { text: game.correctCount; font.pixelSize: 20; font.bold: true; color: Theme.purple }
                Item { Layout.fillWidth: true }
                Label { text: "Wrong " + game.wrongCount + "  ·  Skipped " + game.skippedCount; color: Theme.textMuted }
            }

            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Label {
                    anchors.centerIn: parent
                    width: parent.width - 32
                    horizontalAlignment: Text.AlignHCenter
                    text: game.termsText
                    font.pixelSize: 34
                    font.bold: true
                    fontSizeMode: Text.HorizontalFit
                    minimumPixelSize: 16
                    color: Theme.text
                }
            }

            Label {
                Layout.fillWidth: true
                Layout.leftMargin: Theme.gutter
                Layout.rightMargin: Theme.gutter
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                visible: game.lastFeedback !== ""
                text: (game.lastOutcome === "correct" ? "✓ " : "✗ ") + game.lastFeedback
                color: game.lastOutcome === "correct" ? Theme.accent : Theme.warning
                font.pixelSize: 13
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.leftMargin: Theme.gutter
                Layout.rightMargin: Theme.gutter
                implicitHeight: 60
                radius: 12
                color: Theme.surface
                border.color: Theme.purple
                border.width: 2
                Label {
                    anchors.centerIn: parent
                    text: game.input === "" ? "Next term" : game.input
                    color: game.input === "" ? Theme.textMuted : Theme.text
                    font.pixelSize: 28
                    font.bold: game.input !== ""
                }
            }

            NumericKeypad {
                Layout.fillWidth: true
                Layout.leftMargin: Theme.gutter
                Layout.rightMargin: Theme.gutter
                Layout.preferredHeight: 236
                allowMinus: true
                onKeyTapped: (key) => game.pressKey(key)
            }

            RowLayout {
                Layout.leftMargin: Theme.gutter
                Layout.rightMargin: Theme.gutter
                Layout.bottomMargin: Theme.gutter
                spacing: 10
                AccentButton {
                    outlined: true
                    text: "Skip"
                    onClicked: game.skip()
                }
                AccentButton {
                    text: "Submit"
                    fill: Theme.purple
                    enabled: game.input !== "" && game.input !== "-"
                    onClicked: game.submit()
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
                    label: "Correct"
                    value: game.correctCount
                    valueColor: Theme.purple
                    highlight: page.newBest
                    caption: page.newBest ? "New personal best!" : "in " + Theme.clock(game.elapsedSeconds)
                }
                RowLayout {
                    spacing: 10
                    StatTile { label: "Wrong"; value: game.wrongCount; valueColor: Theme.danger }
                    StatTile { label: "Skipped"; value: game.skippedCount }
                    StatTile {
                        label: "Accuracy"
                        value: {
                            const n = game.correctCount + game.wrongCount
                            return n ? Math.round(100 * game.correctCount / n) + "%" : "—"
                        }
                    }
                }
                AccentButton {
                    text: "Play again"
                    fill: Theme.purple
                    onClicked: page.begin()
                }
                AccentButton {
                    outlined: true
                    text: "Settings"
                    onClicked: game.reset()
                }

                SectionCard {
                    title: "Missed sequences (" + page.reviewItems.length + ")"
                    visible: page.reviewItems.length > 0
                    spacing: 12
                    Repeater {
                        model: page.reviewItems
                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 2
                            Label {
                                Layout.fillWidth: true
                                text: modelData.terms.replace("?", modelData.answer)
                                font.bold: true
                                wrapMode: Text.WordWrap
                            }
                            Label {
                                Layout.fillWidth: true
                                wrapMode: Text.WordWrap
                                font.pixelSize: 13
                                color: Theme.textMuted
                                text: (modelData.status === "wrong" ? "You said " + modelData.given + ". " : "Skipped. ")
                                      + modelData.rule
                            }
                        }
                    }
                }
            }
        }
    }
}
