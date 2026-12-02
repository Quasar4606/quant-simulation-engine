#include <iostream>
#include <cstddef>

#include <qse/random/random.hpp>
#include <qse/distributions/uniform.hpp>
#include <qse/simulation/monte_carlo.hpp>

int main() {
    qse::random::RandomEngine rng(42);
    qse::distributions::UniformDistribution dist(-1, 1);
    auto experiment = [&]() -> double {
        double x = dist.sample(rng), y = dist.sample(rng);
        if(x*x + y*y <= 1) return 4.0;
        return 0.0;
    };
    qse::simulation::MonteCarloSimulation simulation;
    std::size_t trials = 10'000'000;
    auto result = simulation.run(trials, experiment);
    std::cout << "Trials: " << trials << '\n';
    std::cout << "Estimate: " << result.mean << '\n';
    std::cout << "Variance: " << result.variance << '\n';
    std::cout << "Standard deviation: " << result.standard_deviation << '\n';
    std::cout << "Standard error: " << result.standard_error << '\n';
    std::cout << "Lower confidence interval: " << result.confidence_interval_lower << '\n';
    std::cout << "Upper confidence interval: " << result.confidence_interval_upper << '\n';
}