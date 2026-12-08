#include <qse/random/random.hpp>

#include <cassert>
#include <cstdint>
#include <iostream>

int main() {
    // Test 1: Reproducibility
    {
        qse::random::RandomEngine rng1(42);
        qse::random::RandomEngine rng2(42);

        for (int i = 0; i < 1000; ++i) {
            assert(rng1.next() == rng2.next());
        }
    }

    // Test 2: Different seeds
    {
        qse::random::RandomEngine rng1(42);
        qse::random::RandomEngine rng2(123);

        bool different = false;

        for (int i = 0; i < 100; ++i) {
            if (rng1.next() != rng2.next()) {
                different = true;
                break;
            }
        }

        assert(different);
    }

    // Test 3: Engine advances
    {
        qse::random::RandomEngine rng(42);

        const auto first = rng.next();
        const auto second = rng.next();

        assert(first != second);
    }

    std::cout << "All random engine tests passed!\n";
}
