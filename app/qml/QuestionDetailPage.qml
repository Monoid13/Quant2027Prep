import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QuantPrep

Page {
    id: page
    title: "Question"
    background: Rectangle { color: Theme.background }

    property string questionId: ""
    property bool revealed: false
    property string checkResult: ""
    readonly property var q: {
        QuestionBank.count
        QuestionBank.solvedCount
        return QuestionBank.get(questionId)
    }

    function show(id) {
        if (id === "")
            return
        questionId = id
        revealed = false
        checkResult = ""
        attempt.text = ""
        flick.contentY = 0
    }

    Dialog {
        id: confirmDelete
        anchors.centerIn: parent
        modal: true
        title: "Delete question?"
        standardButtons: Dialog.Cancel | Dialog.Ok
        onAccepted: {
            if (QuestionBank.removeQuestion(page.questionId))
                page.StackView.view.pop()
        }
        Label { text: "This cannot be undone." }
    }

    Flickable {
        id: flick
        anchors.fill: parent
        contentHeight: column.implicitHeight + 32
        clip: true

        ColumnLayout {
            id: column
            x: Theme.gutter
            width: parent.width - Theme.gutter * 2
            spacing: 12

            Label {
                visible: page.q.questionId === undefined
                text: "This question no longer exists."
                color: Theme.textMuted
            }

            RowLayout {
                visible: page.q.questionId !== undefined
                spacing: 8
                Label { text: page.q.category || ""; color: Theme.warning; font.bold: true }
                Label { visible: !!page.q.difficulty; text: "· " + page.q.difficulty; color: Theme.textMuted }
                Label { visible: !!page.q.source; text: "· " + page.q.source; color: Theme.textMuted }
            }

            SectionCard {
                visible: page.q.questionId !== undefined
                Label {
                    Layout.fillWidth: true
                    text: page.q.question || ""
                    wrapMode: Text.WordWrap
                    font.pixelSize: 18
                    textFormat: Text.PlainText
                }
                Label {
                    Layout.fillWidth: true
                    visible: !!page.q.tags
                    text: page.q.tags || ""
                    color: Theme.textMuted
                    font.pixelSize: 12
                }
            }

            SectionCard {
                title: "Check your answer"
                visible: !!page.q.answer && !page.revealed
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8
                    TextField {
                        id: attempt
                        Layout.fillWidth: true
                        placeholderText: "Your answer"
                        onAccepted: checkButton.clicked()
                    }
                    AccentButton {
                        id: checkButton
                        Layout.fillWidth: false
                        text: "Check"
                        fill: Theme.warning
                        enabled: attempt.text.trim() !== ""
                        onClicked: {
                            const ok = QuestionBank.checkAnswer(page.questionId, attempt.text)
                            page.checkResult = ok ? "correct" : "wrong"
                            if (ok)
                                QuestionBank.setStatus(page.questionId, "solved")
                        }
                    }
                }
                Label {
                    visible: page.checkResult !== ""
                    text: page.checkResult === "correct" ? "✓ Correct!" : "✗ Not quite. Try again or reveal the answer."
                    color: page.checkResult === "correct" ? Theme.accent : Theme.danger
                }
            }

            AccentButton {
                visible: page.q.questionId !== undefined && !page.revealed
                outlined: true
                text: "Reveal answer"
                onClicked: page.revealed = true
            }

            SectionCard {
                title: "Answer"
                visible: page.revealed
                Label {
                    Layout.fillWidth: true
                    text: page.q.answer || "No answer recorded."
                    wrapMode: Text.WordWrap
                    font.pixelSize: 18
                    font.bold: true
                    color: Theme.accent
                }
            }

            SectionCard {
                title: "Solution"
                visible: page.revealed && !!page.q.solution
                Label {
                    Layout.fillWidth: true
                    text: page.q.solution || ""
                    wrapMode: Text.WordWrap
                    textFormat: Text.PlainText
                }
            }

            RowLayout {
                visible: page.q.questionId !== undefined
                spacing: 8
                AccentButton {
                    text: page.q.status === "solved" ? "✓ Solved" : "Mark solved"
                    fill: Theme.accent
                    onClicked: QuestionBank.setStatus(page.questionId, page.q.status === "solved" ? "" : "solved")
                }
                AccentButton {
                    text: page.q.status === "review" ? "↻ To review" : "Review later"
                    fill: Theme.orange
                    onClicked: QuestionBank.setStatus(page.questionId, page.q.status === "review" ? "" : "review")
                }
            }

            RowLayout {
                spacing: 8
                AccentButton {
                    outlined: true
                    text: "Next"
                    onClicked: page.show(QuestionBank.nextId(page.questionId))
                }
                AccentButton {
                    outlined: true
                    text: "Random"
                    onClicked: page.show(QuestionBank.randomId(page.questionId))
                }
            }

            RowLayout {
                visible: page.q.userAdded === true
                spacing: 8
                AccentButton {
                    outlined: true
                    text: "Edit"
                    onClicked: page.StackView.view.push(Qt.resolvedUrl("QuestionEditPage.qml"),
                                                        { questionId: page.questionId })
                }
                AccentButton {
                    outlined: true
                    text: "Delete"
                    onClicked: confirmDelete.open()
                }
            }
        }
    }
}
