#include <qse/random/random.hpp>
#include <qse/distributions/uniform.hpp>
#include <qse/distributions/normal.hpp>
#include <qse/distributions/bernoulli.hpp>

#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

int main() {
    constexpr std::size_t trials = 200'000;

    // Test 1: Uniform distribution bounds and mean
    {
        qse::random::RandomEngine rng(42);
        qse::distributions::UniformDistribution dist(-2.0, 4.0);

        double sum = 0.0;

        for (std::size_t i = 0; i < trials; ++i) {
            double x = dist.sample(rng);

            assert(x >= -2.0);
            assert(x < 4.0);

            sum += x;
        }

        double mean = sum / trials;

        assert(std::abs(mean - 1.0) < 0.02);
    }

    // Test 2: Normal distribution mean and variance
    {
        qse::random::RandomEngine rng(42);
        qse::distributions::NormalDistribution dist(3.0, 2.0);

        double sum = 0.0;
        double sum_squares = 0.0;

        for (std::size_t i = 0; i < trials; ++i) {
            double x = dist.sample(rng);

            sum += x;
            sum_squares += x * x;
        }

        double mean = sum / trials;
        double variance =
            (sum_squares - trials * mean * mean) / (trials - 1);

        assert(std::abs(mean - 3.0) < 0.03);
        assert(std::abs(variance - 4.0) < 0.08);
    }

    // Test 3: Bernoulli distribution probability
    {
        qse::random::RandomEngine rng(42);
        qse::distributions::BernoulliDistribution dist(0.3);

        std::size_t successes = 0;

        for (std::size_t i = 0; i < trials; ++i) {
            if (dist.sample(rng)) {
                ++successes;
            }
        }

        double probability =
            static_cast<double>(successes) / trials;

        assert(std::abs(probability - 0.3) < 0.01);
    }

    // Test 4: Invalid parameters
    {
        bool threw = false;

        try {
            qse::distributions::UniformDistribution dist(2.0, 1.0);
        } catch (const std::invalid_argument&) {
            threw = true;
        }

        assert(threw);

        threw = false;

        try {
            qse::distributions::NormalDistribution dist(0.0, -1.0);
        } catch (const std::invalid_argument&) {
            threw = true;
        }

        assert(threw);

        threw = false;

        try {
            qse::distributions::BernoulliDistribution dist(1.5);
        } catch (const std::invalid_argument&) {
            threw = true;
        }

        assert(threw);
    }

    // Test 5: Degenerate normal distribution
    {
        qse::random::RandomEngine rng(42);
        qse::distributions::NormalDistribution dist(5.0, 0.0);

        for (int i = 0; i < 100; ++i) {
            assert(dist.sample(rng) == 5.0);
        }
    }

    std::cout << "All distribution tests passed!\n";
}
