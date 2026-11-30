import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QuantPrep

Page {
    id: page
    title: "QuantPrep"
    background: Rectangle { color: Theme.background }

    function open(name) {
        page.StackView.view.push(Qt.resolvedUrl(name + ".qml"))
    }

    PageColumn {
        anchors.fill: parent

        Label {
            Layout.fillWidth: true
            text: "Speed arithmetic and interview questions for quant trading prep."
            color: Theme.textMuted
            font.pixelSize: 14
            wrapMode: Text.WordWrap
        }

        Label {
            Layout.topMargin: 8
            text: "PRACTICE"
            color: Theme.textMuted
            font.pixelSize: 12
            font.bold: true
            font.letterSpacing: 1.2
        }

        GameCard {
            title: "Zetamac Arithmetic"
            tag: "SPEED"
            glyph: "±"
            tint: Theme.accent
            subtitle: "Classic 120-second drill. + − × ÷, auto-advances on the right answer."
            stat: {
                StatsStore.revision
                return StatsStore.hasScores("zetamac")
                       ? "Best: " + StatsStore.best("zetamac").toFixed(0) + "  ·  Avg (last 10): "
                         + StatsStore.average("zetamac", 10).toFixed(1)
                       : ""
            }
            onClicked: page.open("ZetamacPage")
        }

        Label {
            Layout.topMargin: 8
            text: "STUDY"
            color: Theme.textMuted
            font.pixelSize: 12
            font.bold: true
            font.letterSpacing: 1.2
        }

        GameCard {
            title: "Question Bank"
            glyph: "?"
            tint: Theme.warning
            subtitle: QuestionBank.totalCount === 0
                      ? "Empty. Add your own brainteasers, probability and interview questions."
                      : QuestionBank.totalCount + " questions on probability, expected value, brainteasers, "
                        + "statistics, sequences and markets. Highlight, take notes, star favourites."
            stat: QuestionBank.totalCount === 0 ? ""
                  : QuestionBank.solvedCount + " solved  ·  " + QuestionBank.reviewCount + " to review  ·  "
                    + QuestionBank.starredCount + " starred"
            onClicked: page.open("QuestionBankPage")
        }
        GameCard {
            title: "Progress"
            glyph: "↗"
            tint: Theme.blue
            subtitle: "Zetamac personal bests, averages and score history, plus question-bank progress."
            onClicked: page.open("StatsPage")
        }
    }
}
