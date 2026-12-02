#include <qse/random/random.hpp>
#include <qse/distributions/uniform.hpp>
#include <qse/simulation/monte_carlo.hpp>

#include <iostream>
#include <cstddef>
#include <cmath>

int main() {
    qse::random::RandomEngine rng(42);
    std::size_t trials = 1'000'000;
    qse::distributions::UniformDistribution dist(-1, 1);
    qse::simulation::MonteCarloSimulation simulation;
    auto experiment = [&]() -> double{
        double x = dist.sample(rng), y = dist.sample(rng);
        return (x*x + y*y <= 1.0) ? 1.0 : 0.0;
    };
    auto result = simulation.run(trials, experiment);
    std::cout << "Estimated probability: " << result.mean << '\n';
    std::cout << "Standard error: " << result.standard_error << '\n';
    std::cout << "Lower confidence interval: " << result.confidence_interval_lower << '\n';
    std::cout << "Upper confidence interval: " << result.confidence_interval_upper << '\n';
    std::cout << "Estimated value of pi: " << 4 * result.mean << '\n';
}