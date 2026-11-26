import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QuantPrep

Page {
    id: page
    title: "80 in 8"
    background: Rectangle { color: Theme.background }

    property bool newBest: false
    property var reviewItems: []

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

    EightyInEightGame {
        id: game
        onGameOver: {
            page.reviewItems = review()
            page.newBest = StatsStore.record("eightyInEight", score, {
                correct: correctCount, wrong: wrongCount, skipped: skippedCount,
                questions: totalQuestions, duration: durationSeconds
            })
        }
        onAnswered: (correct) => {
            if (showFeedback) {
                feedback.color = correct ? Theme.accent : Theme.danger
                feedbackAnim.restart()
            }
        }
    }

    focus: true
    Keys.onPressed: (event) => {
        if (!game.running)
            return
        if (event.key >= Qt.Key_1 && event.key <= Qt.Key_9) {
            const index = event.key - Qt.Key_1
            if (index < game.options.length)
                game.answer(index)
            event.accepted = true
        } else if (event.key === Qt.Key_Space || event.key === Qt.Key_S) {
            game.skip()
            event.accepted = true
        }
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
                    text: "Modelled on Optiver's numerical reasoning test: 80 mental-arithmetic questions in "
                          + "8 minutes with no calculator. Expect decimals, fractions, percentages and large "
                          + "multiplications. Wrong answers cost a point, so skip when unsure."
                }

                SectionCard {
                    title: "Format"
                    RowLayout {
                        Layout.fillWidth: true
                        Label { text: "Questions"; Layout.fillWidth: true }
                        SpinBox {
                            from: 5; to: 200; stepSize: 5
                            value: game.questionCount
                            onValueModified: game.questionCount = value
                        }
                    }
                    RowLayout {
                        Layout.fillWidth: true
                        Label { text: "Minutes"; Layout.fillWidth: true }
                        SpinBox {
                            from: 1; to: 30
                            value: Math.round(game.durationSeconds / 60)
                            onValueModified: game.durationSeconds = value * 60
                        }
                    }
                    Switch {
                        text: "Negative marking (−1 per wrong answer)"
                        checked: game.negativeMarking
                        onToggled: game.negativeMarking = checked
                    }
                    Switch {
                        text: "Flash right / wrong after each answer"
                        checked: game.showFeedback
                        onToggled: game.showFeedback = checked
                    }
                }

                AccentButton {
                    text: "Start test"
                    fill: Theme.blue
                    onClicked: page.begin()
                }
                Label {
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    color: Theme.textMuted
                    wrapMode: Text.WordWrap
                    text: {
                        StatsStore.revision
                        return StatsStore.hasScores("eightyInEight")
                               ? "Personal best " + StatsStore.best("eightyInEight") + "  ·  average "
                                 + StatsStore.average("eightyInEight").toFixed(1)
                               : "Tip: on a keyboard, press 1–4 to answer and space to skip."
                    }
                }
            }
        }

        // ---- Playing ----
        ColumnLayout {
            spacing: 14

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
                Label {
                    text: "Question " + (game.questionIndex + 1) + " / " + game.totalQuestions
                    color: Theme.textMuted
                }
                Item { Layout.fillWidth: true }
                Label { text: "Score"; color: Theme.textMuted }
                Label { text: game.score; font.pixelSize: 20; font.bold: true; color: Theme.blue }
            }

            Rectangle {
                id: questionCard
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.leftMargin: Theme.gutter
                Layout.rightMargin: Theme.gutter
                radius: Theme.radius
                color: Theme.surface
                border.color: Theme.border

                Rectangle {
                    id: feedback
                    anchors.fill: parent
                    radius: parent.radius
                    color: Theme.accent
                    opacity: 0
                    NumberAnimation {
                        id: feedbackAnim
                        target: feedback
                        property: "opacity"
                        from: 0.35; to: 0; duration: 350
                    }
                }

                ColumnLayout {
                    anchors.centerIn: parent
                    width: parent.width - 32
                    Label {
                        Layout.alignment: Qt.AlignHCenter
                        text: game.category.toUpperCase()
                        color: Theme.textMuted
                        font.pixelSize: 11
                        font.letterSpacing: 1.2
                    }
                    Label {
                        Layout.fillWidth: true
                        horizontalAlignment: Text.AlignHCenter
                        text: game.questionText
                        font.pixelSize: 38
                        font.bold: true
                        fontSizeMode: Text.HorizontalFit
                        minimumPixelSize: 20
                        color: Theme.text
                    }
                }
            }

            GridLayout {
                Layout.fillWidth: true
                Layout.leftMargin: Theme.gutter
                Layout.rightMargin: Theme.gutter
                columns: 2
                rowSpacing: 10
                columnSpacing: 10

                Repeater {
                    model: game.options
                    Rectangle {
                        Layout.fillWidth: true
                        implicitHeight: 68
                        radius: 12
                        color: optionArea.pressed ? Theme.border : Theme.surfaceHigh
                        border.color: Theme.border

                        Label {
                            anchors.left: parent.left
                            anchors.top: parent.top
                            anchors.margins: 8
                            text: String.fromCharCode(65 + index)
                            color: Theme.textMuted
                            font.pixelSize: 11
                        }
                        Label {
                            anchors.centerIn: parent
                            width: parent.width - 24
                            horizontalAlignment: Text.AlignHCenter
                            text: modelData
                            font.pixelSize: 22
                            font.bold: true
                            fontSizeMode: Text.HorizontalFit
                            minimumPixelSize: 12
                            color: Theme.text
                        }
                        MouseArea {
                            id: optionArea
                            anchors.fill: parent
                            onClicked: game.answer(index)
                        }
                    }
                }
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
                    outlined: true
                    text: "Finish"
                    onClicked: game.stop()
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
                    label: game.negativeMarking ? "Net score" : "Score"
                    value: game.score
                    valueColor: Theme.blue
                    highlight: page.newBest
                    caption: page.newBest ? "New personal best!"
                                          : "out of " + game.totalQuestions + " in " + Theme.clock(game.elapsedSeconds)
                }

                RowLayout {
                    spacing: 10
                    StatTile { label: "Correct"; value: game.correctCount; valueColor: Theme.accent }
                    StatTile { label: "Wrong"; value: game.wrongCount; valueColor: Theme.danger }
                    StatTile { label: "Skipped"; value: game.skippedCount }
                }
                RowLayout {
                    spacing: 10
                    StatTile {
                        label: "Accuracy"
                        value: {
                            const attempted = game.correctCount + game.wrongCount
                            return attempted ? Math.round(100 * game.correctCount / attempted) + "%" : "—"
                        }
                    }
                    StatTile {
                        label: "Sec / question"
                        value: {
                            const seen = game.correctCount + game.wrongCount + game.skippedCount
                            return seen ? (game.elapsedSeconds / seen).toFixed(1) : "—"
                        }
                    }
                    StatTile {
                        label: "Not reached"
                        value: game.totalQuestions - game.correctCount - game.wrongCount - game.skippedCount
                    }
                }

                AccentButton {
                    text: "Try again"
                    fill: Theme.blue
                    onClicked: page.begin()
                }
                AccentButton {
                    outlined: true
                    text: "Settings"
                    onClicked: game.reset()
                }

                SectionCard {
                    title: "Review (" + page.reviewItems.length + ")"
                    visible: page.reviewItems.length > 0
                    spacing: 8

                    Repeater {
                        model: page.reviewItems.slice(0, 120)
                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 10
                            Label {
                                text: "#" + modelData.number
                                color: Theme.textMuted
                                font.pixelSize: 12
                                Layout.preferredWidth: 34
                            }
                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 0
                                Label {
                                    text: modelData.question
                                    font.pixelSize: 15
                                    font.bold: true
                                    Layout.fillWidth: true
                                    wrapMode: Text.WordWrap
                                }
                                Label {
                                    Layout.fillWidth: true
                                    wrapMode: Text.WordWrap
                                    font.pixelSize: 13
                                    color: Theme.textMuted
                                    text: (modelData.status === "wrong" ? "You: " + modelData.given + "  ·  "
                                                                        : "Skipped  ·  ")
                                          + "Answer: " + modelData.correct
                                }
                            }
                            Rectangle {
                                implicitWidth: 8
                                implicitHeight: 8
                                radius: 4
                                color: modelData.status === "wrong" ? Theme.danger : Theme.textMuted
                            }
                        }
                    }
                }
            }
        }
    }
}
