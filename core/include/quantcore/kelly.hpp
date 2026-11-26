#pragma once

#include "quantcore/random.hpp"

#include <vector>

namespace qp {

// Bet-sizing game. Each round offers a bet that wins with probability p and
// pays `odds` to 1. The player stakes a fraction of their bankroll; the result
// is compared with a Kelly bettor who sees the same outcomes.
struct KellySettings {
    int rounds = 20;
    double startingBankroll = 100.0;
};

struct KellyBet {
    double winProbability = 0.5;
    double odds = 1.0;

    double expectedReturn() const { return winProbability * odds - (1.0 - winProbability); }
    double kellyFraction() const;
};

struct KellyRound {
    KellyBet bet;
    double fraction = 0.0;
    bool won = false;
    double bankrollBefore = 0.0;
    double bankrollAfter = 0.0;
    double kellyBankrollAfter = 0.0;
};

class KellyGame {
public:
    void start(const KellySettings& settings, Random& rng);

    bool started() const { return started_; }
    bool finished() const;
    int round() const { return static_cast<int>(history_.size()); }
    int totalRounds() const { return settings_.rounds; }

    const KellyBet& currentBet() const { return current_; }
    double bankroll() const { return bankroll_; }
    double kellyBankroll() const { return kellyBankroll_; }
    double startingBankroll() const { return settings_.startingBankroll; }

    KellyRound placeBet(double fraction, Random& rng);

    const std::vector<KellyRound>& history() const { return history_; }

private:
    KellyBet drawBet(Random& rng) const;

    KellySettings settings_;
    KellyBet current_;
    double bankroll_ = 0.0;
    double kellyBankroll_ = 0.0;
    bool started_ = false;
    std::vector<KellyRound> history_;
};

} // namespace qp
