#include "quantcore/kelly.hpp"

#include <algorithm>

namespace qp {

namespace {
constexpr double kBustThreshold = 0.01;
}

double KellyBet::kellyFraction() const
{
    if (odds <= 0.0)
        return 0.0;
    return std::clamp(expectedReturn() / odds, 0.0, 1.0);
}

void KellyGame::start(const KellySettings& settings, Random& rng)
{
    settings_ = settings;
    settings_.rounds = std::max(1, settings_.rounds);
    settings_.startingBankroll = std::max(1.0, settings_.startingBankroll);
    bankroll_ = settings_.startingBankroll;
    kellyBankroll_ = settings_.startingBankroll;
    history_.clear();
    started_ = true;
    current_ = drawBet(rng);
}

bool KellyGame::finished() const
{
    return started_ && (round() >= settings_.rounds || bankroll_ < kBustThreshold);
}

KellyBet KellyGame::drawBet(Random& rng) const
{
    static const std::vector<double> odds = {1.0, 1.0, 1.0, 1.5, 2.0, 3.0};
    KellyBet bet;
    bet.odds = rng.pick(odds);
    // Win probability in 5% steps; roughly a fifth of bets have negative edge.
    const double breakEven = 1.0 / (1.0 + bet.odds);
    const int lo = std::max(1, static_cast<int>(breakEven * 20.0) - 2);
    const int hi = std::min(18, static_cast<int>(breakEven * 20.0) + 7);
    bet.winProbability = rng.uniformInt(lo, hi) / 20.0;
    return bet;
}

KellyRound KellyGame::placeBet(double fraction, Random& rng)
{
    KellyRound r;
    if (!started_ || finished())
        return r;

    fraction = std::clamp(fraction, 0.0, 1.0);
    r.bet = current_;
    r.fraction = fraction;
    r.bankrollBefore = bankroll_;
    r.won = rng.chance(current_.winProbability);

    const double stake = bankroll_ * fraction;
    const double kellyStake = kellyBankroll_ * current_.kellyFraction();
    if (r.won) {
        bankroll_ += stake * current_.odds;
        kellyBankroll_ += kellyStake * current_.odds;
    } else {
        bankroll_ -= stake;
        kellyBankroll_ -= kellyStake;
    }
    r.bankrollAfter = bankroll_;
    r.kellyBankrollAfter = kellyBankroll_;
    history_.push_back(r);

    if (!finished())
        current_ = drawBet(rng);
    return r;
}

} // namespace qp
