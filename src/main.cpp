#include <iostream>
#include <qse/random/random.hpp>

int main() {
    qse::random::RandomEngine rng(42);

    try {
        std::cout << rng.normal(0.0, -2.0) << '\n';
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Caught error: " << e.what() << '\n';
    }
}