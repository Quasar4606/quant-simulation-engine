#include <qse/random/random.hpp>
#include <qse/distributions/uniform.hpp>
#include <qse/simulation/monte_carlo.hpp>

#include <iostream>
#include <cstddef>

int main() {
    constexpr std::size_t trials = 1'000'000;

    qse::random::RandomEngine rng(42);
    qse::distributions::UniformDistribution dist(-1.0, 1.0);

    qse::simulation::MonteCarloSimulation simulation;

    auto experiment = [&]() -> double {
        double x = dist.sample(rng);
        double y = dist.sample(rng);

        return (x * x + y * y <= 1.0) ? 1.0 : 0.0;
    };

    auto result = simulation.run(trials, experiment);

    std::cout << "Monte Carlo Probability Estimation\n";
    std::cout << "-----------------------------------\n";
    std::cout << "Trials: " << trials << '\n';
    std::cout << "Estimated probability: " << result.mean << '\n';
    std::cout << "Standard error: " << result.standard_error << '\n';

    std::cout << "95% CI: ["
              << result.confidence_interval_lower << ", "
              << result.confidence_interval_upper << "]\n";

    std::cout << "Estimated pi: " << 4.0 * result.mean << '\n';
}
