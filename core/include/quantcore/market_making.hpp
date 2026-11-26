#pragma once

#include "quantcore/random.hpp"

#include <string>
#include <vector>

namespace qp {

// Interview-style market-making game. The traded contract settles at the sum
// of N cards drawn from a standard deck. Before each card is revealed the
// player quotes a two-sided market; an informed counterparty, who sees a noisy
// estimate of the settlement value, lifts the offer or hits the bid whenever
// the quote looks mispriced to it.
struct MarketMakingSettings {
    int hiddenCards = 5;
    double maxSpread = 4.0;
    double counterpartyNoise = 2.0; // per unrevealed card; lower means a sharper counterparty
    int maxTradeSize = 5;
};

struct Card {
    int rank = 1; // 1 (ace) .. 13 (king)
    int suit = 0; // 0..3
    std::string label() const;
};

struct MarketTrade {
    int quoteNumber = 0;
    double bid = 0.0;
    double ask = 0.0;
    int playerQuantity = 0; // +n player bought at the bid, -n player sold at the offer, 0 no trade
    double price = 0.0;
    double fairValue = 0.0; // expected settlement given what the player could see
};

struct QuoteResult {
    bool accepted = false;
    std::string error;
    MarketTrade trade;
};

class MarketMakingGame {
public:
    void start(const MarketMakingSettings& settings, Random& rng);

    bool started() const { return !cards_.empty(); }
    bool finished() const { return started() && revealedCount_ >= totalQuotes(); }
    int quoteNumber() const { return revealedCount_; }
    int totalQuotes() const { return settings_.hiddenCards; }
    const MarketMakingSettings& settings() const { return settings_; }

    std::vector<Card> revealedCards() const;
    const std::vector<Card>& allCards() const { return cards_; }

    double fairValue() const;
    int minimumValue() const;
    int maximumValue() const;

    QuoteResult submitQuote(double bid, double ask, Random& rng);

    int position() const { return position_; }
    double cash() const { return cash_; }
    int settlementValue() const;
    // Marked to settlement when finished, otherwise to the current fair value.
    double pnl() const;
    // P&L of the trades evaluated at the fair value at the time of each trade.
    double edgeCaptured() const;

    const std::vector<MarketTrade>& trades() const { return trades_; }

private:
    MarketMakingSettings settings_;
    std::vector<Card> cards_;
    int revealedCount_ = 0;
    int position_ = 0;
    double cash_ = 0.0;
    std::vector<MarketTrade> trades_;
};

} // namespace qp
