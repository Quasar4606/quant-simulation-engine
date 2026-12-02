#include <qse/statistics/normal_quantile.hpp>

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <limits>

using qse::statistics::standard_normal_quantile;

void check_near(double actual, double expected, double tolerance) {
    if (std::abs(actual - expected) > tolerance) {
        throw std::runtime_error("Numerical test failed");
    }
}

void test_known_quantiles() {
    check_near(standard_normal_quantile(0.001), -3.090232306, 1e-8);
    check_near(standard_normal_quantile(0.025), -1.959963985, 1e-8);
    check_near(standard_normal_quantile(0.5), 0.0, 1e-10);
    check_near(standard_normal_quantile(0.975), 1.959963985, 1e-8);
    check_near(standard_normal_quantile(0.999), 3.090232306, 1e-8);
}

void test_symmetry() {
    for (double p : {0.01, 0.1, 0.25, 0.4}) {
        double left = standard_normal_quantile(p);
        double right = standard_normal_quantile(1.0 - p);

        check_near(left, -right, 1e-10);
    }
}

void test_invalid_inputs() {
    double invalid_values[] = {
        0.0,
        1.0,
        -0.5,
        1.5,
        std::numeric_limits<double>::quiet_NaN(),
        std::numeric_limits<double>::infinity()
    };

    for (double p : invalid_values) {
        bool threw = false;

        try {
            standard_normal_quantile(p);
        }
        catch (const std::invalid_argument&) {
            threw = true;
        }

        if (!threw) {
            throw std::runtime_error("Invalid input was not rejected");
        }
    }
}

int main() {
    test_known_quantiles();
    test_symmetry();
    test_invalid_inputs();

    std::cout << "All statistics tests passed!\n";
}