#pragma once

#include <qse/random/random.hpp>

namespace qse::distributions{
    class BernoulliDistribution{
    private:
        double probability;
    
    public:
        explicit BernoulliDistribution(double p);
        bool sample(qse::random::RandomEngine &rng) const;
    };

}