#pragma once

#include <qse/random/random.hpp>

#include <cstddef>
#include <vector>

namespace qse::stochastic {
    
    class BrownianMotion{
    private:
        double total_time;
        std::size_t steps;

    public:
        explicit BrownianMotion(double total_time, std::size_t steps);

        std::vector<double> simulate(qse::random::RandomEngine &rng) const;
        
    };
}