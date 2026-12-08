#include <qse/random/random.hpp>
#include <qse/variance_reduction/control_variates.hpp>
#include <qse/simulation/monte_carlo.hpp>
#include <qse/distributions/uniform.hpp>

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <limits>

int main() {
    constexpr std::size_t pilot_trials = 100'000;
    constexpr std::size_t main_trials = 1'000'000;

    const double true_value = std::exp(1.0) - 1.0;

    // Experiment: X = exp(U), Y = U, U ~ Uniform(0,1)
    qse::random::RandomEngine rng(42);

    auto experiment = [&]() {
        qse::distributions::UniformDistribution uniform(0.0, 1.0);
        double u = uniform.sample(rng);
        return std::pair<double, double>{std::exp(u), u};
    };

    qse::variance_reduction::ControlVariates control_variates;

    // Test 1: Estimate is accurate
    auto result = control_variates.run(
        pilot_trials, main_trials, experiment, 0.5
    );

    assert(std::abs(result.mean - true_value) < 0.001);

    // Test 2: Variance reduction
    qse::random::RandomEngine rng_standard(42);

    auto ordinary_experiment = [&]() {
        qse::distributions::UniformDistribution uniform(0.0, 1.0);
        double u = uniform.sample(rng_standard);
        return std::exp(u);
    };

    qse::simulation::MonteCarloSimulation simulation;

    auto standard_result = simulation.run(
        pilot_trials + main_trials, ordinary_experiment
    );

    double control_estimator_variance =
    result.variance / main_trials;

    double standard_estimator_variance =
    standard_result.variance / (pilot_trials + main_trials);

    assert(control_estimator_variance < standard_estimator_variance);

    // Test 3: Invalid sample counts
    bool invalid_trials_caught = false;

    try {
        control_variates.run(
            1, main_trials, experiment, 0.5
        );
    } catch (const std::invalid_argument&) {
        invalid_trials_caught = true;
    }

    assert(invalid_trials_caught);

    // Test 4: Constant control variable
    bool zero_variance_caught = false;

    auto constant_experiment = []() {
        return std::pair<double, double>{2.0, 1.0};
    };

    try {
        control_variates.run(
            pilot_trials, main_trials, constant_experiment, 1.0
        );
    } catch (const std::invalid_argument&) {
        zero_variance_caught = true;
    }

    assert(zero_variance_caught);

    // Test 5: Non-finite observations
    bool non_finite_caught = false;

    auto invalid_experiment = []() {
        return std::pair<double, double>{
            std::numeric_limits<double>::quiet_NaN(), 1.0
        };
    };

    try {
        control_variates.run(
            pilot_trials, main_trials, invalid_experiment, 0.5
        );
    } catch (const std::runtime_error&) {
        non_finite_caught = true;
    }

    assert(non_finite_caught);

    std::cout << "All control variates tests passed!\n";
}
