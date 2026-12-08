#include <qse/random/random.hpp>
#include <qse/stochastic/geometric_brownian_motion.hpp>

#include <iostream>
#include <cstddef>

int main() {
    constexpr double initial_price = 100.0;
    constexpr double drift = 0.08;
    constexpr double volatility = 0.20;
    constexpr double T = 1.0;
    constexpr std::size_t steps = 252;

    qse::random::RandomEngine rng(42);

    qse::stochastic::GeometricBrownianMotion gbm(
        initial_price, drift, volatility, T, steps
    );

    auto path = gbm.simulate(rng);

    std::cout << "Geometric Brownian Motion\n";
    std::cout << "-------------------------\n";

    std::cout << "Initial price: " << initial_price << '\n';
    std::cout << "Drift: " << drift << '\n';
    std::cout << "Volatility: " << volatility << '\n';
    std::cout << "Time horizon: " << T << '\n';
    std::cout << "Steps: " << steps << "\n\n";

    std::cout << "First 10 prices:\n";

    for (std::size_t i = 0; i < 10 && i < path.size(); ++i) {
        std::cout << "S[" << i << "] = " << path[i] << '\n';
    }

    std::cout << "\nFinal price: " << path.back() << '\n';
}
