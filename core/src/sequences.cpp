#include "quantcore/sequences.hpp"

#include <cstdlib>
#include <functional>

namespace qp {

namespace {

struct Built {
    std::vector<long long> values; // shown terms followed by the answer
    std::string rule;
};

std::string signedStep(long long d)
{
    return d >= 0 ? "add " + std::to_string(d) : "subtract " + std::to_string(-d);
}

int nonZero(Random& rng, int lo, int hi)
{
    int v = rng.uniformInt(lo, hi);
    while (v == 0)
        v = rng.uniformInt(lo, hi);
    return v;
}

Built arithmetic(Random& rng)
{
    const long long a = rng.uniformInt(-20, 60);
    long long d = rng.uniformInt(2, 25);
    if (rng.chance(0.35))
        d = -d;
    Built b;
    for (int i = 0; i < 6; ++i)
        b.values.push_back(a + d * i);
    b.rule = "Arithmetic: " + signedStep(d) + " each time";
    return b;
}

Built geometric(Random& rng)
{
    const long long a = rng.uniformInt(1, 7);
    long long r = rng.uniformInt(2, 4);
    if (rng.chance(0.2))
        r = -2;
    Built b;
    long long v = a;
    for (int i = 0; i < 6; ++i) {
        b.values.push_back(v);
        v *= r;
    }
    b.rule = "Geometric: multiply by " + std::to_string(r) + " each time";
    return b;
}

Built quadratic(Random& rng)
{
    long long v = rng.uniformInt(1, 20);
    long long diff = rng.uniformInt(1, 10);
    const long long step = rng.uniformInt(1, 5);
    Built b;
    for (int i = 0; i < 7; ++i) {
        b.values.push_back(v);
        v += diff;
        diff += step;
    }
    b.rule = "Differences grow by " + std::to_string(step) + " each time";
    return b;
}

Built fibonacciLike(Random& rng)
{
    long long x = rng.uniformInt(1, 9);
    long long y = rng.uniformInt(1, 12);
    Built b;
    b.values = {x, y};
    for (int i = 0; i < 5; ++i) {
        const long long z = x + y;
        b.values.push_back(z);
        x = y;
        y = z;
    }
    b.rule = "Each term is the sum of the previous two";
    return b;
}

Built interleaved(Random& rng)
{
    const long long a = rng.uniformInt(1, 20);
    const long long da = rng.uniformInt(2, 9);
    const long long c = rng.uniformInt(20, 60);
    const long long dc = nonZero(rng, -9, 9);
    Built b;
    for (int i = 0; i < 8; ++i)
        b.values.push_back(i % 2 == 0 ? a + da * (i / 2) : c + dc * (i / 2));
    b.rule = "Two interleaved sequences: odd positions " + signedStep(da) + ", even positions " + signedStep(dc);
    return b;
}

Built alternatingOps(Random& rng)
{
    long long v = rng.uniformInt(1, 9);
    const long long k = rng.uniformInt(1, 9);
    const long long m = rng.uniformInt(2, 3);
    Built b;
    for (int i = 0; i < 7; ++i) {
        b.values.push_back(v);
        v = (i % 2 == 0) ? v + k : v * m;
    }
    b.rule = "Alternately add " + std::to_string(k) + " and multiply by " + std::to_string(m);
    return b;
}

Built powers(Random& rng)
{
    const bool cube = rng.chance(0.3);
    const long long start = rng.uniformInt(1, cube ? 3 : 6);
    const long long offset = rng.uniformInt(-5, 10);
    Built b;
    for (long long n = start; n < start + 6; ++n)
        b.values.push_back((cube ? n * n * n : n * n) + offset);
    std::string base = cube ? "n\xC2\xB3" : "n\xC2\xB2";
    if (offset > 0)
        base += " + " + std::to_string(offset);
    else if (offset < 0)
        base += " \xE2\x88\x92 " + std::to_string(-offset);
    b.rule = base + " for n = " + std::to_string(start) + ", " + std::to_string(start + 1) + ", \xE2\x80\xA6";
    return b;
}

Built primes(Random& rng)
{
    static const std::vector<long long> p = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53};
    const int start = rng.uniformInt(0, 6);
    const long long k = rng.uniformInt(1, 3);
    const long long c = k == 1 ? rng.uniformInt(0, 5) : 0;
    Built b;
    for (int i = start; i < start + 6; ++i)
        b.values.push_back(p[static_cast<std::size_t>(i)] * k + c);
    if (k > 1)
        b.rule = "Consecutive primes multiplied by " + std::to_string(k);
    else if (c > 0)
        b.rule = "Consecutive primes plus " + std::to_string(c);
    else
        b.rule = "Consecutive primes";
    return b;
}

Built multiplyAdd(Random& rng)
{
    long long v = rng.uniformInt(1, 6);
    const long long k = rng.uniformInt(2, 3);
    const long long c = nonZero(rng, -3, 5);
    Built b;
    for (int i = 0; i < 6; ++i) {
        b.values.push_back(v);
        v = v * k + c;
    }
    b.rule = "Multiply by " + std::to_string(k) + ", then " + signedStep(c);
    return b;
}

Built geometricDifferences(Random& rng)
{
    long long v = rng.uniformInt(1, 20);
    long long d = rng.uniformInt(1, 5);
    const long long r = rng.uniformInt(2, 3);
    Built b;
    for (int i = 0; i < 7; ++i) {
        b.values.push_back(v);
        v += d;
        d *= r;
    }
    b.rule = "Differences multiply by " + std::to_string(r) + " each time";
    return b;
}

Built increasingMultiplier(Random& rng)
{
    long long v = rng.uniformInt(1, 3);
    const long long first = rng.uniformInt(1, 2);
    Built b;
    for (int i = 0; i < 6; ++i) {
        b.values.push_back(v);
        v *= first + i;
    }
    b.rule = "Multiply by " + std::to_string(first) + ", " + std::to_string(first + 1) + ", "
        + std::to_string(first + 2) + ", \xE2\x80\xA6";
    return b;
}

} // namespace

SequenceProblem SequenceGenerator::next(Random& rng)
{
    using Factory = std::function<Built(Random&)>;
    static const std::vector<std::pair<std::string, Factory>> factories = {
        {"arithmetic", arithmetic},
        {"geometric", geometric},
        {"quadratic", quadratic},
        {"fibonacci", fibonacciLike},
        {"interleaved", interleaved},
        {"alternating", alternatingOps},
        {"powers", powers},
        {"primes", primes},
        {"multiplyAdd", multiplyAdd},
        {"geometricDifferences", geometricDifferences},
        {"increasingMultiplier", increasingMultiplier},
    };

    const auto* choice = &rng.pick(factories);
    for (int i = 0; i < 5 && choice->first == lastRule_; ++i)
        choice = &rng.pick(factories);
    lastRule_ = choice->first;

    Built built = choice->second(rng);
    SequenceProblem problem;
    problem.answer = built.values.back();
    built.values.pop_back();
    problem.terms = std::move(built.values);
    problem.rule = std::move(built.rule);
    return problem;
}

std::string SequenceGenerator::formatTerms(const std::vector<long long>& terms)
{
    std::string out;
    for (std::size_t i = 0; i < terms.size(); ++i) {
        if (i > 0)
            out += ", ";
        out += std::to_string(terms[i]);
    }
    return out;
}

} // namespace qp
