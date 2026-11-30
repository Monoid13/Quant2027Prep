import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QuantPrep

Page {
    id: page
    title: "Progress"
    background: Rectangle { color: Theme.background }

    readonly property bool hasZetamac: { StatsStore.revision; return StatsStore.hasScores("zetamac") }

    Dialog {
        id: confirmReset
        anchors.centerIn: parent
        width: Math.min(parent.width - 32, 360)
        modal: true
        title: "Reset statistics?"
        standardButtons: Dialog.Cancel | Dialog.Reset
        onReset: {
            StatsStore.clear()
            QuestionBank.resetProgress()
            close()
        }
        Label {
            width: parent.width
            wrapMode: Text.WordWrap
            text: "Zetamac scores and solved / review marks will be erased. "
                  + "Stars, notes and highlights are kept."
        }
    }

    PageColumn {
        anchors.fill: parent

        SectionCard {
            title: "Zetamac Arithmetic"

            Label {
                visible: !page.hasZetamac
                text: "No games played yet."
                color: Theme.textMuted
            }
            RowLayout {
                visible: page.hasZetamac
                spacing: 8
                StatTile {
                    label: "Best"
                    valueColor: Theme.accent
                    value: { StatsStore.revision; return StatsStore.best("zetamac").toFixed(0) }
                }
                StatTile {
                    label: "Avg (last 10)"
                    value: { StatsStore.revision; return StatsStore.average("zetamac", 10).toFixed(1) }
                }
                StatTile {
                    label: "Played"
                    value: { StatsStore.revision; return StatsStore.plays("zetamac") }
                }
            }
            LineChart {
                Layout.fillWidth: true
                implicitHeight: 120
                visible: page.hasZetamac
                series: { StatsStore.revision; return [{ values: StatsStore.recentScores("zetamac", 30), color: Theme.accent }] }
            }
        }

        SectionCard {
            title: "Question bank"
            RowLayout {
                spacing: 8
                StatTile { label: "Questions"; value: QuestionBank.totalCount }
                StatTile { label: "Solved"; value: QuestionBank.solvedCount; valueColor: Theme.accent }
                StatTile { label: "To review"; value: QuestionBank.reviewCount; valueColor: Theme.orange }
            }
            RowLayout {
                spacing: 8
                StatTile { label: "Starred"; value: QuestionBank.starredCount; valueColor: Theme.warning }
                StatTile { label: "Annotated"; value: QuestionBank.annotatedCount; valueColor: Theme.blue }
            }
            Repeater {
                model: QuestionBank.categories
                RowLayout {
                    Layout.fillWidth: true
                    readonly property var counts: {
                        QuestionBank.revision
                        return page.categoryCounts(modelData)
                    }
                    Label { Layout.fillWidth: true; text: modelData; elide: Text.ElideRight }
                    Label { text: counts.solved + " / " + counts.total; color: Theme.textMuted }
                    Rectangle {
                        Layout.preferredWidth: 80
                        implicitHeight: 6
                        radius: 3
                        color: Theme.surfaceHigh
                        Rectangle {
                            width: parent.width * (counts.total ? counts.solved / counts.total : 0)
                            height: parent.height
                            radius: 3
                            color: Theme.accent
                        }
                    }
                }
            }
        }

        AccentButton {
            outlined: true
            text: "Reset statistics"
            onClicked: confirmReset.open()
        }
    }

    function categoryCounts(category) {
        return QuestionBank.categoryProgress(category)
    }
}
