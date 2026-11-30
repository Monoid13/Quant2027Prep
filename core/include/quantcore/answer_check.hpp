#pragma once

#include "quantcore/rational.hpp"

#include <optional>
#include <string>
#include <vector>

namespace qp {

enum class AnswerVerdict {
    Correct,
    // Numerically near an accepted answer, or correctly rounded but to fewer than three significant figures.
    Close,
    Wrong,
};

struct AnswerKey {
    // The displayed answer first, then any alternative spellings ("2pi", "5 cents", ...).
    std::vector<std::string> accepted;
    // Numeric value for answers with no exact decimal form (e, 2*pi, sqrt(2)), used for rounded attempts.
    std::optional<double> value;
};

// Parses numbers the way people type them: "3/8", "0.375", "37.5%", "$1,200", "-2", "7.5 degrees".
// Percentages are divided by 100. Returns nothing for text that is not a single number.
std::optional<Rational> parseNumber(const std::string& text);

// Lower-cases ASCII letters, trims, collapses inner whitespace and drops a trailing full stop.
std::string normalizeAnswerText(const std::string& text);

// Exact numeric matches (1/2 == 0.5 == 50%) and case-insensitive text matches are Correct.
// A decimal correctly rounded to at least three significant figures is also Correct.
AnswerVerdict checkAnswer(const AnswerKey& key, const std::string& attempt);

} // namespace qp
