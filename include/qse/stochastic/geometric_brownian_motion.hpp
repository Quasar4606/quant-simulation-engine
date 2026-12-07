#pragma once

#include <qse/random/random.hpp>

#include <cstddef>
#include <vector>

namespace qse::stochastic {

    class GeometricBrownianMotion {
    private:
        double initial_price;
        double drift;
        double volatility;
        double total_time;
        std::size_t steps;

    public:
        GeometricBrownianMotion(
            double initial_price,
            double drift,
            double volatility,
            double total_time,
            std::size_t steps
        );
        
        std::vector<double> simulate(qse::random::RandomEngine &rng) const;

    };

}