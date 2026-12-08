#include <qse/random/random.hpp>
#include <qse/distributions/uniform.hpp>
#include <qse/simulation/monte_carlo.hpp>
#include <qse/variance_reduction/antithetic.hpp>

#include <iostream>
#include <utility>
#include <cstddef>

int main() {
    constexpr std::size_t pairs = 1'000'000;

    qse::distributions::UniformDistribution uniform(0.0, 1.0);

    // Ordinary Monte Carlo: 2N evaluations
    qse::random::RandomEngine rng_standard(42);

    auto ordinary_experiment = [&]() {
        double u = uniform.sample(rng_standard);
        return u * u;
    };

    qse::simulation::MonteCarloSimulation simulation;

    auto standard_result = simulation.run(
        2 * pairs, ordinary_experiment
    );

    // Antithetic Monte Carlo: N pairs
    qse::random::RandomEngine rng_antithetic(42);

    auto sampler = [&](qse::random::RandomEngine& rng) {
        double u = uniform.sample(rng);
        return std::pair<double, double>{u, 1.0 - u};
    };

    auto function = [](double u) {
        return u * u;
    };

    qse::variance_reduction::AntitheticVariates antithetic;

    auto antithetic_result = antithetic.run(
        pairs, function, sampler, rng_antithetic
    );

    const double standard_estimator_variance =
        standard_result.variance / (2.0 * pairs);

    const double antithetic_estimator_variance =
        antithetic_result.variance / pairs;

    const double ratio =
        standard_estimator_variance / antithetic_estimator_variance;

    std::cout << "Antithetic Variates Comparison\n";
    std::cout << "------------------------------\n";

    std::cout << "Exact value: " << 1.0 / 3.0 << "\n\n";

    std::cout << "Ordinary MC estimate: "
              << standard_result.mean << '\n';

    std::cout << "Antithetic estimate: "
              << antithetic_result.mean << '\n';

    std::cout << "Ordinary standard error: "
              << standard_result.standard_error << '\n';

    std::cout << "Antithetic standard error: "
              << antithetic_result.standard_error << '\n';

    std::cout << "Equal-cost variance reduction: "
              << ratio << "x\n";

    std::cout << "Variance reduction: "
              << (1.0 - 1.0 / ratio) * 100.0 << "%\n";
}
