#pragma once

#include <qse/random/random.hpp>

namespace qse::distributions {
    class NormalDistribution {
    private:
        double mean, stddev;
    
    public:
        explicit NormalDistribution(double mean, double stddev);
        double sample(qse::random::RandomEngine &rng) const;

    };
}