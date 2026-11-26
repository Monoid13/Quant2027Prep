import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QuantPrep

Page {
    id: page
    title: "Market Making"
    background: Rectangle { color: Theme.background }

    property bool newBest: false
    property string error: ""

    function handleBack() {
        if (game.running) {
            game.reset()
            return true
        }
        return false
    }

    function sendQuote() {
        page.error = game.submitQuote(bidField.text, askField.text)
        if (page.error === "") {
            bidField.text = ""
            askField.text = ""
            bidField.forceActiveFocus()
        }
    }

    function quantityText(q) {
        if (q > 0)
            return "You bought " + q
        if (q < 0)
            return "You sold " + (-q)
        return "No trade"
    }

    MarketMakingGame {
        id: game
        onGameOver: page.newBest = StatsStore.record("marketMaking", pnl, {
            cards: hiddenCards, width: maxSpread, difficulty: difficulty, settlement: settlementValue
        })
    }

    component TradeLog: ColumnLayout {
        spacing: 8
        Repeater {
            model: game.trades.slice().reverse()
            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Label {
                    text: "#" + modelData.quote
                    color: Theme.textMuted
                    font.pixelSize: 12
                    Layout.preferredWidth: 26
                }
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 0
                    Label {
                        text: modelData.bid + " @ " + modelData.ask
                        font.bold: true
                    }
                    Label {
                        Layout.fillWidth: true
                        wrapMode: Text.WordWrap
                        font.pixelSize: 12
                        color: Theme.textMuted
                        text: page.quantityText(modelData.quantity)
                              + (modelData.quantity !== 0 ? " @ " + modelData.price : "")
                              + "  ·  fair value " + modelData.fairValue.toFixed(2)
                    }
                }
                Label {
                    readonly property real edge: modelData.quantity * (modelData.fairValue - modelData.price)
                    visible: modelData.quantity !== 0
                    text: Theme.signed(edge, 1)
                    color: edge >= 0 ? Theme.accent : Theme.danger
                    font.bold: true
                }
            }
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
                    text: "A contract settles at the sum of " + game.hiddenCards + " cards dealt from a shuffled "
                          + "52-card deck (A = 1 … K = 13). Before each card is turned over you must make a "
                          + "two-way market no wider than the maximum width. Your counterparty has a better view "
                          + "of the cards and trades whenever your price looks wrong to them."
                }

                SectionCard {
                    title: "Game"
                    RowLayout {
                        Layout.fillWidth: true
                        Label { text: "Hidden cards"; Layout.fillWidth: true }
                        SpinBox {
                            from: 2; to: 10
                            value: game.hiddenCards
                            onValueModified: game.hiddenCards = value
                        }
                    }
                    RowLayout {
                        Layout.fillWidth: true
                        Label { text: "Max market width"; Layout.fillWidth: true }
                        SpinBox {
                            from: 1; to: 20
                            value: game.maxSpread
                            onValueModified: game.maxSpread = value
                        }
                    }
                    RowLayout {
                        Layout.fillWidth: true
                        Label { text: "Counterparty"; Layout.fillWidth: true }
                        ComboBox {
                            model: ["Relaxed", "Standard", "Sharp"]
                            currentIndex: game.difficulty
                            onActivated: (index) => game.difficulty = index
                        }
                    }
                }

                SectionCard {
                    title: "How it works"
                    Label {
                        Layout.fillWidth: true
                        wrapMode: Text.WordWrap
                        color: Theme.textMuted
                        font.pixelSize: 13
                        text: "• If the counterparty thinks the value is above your offer, they buy from you.\n"
                              + "• If they think it is below your bid, they sell to you.\n"
                              + "• The bigger the mispricing, the more size they trade (up to 5 lots).\n"
                              + "• At the end your position is settled at the true sum.\n\n"
                              + "Keep your market centred on the conditional expectation and remember that "
                              + "cards are dealt without replacement."
                    }
                }

                AccentButton {
                    text: "Deal"
                    fill: Theme.orange
                    onClicked: {
                        page.error = ""
                        game.start()
                    }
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

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    color: Theme.textMuted
                    font.pixelSize: 13
                    text: "Settles at the sum of " + game.totalQuotes + " cards. Max width " + game.maxSpread + "."
                }

                Flow {
                    Layout.fillWidth: true
                    spacing: 8
                    Repeater {
                        model: game.totalQuotes
                        PlayingCard {
                            label: index < game.revealedCards.length ? game.revealedCards[index] : ""
                        }
                    }
                }

                RowLayout {
                    spacing: 10
                    StatTile { label: "Quote"; value: (game.quoteNumber + 1) + " / " + game.totalQuotes }
                    StatTile {
                        label: "Position"
                        value: (game.position > 0 ? "+" : "") + game.position
                        valueColor: game.position === 0 ? Theme.text : game.position > 0 ? Theme.accent : Theme.danger
                    }
                    StatTile { label: "Range"; value: game.minimumValue + "–" + game.maximumValue }
                }

                SectionCard {
                    title: "Your market"
                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 10
                        TextField {
                            id: bidField
                            Layout.fillWidth: true
                            placeholderText: "Bid"
                            inputMethodHints: Qt.ImhFormattedNumbersOnly
                            font.pixelSize: 20
                            horizontalAlignment: Text.AlignHCenter
                            onAccepted: askField.forceActiveFocus()
                        }
                        Label { text: "@"; color: Theme.textMuted; font.pixelSize: 20 }
                        TextField {
                            id: askField
                            Layout.fillWidth: true
                            placeholderText: "Offer"
                            inputMethodHints: Qt.ImhFormattedNumbersOnly
                            font.pixelSize: 20
                            horizontalAlignment: Text.AlignHCenter
                            onAccepted: page.sendQuote()
                        }
                    }
                    Label {
                        Layout.fillWidth: true
                        visible: page.error !== ""
                        text: page.error
                        color: Theme.danger
                        wrapMode: Text.WordWrap
                        font.pixelSize: 13
                    }
                    AccentButton {
                        text: "Send quote"
                        fill: Theme.orange
                        onClicked: page.sendQuote()
                    }
                }

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    text: game.lastMessage
                    color: Theme.text
                }

                SectionCard {
                    title: "Trades"
                    visible: game.trades.length > 0
                    TradeLog { Layout.fillWidth: true }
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
                    label: "P&L"
                    value: Theme.signed(game.pnl, 1)
                    valueColor: game.pnl >= 0 ? Theme.accent : Theme.danger
                    highlight: page.newBest
                    caption: (page.newBest ? "New personal best! " : "") + "Settled at " + game.settlementValue
                }

                Flow {
                    Layout.fillWidth: true
                    spacing: 8
                    Repeater {
                        model: game.allCards
                        PlayingCard { label: modelData }
                    }
                }

                RowLayout {
                    spacing: 10
                    StatTile {
                        label: "Final position"
                        value: (game.position > 0 ? "+" : "") + game.position
                    }
                    StatTile {
                        label: "Edge vs fair"
                        value: Theme.signed(game.edgeCaptured, 1)
                        valueColor: game.edgeCaptured >= 0 ? Theme.accent : Theme.danger
                    }
                    StatTile {
                        label: "Luck"
                        value: Theme.signed(game.pnl - game.edgeCaptured, 1)
                    }
                }

                Label {
                    Layout.fillWidth: true
                    wrapMode: Text.WordWrap
                    color: Theme.textMuted
                    font.pixelSize: 13
                    text: "Edge vs fair measures each trade against the expected value at the time you quoted; "
                          + "luck is everything else. A good market maker earns positive edge consistently."
                }

                AccentButton {
                    text: "Deal again"
                    fill: Theme.orange
                    onClicked: {
                        page.error = ""
                        game.start()
                    }
                }
                AccentButton {
                    outlined: true
                    text: "Settings"
                    onClicked: game.reset()
                }

                SectionCard {
                    title: "Trades"
                    TradeLog { Layout.fillWidth: true }
                }
            }
        }
    }
}
