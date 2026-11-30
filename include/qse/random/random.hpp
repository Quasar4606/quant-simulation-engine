#pragma once 

#include <cstdint>
#include <random> 

namespace qse::random {
    class RandomEngine {
    private:
        std::mt19937_64 engine;

    public:
        explicit RandomEngine(std::uint64_t seed);
        std::uint64_t next();
        double uniform(double min, double max);
        double normal(double mean, double stddev);
    };
}