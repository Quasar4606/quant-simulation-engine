#include <qse/random/random.hpp>
#include <qse/distributions/uniform.hpp>
#include <qse/simulation/monte_carlo.hpp>
#include <qse/variance_reduction/antithetic.hpp>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    using Clock = std::chrono::steady_clock;

    constexpr int repetitions = 7;

    // Number of antithetic pairs.
    const std::vector<std::size_t> pair_counts = {
        10'000,
        100'000,
        1'000'000,
        5'000'000
    };

    qse::simulation::MonteCarloSimulation standard_simulation;
    qse::variance_reduction::AntitheticVariates antithetic_simulation;

    qse::distributions::UniformDistribution uniform(0.0, 1.0);

    auto function = [](double x) {
        return x * x;
    };

    std::cout << std::fixed << std::setprecision(9);
    std::cout << "Standard MC vs Antithetic Variates\n\n";

    std::cout << std::left
              << std::setw(12) << "Pairs"
              << std::setw(17) << "Method"
              << std::setw(15) << "Median (ms)"
              << std::setw(18) << "Throughput(M/s)"
              << std::setw(16) << "Estimate"
              << std::setw(18) << "Estimator Var"
              << "Std Error\n";

    for (std::size_t pairs : pair_counts) {
        std::vector<double> standard_timings;
        std::vector<double> antithetic_timings;

        double standard_estimate_sum = 0.0;
        double antithetic_estimate_sum = 0.0;

        double standard_estimator_variance_sum = 0.0;
        double antithetic_estimator_variance_sum = 0.0;

        double standard_se_sum = 0.0;
        double antithetic_se_sum = 0.0;

        // Warm-up runs
        {
            qse::random::RandomEngine standard_rng(42);
            qse::random::RandomEngine antithetic_rng(42);

            auto standard_experiment = [&]() {
                return function(uniform.sample(standard_rng));
            };

            standard_simulation.run(20'000, standard_experiment);

            auto sampler = [&](qse::random::RandomEngine& rng) {
                double u = uniform.sample(rng);
                return std::pair<double, double>{u, 1.0 - u};
            };

            antithetic_simulation.run(
                10'000, function, sampler, antithetic_rng
            );
        }

        for (int rep = 0; rep < repetitions; ++rep) {
            // Standard Monte Carlo: 2N independent observations.
            qse::random::RandomEngine standard_rng(1000 + rep);

            auto standard_experiment = [&]() {
                return function(uniform.sample(standard_rng));
            };

            const auto standard_start = Clock::now();

            auto standard_result = standard_simulation.run(
                2 * pairs, standard_experiment
            );

            const auto standard_end = Clock::now();

            const double standard_ms =
                std::chrono::duration<double, std::milli>(
                    standard_end - standard_start
                ).count();

            standard_timings.push_back(standard_ms);

            standard_estimate_sum += standard_result.mean;

            const double standard_estimator_variance =
                standard_result.variance /
                static_cast<double>(2 * pairs);

            standard_estimator_variance_sum +=
                standard_estimator_variance;

            standard_se_sum += standard_result.standard_error;

            // Antithetic Monte Carlo: N pairs, 2N evaluations.
            qse::random::RandomEngine antithetic_rng(2000 + rep);

            auto sampler = [&](qse::random::RandomEngine& rng) {
                double u = uniform.sample(rng);
                return std::pair<double, double>{u, 1.0 - u};
            };

            const auto antithetic_start = Clock::now();

            auto antithetic_result = antithetic_simulation.run(
                pairs,
                function,
                sampler,
                antithetic_rng
            );

            const auto antithetic_end = Clock::now();

            const double antithetic_ms =
                std::chrono::duration<double, std::milli>(
                    antithetic_end - antithetic_start
                ).count();

            antithetic_timings.push_back(antithetic_ms);

            antithetic_estimate_sum += antithetic_result.mean;

            const double antithetic_estimator_variance =
                antithetic_result.variance /
                static_cast<double>(pairs);

            antithetic_estimator_variance_sum +=
                antithetic_estimator_variance;

            antithetic_se_sum += antithetic_result.standard_error;
        }

        std::sort(
            standard_timings.begin(),
            standard_timings.end()
        );

        std::sort(
            antithetic_timings.begin(),
            antithetic_timings.end()
        );

        const double standard_median_ms =
            standard_timings[repetitions / 2];

        const double antithetic_median_ms =
            antithetic_timings[repetitions / 2];

        const double total_evaluations =
            static_cast<double>(2 * pairs);

        const double standard_throughput =
            total_evaluations / (standard_median_ms / 1000.0);

        const double antithetic_throughput =
            total_evaluations / (antithetic_median_ms / 1000.0);

        const double standard_estimate =
            standard_estimate_sum / repetitions;

        const double antithetic_estimate =
            antithetic_estimate_sum / repetitions;

        const double standard_estimator_variance =
            standard_estimator_variance_sum / repetitions;

        const double antithetic_estimator_variance =
            antithetic_estimator_variance_sum / repetitions;

        const double standard_se =
            standard_se_sum / repetitions;

        const double antithetic_se =
            antithetic_se_sum / repetitions;

        const double variance_reduction =
            standard_estimator_variance /
            antithetic_estimator_variance;

        std::cout << std::left
                  << std::setw(12) << pairs
                  << std::setw(17) << "Standard"
                  << std::setw(15) << standard_median_ms
                  << std::setw(18) << standard_throughput / 1e6
                  << std::setw(16) << standard_estimate
                  << std::setw(18) << standard_estimator_variance
                  << standard_se << '\n';

        std::cout << std::left
                  << std::setw(12) << pairs
                  << std::setw(17) << "Antithetic"
                  << std::setw(15) << antithetic_median_ms
                  << std::setw(18) << antithetic_throughput / 1e6
                  << std::setw(16) << antithetic_estimate
                  << std::setw(18) << antithetic_estimator_variance
                  << antithetic_se << '\n';

        std::cout << "Variance reduction: "
                  << variance_reduction << "x\n\n";
    }
}
