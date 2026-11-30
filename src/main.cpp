#include <iostream>

#include <qse/random/random.hpp>
#include <qse/distributions/normal.hpp>

int main() {
    qse::random::RandomEngine rng(42);

    qse::distributions::NormalDistribution dist(5.0, 0.0);

    for (int i = 0; i < 10; i++) {
        std::cout << dist.sample(rng) << '\n';
    }
}