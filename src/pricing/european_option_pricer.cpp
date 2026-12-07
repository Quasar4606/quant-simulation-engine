#include <qse/pricing/european_option_pricer.hpp>
#include <qse/pricing/option_result.hpp>
#include <qse/pricing/option_type.hpp>
#include <qse/stochastic/geometric_brownian_motion.hpp>
#include <qse/simulation/monte_carlo.hpp>

#include <cstddef>
#include <cmath>
#include <stdexcept>
#include <algorithm>


namespace qse::pricing {
    EuropeanOptionPricer::EuropeanOptionPricer(
        double initial_price,
        double strike,
        double risk_free_rate,
        double volatility,
        double maturity,
        std::size_t steps,
        OptionType option_type
    ) : initial_price(initial_price), strike(strike), risk_free_rate(risk_free_rate), 
        volatility(volatility), maturity(maturity), 
        steps(steps), option_type(option_type) {
        if (!std::isfinite(initial_price) || initial_price <= 0.0) {
            throw std::invalid_argument("Invalid initial price");
        }
        if (!std::isfinite(strike) || strike <= 0.0) {
            throw std::invalid_argument("Invalid strike price");
        }
        if (!std::isfinite(risk_free_rate)) {
            throw std::invalid_argument("Invalid risk-free rate");
        }
        if (!std::isfinite(volatility) || volatility < 0.0) {
            throw std::invalid_argument("Invalid volatility");
        }
        if (!std::isfinite(maturity) || maturity <= 0.0) {
            throw std::invalid_argument("Invalid maturity");
        }
        if (steps == 0) {
            throw std::invalid_argument("Number of steps must be positive");
        }
        if (option_type != OptionType::Call &&
            option_type != OptionType::Put) {
            throw std::invalid_argument("Invalid option type");
        }
    }

    OptionResult EuropeanOptionPricer::price(
        std::size_t trials,
        qse::random::RandomEngine &rng,
        double confidence_level
    ) const {

        if (trials < 2) {
            throw std::invalid_argument("At least two trials are required");
        }
        if (!std::isfinite(confidence_level) ||
            confidence_level <= 0.0 ||
            confidence_level >= 1.0) {
            throw std::invalid_argument("Invalid confidence level");
        }
        qse::stochastic::GeometricBrownianMotion gbm(
            initial_price,
            risk_free_rate,
            volatility,
            maturity,
            steps
        );
        double discount = std::exp(-risk_free_rate * maturity);
        
        auto experiment = [&]() -> double{
            auto path = gbm.simulate(rng);
            double ST = path.back();
            double payoff;
            if(option_type == OptionType::Call) {
                payoff = std::max(ST - strike, 0.0);
            }
            else{
                payoff = std::max(strike - ST, 0.0);
            }
            return discount * payoff;
        };
        qse::simulation::MonteCarloSimulation simulation;
        auto result = simulation.run(trials, experiment, confidence_level);
        return {
            result.mean,
            result.variance,
            result.standard_error,
            result.confidence_interval_lower,
            result.confidence_interval_upper
        };
    }
    
}