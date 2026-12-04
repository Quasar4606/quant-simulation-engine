#pragma once

#include <qse/simulation/simulation_result.hpp>
#include <qse/simulation/monte_carlo.hpp>

#include <cstddef>
#include <utility>
#include <vector>
#include <stdexcept>
#include <cmath>

namespace qse::variance_reduction {
    class ControlVariates{
    public:
        template <typename Experiment>
        qse::simulation::SimulationResult run(std::size_t pilot_trials, std::size_t main_trials, Experiment &&experiment, double control_expectation, double confidence_level = 0.95) {
            if (pilot_trials < 2 || main_trials < 2) {
                throw std::invalid_argument("Both sample counts must be atleast two");
            }
            if (!std::isfinite(control_expectation)) {
                throw std::invalid_argument("Control expectation must be finite");
            }
            std::vector<std::pair<double,double>> pilot_samples;
            pilot_samples.reserve(pilot_trials);
            double mean_x = 0.0;
            double mean_y = 0.0;
            for(std::size_t i = 0;i<pilot_trials;i++){
                auto [x, y] = experiment();
                if (!std::isfinite(x) || !std::isfinite(y)) {
                    throw std::runtime_error("Experiment returned non-finite values");
                }
                pilot_samples.emplace_back(x, y);
                mean_x += x;
                mean_y += y;
            }
            mean_x /= pilot_trials;
            mean_y /= pilot_trials;
            double covariance = 0.0;
            double variance_y = 0.0;
            for(const auto &[x, y] : pilot_samples){
                covariance += (x - mean_x) * (y - mean_y);
                variance_y += (y - mean_y) * (y - mean_y);
            }
            covariance /= (pilot_trials - 1);
            variance_y /= (pilot_trials - 1);
            if(!std::isfinite(covariance)) {
                throw std::invalid_argument("Covariance must be finite");
            }
            if (variance_y <= 0.0 || !std::isfinite(variance_y)) {
                throw std::invalid_argument("Control variable must have positive variance");
            }
            double beta = covariance / variance_y;
            if (!std::isfinite(beta)) {
                throw std::runtime_error("Invalid control variate coefficient");
            }
            std::vector<double> adjusted_samples;
            adjusted_samples.reserve(main_trials);
            for (std::size_t i = 0; i < main_trials; ++i) {
                auto [x, y] = experiment();
                if (!std::isfinite(x) || !std::isfinite(y)) {
                    throw std::runtime_error("Experiment returned non-finite values");
                }
                adjusted_samples.push_back(x - beta * (y - control_expectation));
            }
            std::size_t index = 0;
            auto function = [&]() {
                return adjusted_samples[index++];
            };
            qse::simulation::MonteCarloSimulation simulation;
            return simulation.run(main_trials, function, confidence_level);
        }
    };
}