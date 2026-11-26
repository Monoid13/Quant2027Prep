import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QuantPrep

Page {
    id: page
    title: "Question Bank"
    background: Rectangle { color: Theme.background }

    readonly property var difficulties: ["Easy", "Medium", "Hard"]
    readonly property var statuses: [["", "Any status"], ["new", "Unattempted"], ["solved", "Solved"], ["review", "To review"]]

    function open(name, props) {
        page.StackView.view.push(Qt.resolvedUrl(name + ".qml"), props || {})
    }

    function openQuestion(id) {
        if (id !== "")
            open("QuestionDetailPage", { questionId: id })
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        ColumnLayout {
            Layout.fillWidth: true
            Layout.leftMargin: Theme.gutter
            Layout.rightMargin: Theme.gutter
            spacing: 8
            visible: QuestionBank.totalCount > 0

            TextField {
                Layout.fillWidth: true
                placeholderText: "Search questions, categories, firms, tags"
                text: QuestionBank.searchText
                onTextEdited: QuestionBank.searchText = text
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8
                ComboBox {
                    Layout.fillWidth: true
                    model: ["All categories"].concat(QuestionBank.categories)
                    currentIndex: Math.max(0, QuestionBank.categories.indexOf(QuestionBank.categoryFilter) + 1)
                    onActivated: (index) => QuestionBank.categoryFilter = index === 0 ? "" : QuestionBank.categories[index - 1]
                }
                ComboBox {
                    Layout.preferredWidth: 130
                    model: ["Any level"].concat(page.difficulties)
                    currentIndex: Math.max(0, page.difficulties.indexOf(QuestionBank.difficultyFilter) + 1)
                    onActivated: (index) => QuestionBank.difficultyFilter = index === 0 ? "" : page.difficulties[index - 1]
                }
            }
            RowLayout {
                Layout.fillWidth: true
                spacing: 8
                ComboBox {
                    Layout.fillWidth: true
                    model: page.statuses.map(s => s[1])
                    currentIndex: Math.max(0, page.statuses.findIndex(s => s[0] === QuestionBank.statusFilter))
                    onActivated: (index) => QuestionBank.statusFilter = page.statuses[index][0]
                }
                Label {
                    text: QuestionBank.solvedCount + " / " + QuestionBank.totalCount + " solved"
                    color: Theme.textMuted
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: Theme.gutter
            Layout.rightMargin: Theme.gutter
            spacing: 8
            AccentButton {
                visible: QuestionBank.totalCount > 0
                text: "Random"
                fill: Theme.warning
                enabled: QuestionBank.count > 0
                onClicked: page.openQuestion(QuestionBank.randomId())
            }
            AccentButton {
                outlined: true
                text: "+ Add"
                onClicked: page.open("QuestionEditPage")
            }
            AccentButton {
                outlined: true
                text: "Import"
                onClicked: page.open("ImportPage")
            }
        }

        ListView {
            id: list
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 8
            model: QuestionBank
            visible: QuestionBank.totalCount > 0
            header: Item { height: 2 }
            footer: Item { height: Theme.gutter }

            delegate: Rectangle {
                required property string questionId
                required property string question
                required property string category
                required property string difficulty
                required property string source
                required property string status

                x: Theme.gutter
                width: ListView.view.width - Theme.gutter * 2
                implicitHeight: body.implicitHeight + 24
                radius: 12
                color: area.pressed ? Theme.surfaceHigh : Theme.surface
                border.color: Theme.border

                ColumnLayout {
                    id: body
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.margins: 12
                    spacing: 6
                    Label {
                        Layout.fillWidth: true
                        text: question
                        wrapMode: Text.WordWrap
                        maximumLineCount: 3
                        elide: Text.ElideRight
                        font.pixelSize: 15
                    }
                    RowLayout {
                        spacing: 8
                        Label { text: category; color: Theme.warning; font.pixelSize: 12; font.bold: true }
                        Label { visible: difficulty !== ""; text: "· " + difficulty; color: Theme.textMuted; font.pixelSize: 12 }
                        Label { visible: source !== ""; text: "· " + source; color: Theme.textMuted; font.pixelSize: 12 }
                        Item { Layout.fillWidth: true }
                        Label {
                            visible: status !== ""
                            text: status === "solved" ? "✓ Solved" : "↻ Review"
                            color: status === "solved" ? Theme.accent : Theme.orange
                            font.pixelSize: 12
                        }
                    }
                }
                MouseArea {
                    id: area
                    anchors.fill: parent
                    onClicked: page.openQuestion(questionId)
                }
            }

            Label {
                anchors.centerIn: parent
                visible: QuestionBank.count === 0
                text: "No questions match these filters."
                color: Theme.textMuted
            }
        }

        // Empty bank
        Flickable {
            Layout.fillWidth: true
            Layout.fillHeight: true
            visible: QuestionBank.totalCount === 0
            contentHeight: empty.implicitHeight + 32
            clip: true

            ColumnLayout {
                id: empty
                x: Theme.gutter
                width: parent.width - Theme.gutter * 2
                spacing: 12

                SectionCard {
                    title: "Your bank is empty"
                    Label {
                        Layout.fillWidth: true
                        wrapMode: Text.WordWrap
                        color: Theme.textMuted
                        text: "Add questions one at a time with “+ Add”, paste a JSON list with "
                              + "“Import”, or ship them with the app by filling in "
                              + "app/data/questions.json before building."
                    }
                }
                SectionCard {
                    title: "JSON format"
                    Label {
                        Layout.fillWidth: true
                        wrapMode: Text.WrapAnywhere
                        font.family: "monospace"
                        font.pixelSize: 12
                        color: Theme.text
                        text: '{\n  "questions": [\n    {\n      "category": "Probability",\n'
                              + '      "difficulty": "Medium",\n      "source": "Jane Street",\n'
                              + '      "question": "E[rolls until a 6]?",\n'
                              + '      "answer": "6",\n      "solution": "Geometric, p = 1/6.",\n'
                              + '      "tags": ["dice", "expectation"]\n    }\n  ]\n}'
                    }
                }
            }
        }
    }
}
