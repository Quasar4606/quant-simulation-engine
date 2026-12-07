#pragma once

#include <qse/random/random.hpp>

namespace qse::distributions {
    class UniformDistribution {
    private:
        double min,max;
    
    public:
        explicit UniformDistribution(double min, double max);
        double sample(qse::random::RandomEngine &rng) const;
        
    };
}