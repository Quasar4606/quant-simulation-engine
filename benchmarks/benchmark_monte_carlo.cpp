#include <qse/random/random.hpp>
#include <qse/distributions/uniform.hpp>
#include <qse/simulation/monte_carlo.hpp>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    using Clock = std::chrono::steady_clock;

    constexpr int repetitions = 5;

    const std::vector<std::size_t> trial_counts = {
        10'000,
        100'000,
        1'000'000,
        5'000'000
    };

    qse::simulation::MonteCarloSimulation simulation;
    qse::distributions::UniformDistribution uniform(0.0, 1.0);

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Monte Carlo Throughput Benchmark\n\n";

    std::cout << std::left
              << std::setw(15) << "Trials"
              << std::setw(18) << "Median (ms)"
              << std::setw(22) << "Throughput (M/s)"
              << "Average Estimate\n";

    for (std::size_t trials : trial_counts) {
        std::vector<double> timings;
        double estimate_sum = 0.0;

        // Warm-up run
        {
            qse::random::RandomEngine rng(42);

            auto experiment = [&]() {
                double x = uniform.sample(rng);
                return x * x;
            };

            simulation.run(10'000, experiment);
        }

        for (int rep = 0; rep < repetitions; ++rep) {
            qse::random::RandomEngine rng(42 + rep);

            auto experiment = [&]() {
                double x = uniform.sample(rng);
                return x * x;
            };

            const auto start = Clock::now();

            auto result = simulation.run(trials, experiment);

            const auto end = Clock::now();

            const double elapsed_ms =
                std::chrono::duration<double, std::milli>(
                    end - start
                ).count();

            timings.push_back(elapsed_ms);
            estimate_sum += result.mean;
        }

        std::sort(timings.begin(), timings.end());

        const double median_ms = timings[timings.size() / 2];

        const double throughput =
            static_cast<double>(trials) / (median_ms / 1000.0);

        const double average_estimate =
            estimate_sum / repetitions;

        std::cout << std::left
                  << std::setw(15) << trials
                  << std::setw(18) << median_ms
                  << std::setw(22) << throughput / 1e6
                  << average_estimate << '\n';
    }
}
