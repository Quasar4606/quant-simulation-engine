#pragma once

#include <qse/random/random.hpp>
#include <qse/distributions/uniform.hpp>
#include <qse/simulation/monte_carlo.hpp>
#include <qse/integration/integration_result.hpp>

#include <cstddef>
#include <cmath>
#include <stdexcept>

namespace qse::integration {
    class MonteCarloIntegrator {
    public:
        template <typename Function>
        IntegrationResult integrate(double lower, double upper, std::size_t trials, Function&& function, qse::random::RandomEngine& rng, double confidence_level = 0.95) {
            if(!std::isfinite(lower) || !std::isfinite(upper) || lower >= upper){
                throw std::invalid_argument("Invalid integration bounds");
            }
            qse::distributions::UniformDistribution dist(lower, upper);
            auto experiment = [&]() -> double {
                return (upper - lower) * function(dist.sample(rng));
            };
            qse::simulation::MonteCarloSimulation simulation;
            qse::simulation::SimulationResult result = simulation.run(trials, experiment, confidence_level);
            return {result.mean, result.variance, result.standard_deviation, result.standard_error, result.confidence_interval_lower, result.confidence_interval_upper};   
        }
    };
}