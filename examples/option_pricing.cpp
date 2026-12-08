#include <qse/random/random.hpp>
#include <qse/pricing/european_option_pricer.hpp>

#include <iostream>
#include <cstddef>

int main() {
    constexpr double S0 = 100.0;
    constexpr double K = 100.0;
    constexpr double r = 0.05;
    constexpr double sigma = 0.20;
    constexpr double T = 1.0;

    constexpr std::size_t steps = 252;
    constexpr std::size_t trials = 100'000;

    qse::random::RandomEngine rng_call(42);
    qse::random::RandomEngine rng_put(42);

    qse::pricing::EuropeanOptionPricer call_pricer(
        S0, K, r, sigma, T, steps,
        qse::pricing::OptionType::Call
    );

    qse::pricing::EuropeanOptionPricer put_pricer(
        S0, K, r, sigma, T, steps,
        qse::pricing::OptionType::Put
    );

    auto call_result = call_pricer.price(trials, rng_call);
    auto put_result = put_pricer.price(trials, rng_put);

    std::cout << "European Option Pricing\n";
    std::cout << "-----------------------\n";

    std::cout << "Initial price: " << S0 << '\n';
    std::cout << "Strike: " << K << '\n';
    std::cout << "Risk-free rate: " << r << '\n';
    std::cout << "Volatility: " << sigma << '\n';
    std::cout << "Maturity: " << T << "\n\n";

    std::cout << "European Call\n";
    std::cout << "Monte Carlo price: " << call_result.price << '\n';
    std::cout << "Standard error: " << call_result.standard_error << '\n';
    std::cout << "95% CI: ["
              << call_result.ci_lower << ", "
              << call_result.ci_upper << "]\n\n";

    std::cout << "European Put\n";
    std::cout << "Monte Carlo price: " << put_result.price << '\n';
    std::cout << "Standard error: " << put_result.standard_error << '\n';
    std::cout << "95% CI: ["
              << put_result.ci_lower << ", "
              << put_result.ci_upper << "]\n";
}
