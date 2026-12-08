#include <qse/random/random.hpp>
#include <qse/stochastic/brownian_motion.hpp>

#include <iostream>
#include <cstddef>

int main() {
    constexpr double T = 1.0;
    constexpr std::size_t steps = 100;

    qse::random::RandomEngine rng(42);

    qse::stochastic::BrownianMotion brownian(T, steps);

    auto path = brownian.simulate(rng);

    std::cout << "Brownian Motion Simulation\n";
    std::cout << "---------------------------\n";

    std::cout << "Time horizon: " << T << '\n';
    std::cout << "Steps: " << steps << '\n';
    std::cout << "Path size: " << path.size() << "\n\n";

    std::cout << "First 10 path values:\n";

    for (std::size_t i = 0; i < 10 && i < path.size(); ++i) {
        std::cout << "W[" << i << "] = " << path[i] << '\n';
    }

    std::cout << "\nFinal value W(T): " << path.back() << '\n';
}
