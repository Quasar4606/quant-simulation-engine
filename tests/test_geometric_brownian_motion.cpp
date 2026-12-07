
#include <qse/stochastic/geometric_brownian_motion.hpp>
#include <qse/random/random.hpp>
#include <qse/simulation/monte_carlo.hpp>

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>

int main() {
    // Test 1: Path size and initial price
    {
        constexpr std::size_t steps = 100;

        qse::stochastic::GeometricBrownianMotion gbm(
            100.0, 0.08, 0.2, 1.0, steps
        );

        qse::random::RandomEngine rng(42);
        auto path = gbm.simulate(rng);

        assert(path.size() == steps + 1);
        assert(path[0] == 100.0);
    }

    // Test 2: All prices remain positive
    {
        qse::stochastic::GeometricBrownianMotion gbm(
            100.0, 0.08, 0.3, 1.0, 100
        );

        qse::random::RandomEngine rng(42);
        auto path = gbm.simulate(rng);

        for (double price : path) {
            assert(price > 0.0);
            assert(std::isfinite(price));
        }
    }

    // Test 3: Reproducibility
    {
        qse::stochastic::GeometricBrownianMotion gbm(
            100.0, 0.08, 0.2, 1.0, 100
        );

        qse::random::RandomEngine rng1(42);
        qse::random::RandomEngine rng2(42);

        auto path1 = gbm.simulate(rng1);
        auto path2 = gbm.simulate(rng2);

        assert(path1 == path2);
    }

    // Test 4: Invalid parameters
    {
        auto throws_invalid = [](double S0, double mu,
                                 double sigma, double T,
                                 std::size_t steps) {
            try {
                qse::stochastic::GeometricBrownianMotion gbm(
                    S0, mu, sigma, T, steps
                );
            } catch (const std::invalid_argument&) {
                return true;
            }
            return false;
        };

        assert(throws_invalid(0.0, 0.08, 0.2, 1.0, 100));
        assert(throws_invalid(100.0, NAN, 0.2, 1.0, 100));
        assert(throws_invalid(100.0, 0.08, -0.2, 1.0, 100));
        assert(throws_invalid(100.0, 0.08, 0.2, 0.0, 100));
        assert(throws_invalid(100.0, 0.08, 0.2, 1.0, 0));
    }

    // Test 5: Statistical validation of terminal prices
    {
        constexpr double S0 = 100.0;
        constexpr double mu = 0.08;
        constexpr double sigma = 0.25;
        constexpr double T = 1.5;

        constexpr std::size_t steps = 100;
        constexpr std::size_t num_paths = 30000;

        qse::stochastic::GeometricBrownianMotion gbm(
            S0, mu, sigma, T, steps
        );

        qse::random::RandomEngine rng(42);
        qse::simulation::MonteCarloSimulation simulation;

        auto result = simulation.run(
            num_paths,
            [&]() {
                auto path = gbm.simulate(rng);
                return path.back();
            }
        );

        const double expected_mean = S0 * std::exp(mu * T);

        const double expected_variance =
            S0 * S0 * std::exp(2.0 * mu * T) *
            (std::exp(sigma * sigma * T) - 1.0);

        // Statistical tolerances: approximately five standard errors.
        const double mean_tolerance =
            5.0 * std::sqrt(expected_variance / num_paths);

        const double variance_tolerance =
            5.0 * expected_variance *
            std::sqrt(2.0 / (num_paths - 1));

        assert(std::abs(result.mean - expected_mean) < mean_tolerance);
        assert(std::abs(result.variance - expected_variance)
               < variance_tolerance);

        std::cout << "GBM terminal mean: " << result.mean << '\n';
        std::cout << "Theoretical mean: " << expected_mean << '\n';

        std::cout << "GBM terminal variance: "
                  << result.variance << '\n';
        std::cout << "Theoretical variance: "
                  << expected_variance << '\n';
    }

    std::cout << "All GBM tests passed!\n";

    return 0;
}
