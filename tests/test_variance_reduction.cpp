
#include <qse/random/random.hpp>
#include <qse/simulation/monte_carlo.hpp>
#include <qse/variance_reduction/antithetic.hpp>
#include <qse/distributions/uniform.hpp>

#include <iostream>
#include <cmath>
#include <cassert>
#include <cstddef>
#include <utility>

int main() {
    constexpr std::size_t trials = 1'000'000;
    constexpr double expected = 1.0 / 3.0;
    constexpr double tolerance = 0.005;

    // Separate RNGs for reproducibility
    qse::random::RandomEngine rng_standard(42);
    qse::random::RandomEngine rng_antithetic(42);

    qse::simulation::MonteCarloSimulation simulation;
    qse::variance_reduction::AntitheticVariates antithetic;

    // Function whose expectation we want to estimate
    auto function = [](double u) {
        return u * u;
    };

    // Generate standard uniform samples
    auto standard_sampler = [](auto& rng) {
        qse::distributions::UniformDistribution uniform(0.0, 1.0);
        double u = uniform.sample(rng);
        return u;
    };

    // Standard Monte Carlo: 2N evaluations
    auto standard_experiment = [&]() {
        return function(standard_sampler(rng_standard));
    };

    auto standard_result = simulation.run(
        2 * trials, standard_experiment
    );

    // Antithetic sampler
    auto antithetic_sampler = [](auto& rng) {
        qse::distributions::UniformDistribution uniform(0.0, 1.0);
        double u = uniform.sample(rng);
        return std::pair{u, 1.0 - u};
    };

    // Antithetic Monte Carlo: N pairs = 2N evaluations
    auto antithetic_result = antithetic.run(
        trials,
        function,
        antithetic_sampler,
        rng_antithetic
    );

    // Check estimates
    assert(std::abs(standard_result.mean - expected) < tolerance);
    assert(std::abs(antithetic_result.mean - expected) < tolerance);

    // Check variance reduction
    assert(antithetic_result.variance < standard_result.variance / 2.0);

    std::cout << "Standard estimate: "
              << standard_result.mean << '\n';

    std::cout << "Antithetic estimate: "
              << antithetic_result.mean << '\n';

    std::cout << "Standard variance: "
              << standard_result.variance << '\n';

    std::cout << "Antithetic variance: "
              << antithetic_result.variance << '\n';

    double variance_reduction_ratio = (standard_result.variance / 2.0) / antithetic_result.variance;

    std::cout << "Equal-cost variance reduction ratio: "
          << variance_reduction_ratio << '\n';
    
    std::cout << "All variance reduction tests passed!\n";
}
