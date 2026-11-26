#pragma once

#include <algorithm>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

namespace qp {

class Random {
public:
    Random() : engine_(std::random_device{}()) {}
    explicit Random(std::uint64_t seed) : engine_(seed) {}

    void seed(std::uint64_t value) { engine_.seed(value); }

    int uniformInt(int lo, int hi)
    {
        if (lo > hi)
            std::swap(lo, hi);
        std::uniform_int_distribution<int> dist(lo, hi);
        return dist(engine_);
    }

    long long uniformLong(long long lo, long long hi)
    {
        if (lo > hi)
            std::swap(lo, hi);
        std::uniform_int_distribution<long long> dist(lo, hi);
        return dist(engine_);
    }

    double uniformReal(double lo = 0.0, double hi = 1.0)
    {
        std::uniform_real_distribution<double> dist(lo, hi);
        return dist(engine_);
    }

    double normal(double mean, double stddev)
    {
        if (stddev <= 0.0)
            return mean;
        std::normal_distribution<double> dist(mean, stddev);
        return dist(engine_);
    }

    bool chance(double probability) { return uniformReal() < probability; }

    template <typename T>
    const T& pick(const std::vector<T>& items)
    {
        if (items.empty())
            throw std::invalid_argument("Random::pick on empty vector");
        return items[static_cast<std::size_t>(uniformInt(0, static_cast<int>(items.size()) - 1))];
    }

    template <typename It>
    void shuffle(It first, It last)
    {
        std::shuffle(first, last, engine_);
    }

private:
    std::mt19937_64 engine_;
};

} // namespace qp
