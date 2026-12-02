#pragma once

#include <qse/simulation/simulation_result.hpp>
#include <qse/statistics/normal_quantile.hpp>

#include <cstddef>
#include <stdexcept>
#include <cmath>

namespace qse::simulation {
    class MonteCarloSimulation {
    public:
        template <typename Function>
        SimulationResult run(std::size_t trials, Function&& experiment, double confidence_level = 0.95){
            if(trials == 0){
                throw std::invalid_argument("Number of trials must be positive");
            }
            if (!std::isfinite(confidence_level) || confidence_level <= 0.0 || confidence_level >= 1.0) {
                throw std::invalid_argument("Invalid confidence level");
            }
            double z = qse::statistics::standard_normal_quantile((1.0 + confidence_level) / 2.0);
            double mean = 0.0;
            double M2 = 0.0;
            for(std::size_t i = 0;i<trials;i++){
                double x = experiment();
                if (!std::isfinite(x)){
                    throw std::runtime_error("Experiment returned a non-finite value");
                }
                double n = static_cast<double>(i + 1);
                double delta = x - mean;
                mean += delta / n;
                double delta2 = x - mean;
                M2 += delta * delta2;
            }
            double variance = (trials > 1) ? M2 / (trials - 1) : 0.0;
            double standard_deviation = std::sqrt(variance);
            double standard_error = standard_deviation / std::sqrt(static_cast<double>(trials));
            double confidence_interval_lower = mean - z * standard_error;
            double confidence_interval_upper = mean + z * standard_error;
            return {mean, variance, standard_deviation, standard_error, confidence_interval_lower, confidence_interval_upper};
        }
    };
}