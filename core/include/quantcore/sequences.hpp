#pragma once

#include "quantcore/random.hpp"

#include <string>
#include <vector>

namespace qp {

// Number-sequence completion, as found in many trading-firm online assessments.
struct SequenceProblem {
    std::vector<long long> terms;
    long long answer = 0;
    std::string rule;
};

struct SequenceSettings {
    int durationSeconds = 180;
};

class SequenceGenerator {
public:
    SequenceProblem next(Random& rng);

    static std::string formatTerms(const std::vector<long long>& terms);

private:
    std::string lastRule_;
};

} // namespace qp
