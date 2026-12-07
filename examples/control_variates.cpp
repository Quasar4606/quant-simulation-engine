
#include <qse/random/random.hpp>
#include <qse/variance_reduction/control_variates.hpp>
#include <qse/simulation/monte_carlo.hpp>
#include <qse/distributions/uniform.hpp>

#include <cmath>
#include <iostream>
#include <utility>

int main() {
    constexpr std::size_t pilot_trials = 100'000;
    constexpr std::size_t main_trials = 1'000'000;
    const double true_value = std::exp(1.0) - 1.0;

    // 1. Ordinary Monte Carlo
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

    // 2. Control Variates
    qse::random::RandomEngine rng_control(42);

    auto control_experiment = [&]() {
        qse::distributions::UniformDistribution uniform(0.0, 1.0);
        double u = uniform.sample(rng_standard);
        return std::pair<double, double>{std::exp(u), u};
    };

    qse::variance_reduction::ControlVariates control_variates;

    auto control_result = control_variates.run(
        pilot_trials, main_trials, control_experiment, 0.5
    );

    // 3. Print comparison
    std::cout << "True value: " << true_value << "\n\n";

    std::cout << "Ordinary Monte Carlo\n";
    std::cout << "Estimate: " << standard_result.mean << '\n';
    std::cout << "Variance: " << standard_result.variance << '\n';
    std::cout << "Standard error: " << standard_result.standard_error << '\n';
    std::cout << "95% CI: ["
              << standard_result.confidence_interval_lower << ", "
              << standard_result.confidence_interval_upper << "]\n\n";

    std::cout << "Control Variates\n";
    std::cout << "Estimate: " << control_result.mean << '\n';
    std::cout << "Variance: " << control_result.variance << '\n';
    std::cout << "Standard error: " << control_result.standard_error << '\n';
    std::cout << "95% CI: ["
              << control_result.confidence_interval_lower << ", "
              << control_result.confidence_interval_upper << "]\n\n";

    // 4. Variance reduction
    double ratio = standard_result.variance / control_result.variance;

    double reduction = (1.0 - control_result.variance /
                        standard_result.variance) * 100.0;

    std::cout << "Variance reduction factor: " << ratio << "x\n";
    std::cout << "Variance reduction: " << reduction << "%\n";
}
