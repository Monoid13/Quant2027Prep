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

    function bestText(key, formatter) {
        StatsStore.revision
        if (!StatsStore.hasScores(key))
            return ""
        return "Best: " + formatter(StatsStore.best(key))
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

            Label {
                Layout.fillWidth: true
                Layout.topMargin: 4
                text: "Sharpen your edge for trading interviews and online assessments."
                color: Theme.textMuted
                font.pixelSize: 14
                wrapMode: Text.WordWrap
            }

            Label {
                Layout.topMargin: 8
                text: "ONLINE ASSESSMENT GAMES"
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
                stat: page.bestText("zetamac", v => v.toFixed(0))
                onClicked: page.open("ZetamacPage")
            }
            GameCard {
                title: "80 in 8"
                tag: "OPTIVER"
                glyph: "80"
                tint: Theme.blue
                subtitle: "80 multiple-choice mental maths questions in 8 minutes, with negative marking."
                stat: page.bestText("eightyInEight", v => v.toFixed(0))
                onClicked: page.open("EightyInEightPage")
            }
            GameCard {
                title: "Number Sequences"
                tag: "PATTERNS"
                glyph: "1,2,?"
                tint: Theme.purple
                subtitle: "Spot the rule and give the next term. Arithmetic, geometric, interleaved and more."
                stat: page.bestText("sequences", v => v.toFixed(0))
                onClicked: page.open("SequencesPage")
            }

            Label {
                Layout.topMargin: 8
                text: "INTERVIEW GAMES"
                color: Theme.textMuted
                font.pixelSize: 12
                font.bold: true
                font.letterSpacing: 1.2
            }

            GameCard {
                title: "Market Making"
                tag: "TRADING"
                glyph: "⇅"
                tint: Theme.orange
                subtitle: "Quote two-way prices on the sum of hidden cards against an informed counterparty."
                stat: page.bestText("marketMaking", v => Theme.signed(v, 1))
                onClicked: page.open("MarketMakingPage")
            }
            GameCard {
                title: "Bet Sizing"
                tag: "KELLY"
                glyph: "%"
                tint: Theme.pink
                subtitle: "Size a series of favourable and unfavourable bets. Compare yourself with Kelly."
                stat: page.bestText("kelly", v => Theme.money(v))
                onClicked: page.open("KellyPage")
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
                          ? "Empty for now. Add your own brainteasers, probability and interview questions."
                          : QuestionBank.totalCount + " questions · " + QuestionBank.solvedCount + " solved"
                onClicked: page.open("QuestionBankPage")
            }
            GameCard {
                title: "Progress"
                glyph: "↗"
                tint: Theme.blue
                subtitle: "Personal bests, averages and score history for every game."
                onClicked: page.open("StatsPage")
            }
        }
    }
}
