
#include <qse/pricing/european_option_pricer.hpp>
#include <qse/pricing/option_type.hpp>
#include <qse/random/random.hpp>

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

using namespace qse::pricing;

// Standard normal CDF.
double normal_cdf(double x) {
    return 0.5 * (1.0 + std::erf(x / std::sqrt(2.0)));
}

// Independent Black-Scholes reference price.
double black_scholes_price(
    double S0,
    double K,
    double r,
    double sigma,
    double T,
    OptionType type
) {
    // Deterministic case when volatility is zero.
    if (sigma == 0.0) {
        double terminal_price = S0 * std::exp(r * T);

        double payoff;
        if (type == OptionType::Call) {
            payoff = std::max(terminal_price - K, 0.0);
        } else {
            payoff = std::max(K - terminal_price, 0.0);
        }

        return std::exp(-r * T) * payoff;
    }

    double sqrt_T = std::sqrt(T);

    double d1 = (
        std::log(S0 / K) +
        (r + 0.5 * sigma * sigma) * T
    ) / (sigma * sqrt_T);

    double d2 = d1 - sigma * sqrt_T;

    if (type == OptionType::Call) {
        return S0 * normal_cdf(d1)
             - K * std::exp(-r * T) * normal_cdf(d2);
    }

    return K * std::exp(-r * T) * normal_cdf(-d2)
         - S0 * normal_cdf(-d1);
}

void test_call_price() {
    const double S0 = 100.0;
    const double K = 100.0;
    const double r = 0.05;
    const double sigma = 0.2;
    const double T = 1.0;

    EuropeanOptionPricer pricer(
        S0, K, r, sigma, T, 252, OptionType::Call
    );

    qse::random::RandomEngine rng(42);

    auto result = pricer.price(30000, rng, 0.99);

    double expected = black_scholes_price(
        S0, K, r, sigma, T, OptionType::Call
    );

    std::cout << "\nEuropean Call Test\n";
    std::cout << "Monte Carlo price: " << result.price << '\n';
    std::cout << "Black-Scholes price: " << expected << '\n';
    std::cout << "Standard error: " << result.standard_error << '\n';
    std::cout << "Confidence interval: ["
              << result.ci_lower << ", "
              << result.ci_upper << "]\n";

    assert(result.price > 0.0);
    assert(result.variance >= 0.0);
    assert(result.standard_error >= 0.0);

    // Analytical price should lie inside the 99% CI.
    assert(expected >= result.ci_lower);
    assert(expected <= result.ci_upper);
}

void test_put_price() {
    const double S0 = 100.0;
    const double K = 100.0;
    const double r = 0.05;
    const double sigma = 0.2;
    const double T = 1.0;

    EuropeanOptionPricer pricer(
        S0, K, r, sigma, T, 252, OptionType::Put
    );

    qse::random::RandomEngine rng(123);

    auto result = pricer.price(30000, rng, 0.99);

    double expected = black_scholes_price(
        S0, K, r, sigma, T, OptionType::Put
    );

    std::cout << "\nEuropean Put Test\n";
    std::cout << "Monte Carlo price: " << result.price << '\n';
    std::cout << "Black-Scholes price: " << expected << '\n';
    std::cout << "Standard error: " << result.standard_error << '\n';
    std::cout << "Confidence interval: ["
              << result.ci_lower << ", "
              << result.ci_upper << "]\n";

    assert(result.price > 0.0);
    assert(result.variance >= 0.0);
    assert(result.standard_error >= 0.0);

    assert(expected >= result.ci_lower);
    assert(expected <= result.ci_upper);
}

void test_zero_volatility() {
    EuropeanOptionPricer pricer(
        100.0, 90.0, 0.05, 0.0, 1.0, 100,
        OptionType::Call
    );

    qse::random::RandomEngine rng(42);

    auto result = pricer.price(1000, rng);

    double expected = black_scholes_price(
        100.0, 90.0, 0.05, 0.0, 1.0, OptionType::Call
    );

    assert(std::abs(result.price - expected) < 1e-10);
    assert(result.variance < 1e-20);
}

void test_reproducibility() {
    EuropeanOptionPricer pricer(
        100.0, 100.0, 0.05, 0.2, 1.0, 252,
        OptionType::Call
    );

    qse::random::RandomEngine rng1(42);
    qse::random::RandomEngine rng2(42);

    auto result1 = pricer.price(10000, rng1);
    auto result2 = pricer.price(10000, rng2);

    assert(result1.price == result2.price);
    assert(result1.variance == result2.variance);
}

void test_invalid_constructor_parameters() {
    bool thrown = false;

    try {
        EuropeanOptionPricer pricer(
            -100.0, 100.0, 0.05, 0.2, 1.0, 252,
            OptionType::Call
        );
    } catch (const std::invalid_argument&) {
        thrown = true;
    }

    assert(thrown);

    thrown = false;

    try {
        EuropeanOptionPricer pricer(
            100.0, 100.0, 0.05, -0.2, 1.0, 252,
            OptionType::Call
        );
    } catch (const std::invalid_argument&) {
        thrown = true;
    }

    assert(thrown);

    thrown = false;

    try {
        EuropeanOptionPricer pricer(
            100.0, 100.0, 0.05, 0.2, 1.0, 0,
            OptionType::Call
        );
    } catch (const std::invalid_argument&) {
        thrown = true;
    }

    assert(thrown);

    thrown = false;

    try {
        EuropeanOptionPricer pricer(
            100.0, 100.0, 0.05, 0.2, 1.0, 252,
            static_cast<OptionType>(99)
        );
    } catch (const std::invalid_argument&) {
        thrown = true;
    }

    assert(thrown);
}

void test_invalid_price_arguments() {
    EuropeanOptionPricer pricer(
        100.0, 100.0, 0.05, 0.2, 1.0, 252,
        OptionType::Call
    );

    qse::random::RandomEngine rng(42);

    bool thrown = false;

    try {
        pricer.price(1, rng);
    } catch (const std::invalid_argument&) {
        thrown = true;
    }

    assert(thrown);

    thrown = false;

    try {
        pricer.price(1000, rng, 1.0);
    } catch (const std::invalid_argument&) {
        thrown = true;
    }

    assert(thrown);

    thrown = false;

    try {
        pricer.price(1000, rng, 0.0);
    } catch (const std::invalid_argument&) {
        thrown = true;
    }

    assert(thrown);
}

int main() {
    test_call_price();
    test_put_price();
    test_zero_volatility();
    test_reproducibility();
    test_invalid_constructor_parameters();
    test_invalid_price_arguments();

    std::cout << "\nAll European option pricing tests passed!\n";

    return 0;
}
