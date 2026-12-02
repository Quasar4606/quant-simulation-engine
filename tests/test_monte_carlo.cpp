#include <qse/simulation/monte_carlo.hpp>

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <limits>

void check_near(double actual, double expected, double tolerance) {
    if (std::abs(actual - expected) > tolerance) {
        throw std::runtime_error("Monte Carlo test failed");
    }
}

void test_single_trial() {
    qse::simulation::MonteCarloSimulation simulation;

    auto experiment = []() -> double {
        return 42.0;
    };

    auto result = simulation.run(1, experiment);

    check_near(result.mean, 42.0, 1e-12);
    check_near(result.variance, 0.0, 1e-12);
    check_near(result.standard_error, 0.0, 1e-12);
}

void test_zero_trials() {
    qse::simulation::MonteCarloSimulation simulation;

    auto experiment = []() -> double {
        return 42.0;
    };

    bool threw = false;

    try {
        simulation.run(0, experiment);
    }
    catch (const std::invalid_argument&) {
        threw = true;
    }

    if (!threw) {
        throw std::runtime_error("Zero trials were not rejected");
    }
}

void test_non_finite_output() {
    qse::simulation::MonteCarloSimulation simulation;

    auto experiment = []() -> double {
        return std::numeric_limits<double>::quiet_NaN();
    };

    bool threw = false;

    try {
        simulation.run(10, experiment);
    }
    catch (const std::runtime_error&) {
        threw = true;
    }

    if (!threw) {
        throw std::runtime_error("Non-finite output was not rejected");
    }
}

int main() {
    qse::simulation::MonteCarloSimulation simulation;

    std::vector<double> data = {2, 4, 4, 4, 5, 5, 7, 9};
    std::size_t index = 0;

    auto experiment = [&]() -> double {
        return data[index++];
    };

    auto result = simulation.run(data.size(), experiment);

    check_near(result.mean, 5.0, 1e-12);
    check_near(result.variance, 4.571428571428571, 1e-12);
    check_near(result.standard_deviation, std::sqrt(4.571428571428571), 1e-12);
    check_near(result.standard_error, std::sqrt(4.571428571428571 / 8.0), 1e-12);
    test_non_finite_output();
    test_single_trial();
    test_zero_trials();
    std::cout << "Monte Carlo statistics tests passed!\n";
}