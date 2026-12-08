#include <qse/random/random.hpp>
#include <qse/integration/monte_carlo_integrator.hpp>

#include <iostream>
#include <cstddef>

int main() {
    constexpr std::size_t trials = 1'000'000;

    qse::random::RandomEngine rng(42);
    qse::integration::MonteCarloIntegrator integrator;

    auto function = [](double x) {
        return x * x;
    };

    auto result = integrator.integrate(
        0.0, 1.0, trials, function, rng
    );

    std::cout << "Monte Carlo Numerical Integration\n";
    std::cout << "----------------------------------\n";

    std::cout << "Integral: x^2 from 0 to 1\n";
    std::cout << "Exact value: " << 1.0 / 3.0 << '\n';
    std::cout << "Estimate: " << result.estimate << '\n';
    std::cout << "Variance: " << result.variance << '\n';
    std::cout << "Standard deviation: "
              << result.standard_deviation << '\n';
    std::cout << "Standard error: " << result.standard_error << '\n';

    std::cout << "95% CI: ["
              << result.confidence_interval_lower << ", "
              << result.confidence_interval_upper << "]\n";
}
