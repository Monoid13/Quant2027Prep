#include "quantcore/market_making.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace qp {

namespace {
constexpr int kDeckSum = 4 * (13 * 14 / 2); // 364
constexpr int kDeckSize = 52;
constexpr double kEpsilon = 1e-9;
} // namespace

std::string Card::label() const
{
    static const char* ranks[] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    static const char* suits[] = {"\xE2\x99\xA0", "\xE2\x99\xA5", "\xE2\x99\xA6", "\xE2\x99\xA3"};
    return std::string(ranks[std::clamp(rank, 1, 13) - 1]) + suits[std::clamp(suit, 0, 3)];
}

void MarketMakingGame::start(const MarketMakingSettings& settings, Random& rng)
{
    settings_ = settings;
    settings_.hiddenCards = std::clamp(settings_.hiddenCards, 1, 20);
    settings_.maxSpread = std::max(0.5, settings_.maxSpread);
    settings_.maxTradeSize = std::max(1, settings_.maxTradeSize);

    std::vector<Card> deck;
    deck.reserve(kDeckSize);
    for (int suit = 0; suit < 4; ++suit)
        for (int rank = 1; rank <= 13; ++rank)
            deck.push_back({rank, suit});
    rng.shuffle(deck.begin(), deck.end());

    cards_.assign(deck.begin(), deck.begin() + settings_.hiddenCards);
    revealedCount_ = 0;
    position_ = 0;
    cash_ = 0.0;
    trades_.clear();
}

std::vector<Card> MarketMakingGame::revealedCards() const
{
    return {cards_.begin(), cards_.begin() + std::min<int>(revealedCount_, static_cast<int>(cards_.size()))};
}

double MarketMakingGame::fairValue() const
{
    int revealedSum = 0;
    for (int i = 0; i < revealedCount_; ++i)
        revealedSum += cards_[static_cast<std::size_t>(i)].rank;
    const int unrevealed = totalQuotes() - revealedCount_;
    const double remainingMean
        = static_cast<double>(kDeckSum - revealedSum) / static_cast<double>(kDeckSize - revealedCount_);
    return revealedSum + unrevealed * remainingMean;
}

int MarketMakingGame::minimumValue() const
{
    int sum = 0;
    for (int i = 0; i < revealedCount_; ++i)
        sum += cards_[static_cast<std::size_t>(i)].rank;
    return sum + (totalQuotes() - revealedCount_);
}

int MarketMakingGame::maximumValue() const
{
    int sum = 0;
    for (int i = 0; i < revealedCount_; ++i)
        sum += cards_[static_cast<std::size_t>(i)].rank;
    return sum + 13 * (totalQuotes() - revealedCount_);
}

int MarketMakingGame::settlementValue() const
{
    int sum = 0;
    for (const Card& c : cards_)
        sum += c.rank;
    return sum;
}

QuoteResult MarketMakingGame::submitQuote(double bid, double ask, Random& rng)
{
    QuoteResult result;
    if (!started() || finished()) {
        result.error = "The game is not running.";
        return result;
    }
    if (!std::isfinite(bid) || !std::isfinite(ask)) {
        result.error = "Enter both a bid and an offer.";
        return result;
    }
    if (ask <= bid) {
        result.error = "Your offer must be above your bid.";
        return result;
    }
    if (ask - bid > settings_.maxSpread + kEpsilon) {
        char width[32];
        std::snprintf(width, sizeof(width), "%g", settings_.maxSpread);
        result.error = std::string("Your market is too wide (max width ") + width + ").";
        return result;
    }

    MarketTrade trade;
    trade.quoteNumber = revealedCount_ + 1;
    trade.bid = bid;
    trade.ask = ask;
    trade.fairValue = fairValue();

    const int unrevealed = totalQuotes() - revealedCount_;
    const double estimate = settlementValue()
        + rng.normal(0.0, settings_.counterpartyNoise * std::sqrt(static_cast<double>(unrevealed)));

    auto sizeFor = [&](double edge) {
        return std::clamp(1 + static_cast<int>(edge / 2.0), 1, settings_.maxTradeSize);
    };

    if (estimate > ask) {
        const int size = sizeFor(estimate - ask);
        trade.playerQuantity = -size;
        trade.price = ask;
        position_ -= size;
        cash_ += size * ask;
    } else if (estimate < bid) {
        const int size = sizeFor(bid - estimate);
        trade.playerQuantity = size;
        trade.price = bid;
        position_ += size;
        cash_ -= size * bid;
    }

    trades_.push_back(trade);
    ++revealedCount_;
    result.accepted = true;
    result.trade = trade;
    return result;
}

double MarketMakingGame::pnl() const
{
    const double mark = finished() ? static_cast<double>(settlementValue()) : fairValue();
    return cash_ + position_ * mark;
}

double MarketMakingGame::edgeCaptured() const
{
    double edge = 0.0;
    for (const MarketTrade& t : trades_)
        edge += t.playerQuantity * (t.fairValue - t.price);
    return edge;
}

} // namespace qp
