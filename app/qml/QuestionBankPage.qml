import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QuantPrep

Page {
    id: page
    title: "Question Bank"
    background: Rectangle { color: Theme.background }

    readonly property var difficulties: ["Easy", "Medium", "Hard"]
    readonly property var statuses: [["", "Any status"], ["new", "Unattempted"], ["solved", "Solved"],
                                     ["review", "To review"], ["starred", "Starred"],
                                     ["annotated", "Highlights & notes"]]
    readonly property real columnWidth: Math.min(width - Theme.gutter * 2, Theme.maxContentWidth)

    function open(name, props) {
        page.StackView.view.push(Qt.resolvedUrl(name + ".qml"), props || {})
    }

    function openQuestion(id) {
        if (id !== "")
            open("QuestionDetailPage", { questionId: id })
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.topMargin: 4
        spacing: 10

        ColumnLayout {
            Layout.fillWidth: true
            Layout.maximumWidth: page.columnWidth
            Layout.alignment: Qt.AlignHCenter
            spacing: 8
            visible: QuestionBank.totalCount > 0

            TextField {
                Layout.fillWidth: true
                placeholderText: "Search questions, tags, notes"
                text: QuestionBank.searchText
                inputMethodHints: Qt.ImhNoPredictiveText
                onTextEdited: QuestionBank.searchText = text
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8
                ComboBox {
                    Layout.fillWidth: true
                    Layout.minimumWidth: 0
                    model: ["All categories"].concat(QuestionBank.categories)
                    currentIndex: Math.max(0, QuestionBank.categories.indexOf(QuestionBank.categoryFilter) + 1)
                    onActivated: (index) => QuestionBank.categoryFilter = index === 0 ? "" : QuestionBank.categories[index - 1]
                }
                ComboBox {
                    Layout.fillWidth: true
                    Layout.minimumWidth: 0
                    Layout.maximumWidth: 150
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
                    Layout.minimumWidth: 0
                    model: page.statuses.map(s => s[1])
                    currentIndex: Math.max(0, page.statuses.findIndex(s => s[0] === QuestionBank.statusFilter))
                    onActivated: (index) => QuestionBank.statusFilter = page.statuses[index][0]
                }
                Label {
                    text: QuestionBank.count === QuestionBank.totalCount
                          ? QuestionBank.solvedCount + " / " + QuestionBank.totalCount + " solved"
                          : QuestionBank.count + " of " + QuestionBank.totalCount
                    color: Theme.textMuted
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.maximumWidth: page.columnWidth
            Layout.alignment: Qt.AlignHCenter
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
            ScrollIndicator.vertical: ScrollIndicator {}

            delegate: Rectangle {
                required property string questionId
                required property string question
                required property string category
                required property string difficulty
                required property string status
                required property bool starred
                required property int highlightCount
                required property bool hasNote

                width: page.columnWidth
                x: (ListView.view.width - width) / 2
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
                        Layout.fillWidth: true
                        spacing: 8
                        Label { text: category; color: Theme.warning; font.pixelSize: 12; font.bold: true }
                        Label { visible: difficulty !== ""; text: "· " + difficulty; color: Theme.textMuted; font.pixelSize: 12 }
                        Item { Layout.fillWidth: true }
                        Label {
                            visible: highlightCount > 0 || hasNote
                            text: (highlightCount > 0 ? "✎ " + highlightCount : "") + (hasNote ? (highlightCount > 0 ? "  " : "") + "✍" : "")
                            color: Theme.blue
                            font.pixelSize: 12
                        }
                        Label {
                            visible: starred
                            text: "★"
                            color: Theme.warning
                            font.pixelSize: 13
                        }
                        Label {
                            visible: status !== ""
                            text: status === "solved" ? "✓" : "↻"
                            color: status === "solved" ? Theme.accent : Theme.orange
                            font.pixelSize: 13
                            font.bold: true
                        }
                    }
                }
                MouseArea {
                    id: area
                    anchors.fill: parent
                    onClicked: page.openQuestion(questionId)
                }
            }

            ColumnLayout {
                anchors.centerIn: parent
                visible: QuestionBank.count === 0
                spacing: 8
                Label {
                    Layout.alignment: Qt.AlignHCenter
                    text: "No questions match these filters."
                    color: Theme.textMuted
                }
                AccentButton {
                    Layout.alignment: Qt.AlignHCenter
                    outlined: true
                    text: "Clear filters"
                    onClicked: QuestionBank.clearFilters()
                }
            }
        }

        // Empty bank
        PageColumn {
            Layout.fillWidth: true
            Layout.fillHeight: true
            visible: QuestionBank.totalCount === 0

            SectionCard {
                title: "Your bank is empty"
                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    color: Theme.textMuted
                    text: "Add questions one at a time with “+ Add” or paste a JSON list with “Import”."
                }
            }
        }
    }
}
