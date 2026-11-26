#pragma once

#include "quantcore/random.hpp"
#include "quantcore/rational.hpp"

#include <string>
#include <vector>

namespace qp {

// Optiver "80 in 8" style numerical test: 80 multiple-choice mental maths
// questions in 8 minutes with negative marking for wrong answers.
struct EightyInEightSettings {
    int questionCount = 80;
    int durationSeconds = 480;
    int optionCount = 4;
    bool negativeMarking = true;
};

struct MultipleChoiceQuestion {
    std::string text;
    std::string category;
    std::vector<std::string> options;
    int correctIndex = 0;
    Rational answer;
};

class EightyInEightGenerator {
public:
    MultipleChoiceQuestion next(Random& rng, int optionCount = 4) const;
};

class EightyInEightSession {
public:
    static constexpr int Skipped = -1;
    static constexpr int NotReached = -2;

    void start(const EightyInEightSettings& settings, Random& rng);

    bool finished() const { return finished_; }
    int index() const { return index_; }
    int total() const { return static_cast<int>(questions_.size()); }
    const MultipleChoiceQuestion& current() const;
    const EightyInEightSettings& settings() const { return settings_; }

    // Returns true if the chosen option was correct. Advances to the next question.
    bool answer(int optionIndex);
    void skip();
    void finish();

    int correct() const;
    int wrong() const;
    int skipped() const;
    int score() const;

    const std::vector<MultipleChoiceQuestion>& questions() const { return questions_; }
    const std::vector<int>& responses() const { return responses_; }

private:
    void advance();

    EightyInEightSettings settings_;
    std::vector<MultipleChoiceQuestion> questions_;
    std::vector<int> responses_;
    int index_ = 0;
    bool finished_ = true;
};

} // namespace qp
