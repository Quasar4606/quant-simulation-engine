#pragma once

#include <qse/pricing/option_type.hpp>
#include <qse/pricing/option_result.hpp>
#include <qse/random/random.hpp>

#include <cstddef>

namespace qse::pricing {

    class EuropeanOptionPricer {
    private:
        double initial_price;
        double strike;
        double risk_free_rate;
        double volatility;
        double maturity;
        std::size_t steps;
        OptionType option_type;

    public:
        EuropeanOptionPricer(
            double initial_price,
            double strike,
            double risk_free_rate,
            double volatility,
            double maturity,
            std::size_t steps,
            OptionType option_type
        );    
        
        OptionResult price(
            std::size_t trials,
            qse::random::RandomEngine &rng,
            double confidence_level = 0.95
        ) const;

    };
}