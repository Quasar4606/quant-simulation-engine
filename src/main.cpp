#include <iostream>
#include <iomanip>
#include <qse/statistics/normal_quantile.hpp>

int main() {
    using qse::statistics::standard_normal_quantile;

    std::cout << std::setprecision(12);

    double probabilities[] = {
        0.001, 0.025, 0.5, 0.975, 0.999
    };

    for (double p : probabilities) {
        std::cout << p << " -> "
                  << standard_normal_quantile(p) << '\n';
    }
}