
#include <qse/integration/monte_carlo_integrator.hpp>

#include <iostream>
#include <cmath>
#include <stdexcept>
#include <cassert>

int main() {
    qse::random::RandomEngine rng(42);
    qse::integration::MonteCarloIntegrator integrator;

    constexpr std::size_t trials = 1'000'000;
    constexpr double tolerance = 0.005;

    // Test 1: Integral of x^2 from 0 to 1 = 1/3
    auto result1 = integrator.integrate(
        0.0, 1.0, trials,
        [](double x) { return x * x; },
        rng
    );

    std::cout << "Integral x^2: " << result1.estimate << '\n';

    assert(std::abs(result1.estimate - 1.0 / 3.0) < tolerance);
    assert(result1.confidence_interval_lower <= 1.0 / 3.0);
    assert(result1.confidence_interval_upper >= 1.0 / 3.0);

    // Test 2: Integral of x from 0 to 2 = 2
    auto result2 = integrator.integrate(
        0.0, 2.0, trials,
        [](double x) { return x; },
        rng
    );

    std::cout << "Integral x: " << result2.estimate << '\n';
    assert(std::abs(result2.estimate - 2.0) < tolerance);

    // Test 3: Integral of x from -1 to 1 = 0
    auto result3 = integrator.integrate(
        -1.0, 1.0, trials,
        [](double x) { return x; },
        rng
    );

    std::cout << "Integral symmetric x: " << result3.estimate << '\n';
    assert(std::abs(result3.estimate) < tolerance);

    // Test 4: Invalid integration bounds
    bool exception_thrown = false;

    try {
        integrator.integrate(
            2.0, 1.0, trials,
            [](double x) { return x; },
            rng
        );
    }
    catch (const std::invalid_argument&) {
        exception_thrown = true;
    }

    assert(exception_thrown);

    std::cout << "All integration tests passed!\n";
}
