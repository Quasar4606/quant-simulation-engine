#pragma once

#include <qse/random/random.hpp>
#include <qse/simulation/monte_carlo.hpp>

#include <cstddef>

namespace qse::variance_reduction {
    class AntitheticVariates {
    public:
        template <typename Function, typename Sampler>
        qse::simulation::SimulationResult run(std::size_t trials, Function&& function, Sampler&& sampler, qse::random::RandomEngine& rng, double confidence_level = 0.95){
            qse::simulation::MonteCarloSimulation simulation;
            auto experiment = [&]() -> double{
                auto [x1, x2] = sampler(rng);
                return (function(x1) + function(x2)) / 2.0;
            };
            return simulation.run(trials, experiment, confidence_level);
        }
    };
}