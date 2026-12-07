
#include <qse/stochastic/brownian_motion.hpp>
#include <qse/random/random.hpp>
#include <qse/simulation/monte_carlo.hpp>

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

int main() {
    // Test 1: Path size
    {
        constexpr std::size_t steps = 100;
        qse::stochastic::BrownianMotion bm(1.0, steps);
        qse::random::RandomEngine rng(42);

        auto path = bm.simulate(rng);

        assert(path.size() == steps + 1);
    }

    // Test 2: Initial condition W(0) = 0
    {
        qse::stochastic::BrownianMotion bm(1.0, 100);
        qse::random::RandomEngine rng(42);

        auto path = bm.simulate(rng);

        assert(path[0] == 0.0);
    }

    // Test 3: Reproducibility with the same seed
    {
        qse::stochastic::BrownianMotion bm(1.0, 100);

        qse::random::RandomEngine rng1(42);
        qse::random::RandomEngine rng2(42);

        auto path1 = bm.simulate(rng1);
        auto path2 = bm.simulate(rng2);

        assert(path1 == path2);
    }

    // Test 4: Invalid parameters
    {
        bool threw = false;

        try {
            qse::stochastic::BrownianMotion bm(0.0, 100);
        } catch (const std::invalid_argument&) {
            threw = true;
        }

        assert(threw);

        threw = false;

        try {
            qse::stochastic::BrownianMotion bm(1.0, 0);
        } catch (const std::invalid_argument&) {
            threw = true;
        }

        assert(threw);
    }

    // Test 5: Statistical validation of terminal values
    {
        constexpr double T = 2.5;
        constexpr std::size_t steps = 100;
        constexpr std::size_t num_paths = 20000;

        qse::stochastic::BrownianMotion bm(T, steps);
        qse::random::RandomEngine rng(42);
        qse::simulation::MonteCarloSimulation simulation;

        auto result = simulation.run(
            num_paths,
            [&]() {
                auto path = bm.simulate(rng);
                return path.back();
            }
        );

        // Theoretical properties:
        // E[W(T)] = 0
        // Var[W(T)] = T

        assert(std::abs(result.mean) < 0.06);
        assert(std::abs(result.variance - T) < 0.1);

        std::cout << "Brownian terminal mean: "
                  << result.mean << '\n';

        std::cout << "Brownian terminal variance: "
                  << result.variance << '\n';
    }

    std::cout << "All Brownian motion tests passed!\n";

    return 0;
}
