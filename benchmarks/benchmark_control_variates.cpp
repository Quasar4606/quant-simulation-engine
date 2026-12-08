#include <qse/random/random.hpp>
#include <qse/distributions/uniform.hpp>
#include <qse/simulation/monte_carlo.hpp>
#include <qse/variance_reduction/control_variates.hpp>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

using Clock = std::chrono::steady_clock;

constexpr std::size_t repetitions = 7;
constexpr std::size_t warmup_trials = 10'000;
constexpr double pilot_fraction = 0.10;
constexpr double control_expectation = 0.5;

const std::vector<std::size_t> total_budgets = {
    10'000,
    100'000,
    1'000'000,
    5'000'000
};

double median(std::vector<double> values) {
    std::sort(values.begin(), values.end());

    const std::size_t n = values.size();

    if (n % 2 == 0) {
        return (values[n / 2 - 1] + values[n / 2]) / 2.0;
    }

    return values[n / 2];
}

struct BenchmarkResult {
    double median_ms = 0.0;
    double throughput = 0.0;
    double average_estimate = 0.0;
    double average_estimator_variance = 0.0;
    double average_standard_error = 0.0;
};

int main() {
    using qse::random::RandomEngine;
    using qse::distributions::UniformDistribution;
    using qse::simulation::MonteCarloSimulation;
    using qse::variance_reduction::ControlVariates;

    UniformDistribution uniform(0.0, 1.0);

    MonteCarloSimulation standard_simulation;
    ControlVariates control_simulation;

    // Warm-up runs.
    {
        RandomEngine standard_rng(42);

        auto standard_experiment = [&]() {
            double u = uniform.sample(standard_rng);
            return std::exp(u);
        };

        standard_simulation.run(
            warmup_trials,
            standard_experiment
        );
    }

    {
        RandomEngine control_rng(43);

        auto control_experiment = [&]() {
            double u = uniform.sample(control_rng);

            return std::pair<double, double>{
                std::exp(u),
                u
            };
        };

        const std::size_t pilot_trials =
            warmup_trials / 10;

        const std::size_t main_trials =
            warmup_trials - pilot_trials;

        control_simulation.run(
            pilot_trials,
            main_trials,
            control_experiment,
            control_expectation
        );
    }

    std::cout << std::fixed << std::setprecision(9);

    std::cout << "\nControl Variates Benchmark\n";
    std::cout << "Estimating E[exp(U)], U ~ Uniform(0,1)\n";
    std::cout << "Exact value: " << std::exp(1.0) - 1.0 << "\n";
    std::cout << "Pilot fraction: " << pilot_fraction * 100.0 << "%\n";
    std::cout << "Repetitions: " << repetitions << "\n\n";

    std::cout
        << std::left
        << std::setw(12) << "Budget"
        << std::setw(18) << "Method"
        << std::right
        << std::setw(16) << "Median (ms)"
        << std::setw(19) << "Throughput(M/s)"
        << std::setw(16) << "Estimate"
        << std::setw(19) << "Estimator Var"
        << std::setw(17) << "Std Error"
        << '\n';

    for (std::size_t budget : total_budgets) {
        const std::size_t pilot_trials =
            static_cast<std::size_t>(budget * pilot_fraction);

        const std::size_t main_trials =
            budget - pilot_trials;

        std::vector<double> standard_times;
        std::vector<double> control_times;

        double standard_estimate_sum = 0.0;
        double control_estimate_sum = 0.0;

        double standard_variance_sum = 0.0;
        double control_variance_sum = 0.0;

        double standard_se_sum = 0.0;
        double control_se_sum = 0.0;

        for (std::size_t rep = 0; rep < repetitions; ++rep) {
            // Standard Monte Carlo.
            {
                RandomEngine standard_rng(1000 + rep);

                auto standard_experiment = [&]() {
                    double u = uniform.sample(standard_rng);
                    return std::exp(u);
                };

                const auto start = Clock::now();

                auto result = standard_simulation.run(
                    budget,
                    standard_experiment
                );

                const auto end = Clock::now();

                const double elapsed_ms =
                    std::chrono::duration<double, std::milli>(
                        end - start
                    ).count();

                standard_times.push_back(elapsed_ms);

                standard_estimate_sum += result.mean;

                const double estimator_variance =
                    result.variance / budget;

                standard_variance_sum += estimator_variance;
                standard_se_sum += std::sqrt(estimator_variance);
            }

            // Control variates.
            {
                RandomEngine control_rng(2000 + rep);

                // IMPORTANT: This lambda takes no arguments.
                // It captures control_rng by reference.
                auto control_experiment = [&]() {
                    double u = uniform.sample(control_rng);

                    return std::pair<double, double>{
                        std::exp(u),
                        u
                    };
                };

                const auto start = Clock::now();

                auto result = control_simulation.run(
                    pilot_trials,
                    main_trials,
                    control_experiment,
                    control_expectation
                );

                const auto end = Clock::now();

                const double elapsed_ms =
                    std::chrono::duration<double, std::milli>(
                        end - start
                    ).count();

                control_times.push_back(elapsed_ms);

                control_estimate_sum += result.mean;

                // Conditional estimator variance, given the
                // beta estimated from the independent pilot sample.
                const double estimator_variance =
                    result.variance / main_trials;

                control_variance_sum += estimator_variance;
                control_se_sum += std::sqrt(estimator_variance);
            }
        }

        // Average statistics across repetitions.
        const double standard_estimate =
            standard_estimate_sum / repetitions;

        const double control_estimate =
            control_estimate_sum / repetitions;

        const double standard_variance =
            standard_variance_sum / repetitions;

        const double control_variance =
            control_variance_sum / repetitions;

        const double standard_se =
            standard_se_sum / repetitions;

        const double control_se =
            control_se_sum / repetitions;

        // Median runtime.
        const double standard_median_ms =
            median(standard_times);

        const double control_median_ms =
            median(control_times);

        // Throughput uses the total number of random samples.
        const double standard_throughput =
            budget / (standard_median_ms / 1000.0) / 1e6;

        const double control_throughput =
            budget / (control_median_ms / 1000.0) / 1e6;

        const double variance_reduction =
            standard_variance / control_variance;

        std::cout
            << std::left
            << std::setw(12) << budget
            << std::setw(18) << "Standard"
            << std::right
            << std::setw(16) << standard_median_ms
            << std::setw(19) << standard_throughput
            << std::setw(16) << standard_estimate
            << std::setw(19) << standard_variance
            << std::setw(17) << standard_se
            << '\n';

        std::cout
            << std::left
            << std::setw(12) << ""
            << std::setw(18) << "Control Variates"
            << std::right
            << std::setw(16) << control_median_ms
            << std::setw(19) << control_throughput
            << std::setw(16) << control_estimate
            << std::setw(19) << control_variance
            << std::setw(17) << control_se
            << '\n';

        std::cout
            << "Variance reduction: "
            << variance_reduction
            << "x\n\n";
    }

    return 0;
}
