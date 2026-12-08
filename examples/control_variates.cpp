#include <qse/random/random.hpp>
#include <qse/variance_reduction/control_variates.hpp>
#include <qse/simulation/monte_carlo.hpp>
#include <qse/distributions/uniform.hpp>

#include <cmath>
#include <iostream>
#include <utility>
#include <cstddef>

int main() {
    constexpr std::size_t pilot_trials = 100'000;
    constexpr std::size_t main_trials = 1'000'000;

    const double true_value = std::exp(1.0) - 1.0;

    qse::distributions::UniformDistribution uniform(0.0, 1.0);

    // Ordinary Monte Carlo
    qse::random::RandomEngine rng_standard(42);

    auto ordinary_experiment = [&]() {
        double u = uniform.sample(rng_standard);
        return std::exp(u);
    };

    qse::simulation::MonteCarloSimulation simulation;

    auto standard_result = simulation.run(
        pilot_trials + main_trials, ordinary_experiment
    );

    // Control variates
    qse::random::RandomEngine rng_control(42);

    auto control_experiment = [&]() {
        double u = uniform.sample(rng_control);
        return std::pair<double, double>{std::exp(u), u};
    };

    qse::variance_reduction::ControlVariates control_variates;

    auto control_result = control_variates.run(
        pilot_trials, main_trials, control_experiment, 0.5
    );

    const double standard_variance =
        standard_result.variance / (pilot_trials + main_trials);

    const double control_variance =
        control_result.variance / main_trials;

    const double ratio = standard_variance / control_variance;

    std::cout << "Control Variates Comparison\n";
    std::cout << "---------------------------\n";

    std::cout << "Exact value: " << true_value << "\n\n";

    std::cout << "Ordinary MC estimate: "
              << standard_result.mean << '\n';

    std::cout << "Control variates estimate: "
              << control_result.mean << '\n';

    std::cout << "Ordinary standard error: "
              << standard_result.standard_error << '\n';

    std::cout << "Control variates standard error: "
              << control_result.standard_error << '\n';

    std::cout << "Variance reduction: " << ratio << "x\n";
}
