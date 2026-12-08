#include <qse/pricing/european_option_pricer.hpp>
#include <qse/pricing/option_type.hpp>
#include <qse/random/random.hpp>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using Clock = std::chrono::steady_clock;

constexpr std::size_t repetitions = 7;
constexpr std::size_t warmup_trials = 10'000;

constexpr double initial_price = 100.0;
constexpr double strike = 100.0;
constexpr double risk_free_rate = 0.05;
constexpr double volatility = 0.20;
constexpr double maturity = 1.0;

constexpr std::size_t steps = 252;

const std::vector<std::size_t> trial_counts = {
    10'000,
    100'000,
    1'000'000,
    5'000'000
};

double median(std::vector<double> values) {
    std::sort(values.begin(), values.end());

    const std::size_t n = values.size();

    if (n % 2 == 0) {
        return (values[n / 2 - 1] + values[n / 2]) / 2.0;
    }

    return values[n / 2];
}

double normal_cdf(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

double black_scholes_price(qse::pricing::OptionType type) {
    const double d1 =
        (std::log(initial_price / strike) +
         (risk_free_rate + 0.5 * volatility * volatility) * maturity)
        / (volatility * std::sqrt(maturity));

    const double d2 =
        d1 - volatility * std::sqrt(maturity);

    const double discount =
        std::exp(-risk_free_rate * maturity);

    if (type == qse::pricing::OptionType::Call) {
        return initial_price * normal_cdf(d1)
             - strike * discount * normal_cdf(d2);
    }

    return strike * discount * normal_cdf(-d2)
         - initial_price * normal_cdf(-d1);
}

void benchmark(qse::pricing::OptionType type,
               const std::string& option_name) {

    using qse::pricing::EuropeanOptionPricer;
    using qse::random::RandomEngine;

    EuropeanOptionPricer pricer(
        initial_price,
        strike,
        risk_free_rate,
        volatility,
        maturity,
        steps,
        type
    );

    const double exact_price = black_scholes_price(type);

    // Warm-up.
    {
        RandomEngine rng(42);
        pricer.price(warmup_trials, rng);
    }

    std::cout << "\n" << option_name << " Option Pricing\n";
    std::cout << "Black-Scholes price: "
              << exact_price << "\n\n";

    std::cout
        << std::left
        << std::setw(12) << "Trials"
        << std::right
        << std::setw(16) << "Median (ms)"
        << std::setw(19) << "Throughput(M/s)"
        << std::setw(16) << "MC Price"
        << std::setw(16) << "Abs Error"
        << std::setw(16) << "Std Error"
        << '\n';

    for (std::size_t trials : trial_counts) {
        std::vector<double> timings;

        double price_sum = 0.0;
        double standard_error_sum = 0.0;

        for (std::size_t rep = 0; rep < repetitions; ++rep) {
            RandomEngine rng(1000 + rep);

            const auto start = Clock::now();

            auto result = pricer.price(trials, rng);

            const auto end = Clock::now();

            const double elapsed_ms =
                std::chrono::duration<double, std::milli>(
                    end - start
                ).count();

            timings.push_back(elapsed_ms);

            price_sum += result.price;
            standard_error_sum += result.standard_error;
        }

        const double median_ms = median(timings);

        const double average_price =
            price_sum / repetitions;

        const double average_standard_error =
            standard_error_sum / repetitions;

        const double absolute_error =
            std::abs(average_price - exact_price);

        const double throughput =
            trials / (median_ms / 1000.0) / 1e6;

        std::cout
            << std::left
            << std::setw(12) << trials
            << std::right
            << std::setw(16) << median_ms
            << std::setw(19) << throughput
            << std::setw(16) << average_price
            << std::setw(16) << absolute_error
            << std::setw(16) << average_standard_error
            << '\n';
    }
}

int main() {
    std::cout << std::fixed << std::setprecision(9);

    std::cout << "European Option Pricing Benchmark\n";
    std::cout << "S0 = " << initial_price
              << ", K = " << strike
              << ", r = " << risk_free_rate
              << ", sigma = " << volatility
              << ", T = " << maturity
              << ", steps = " << steps << '\n';

    std::cout << "Repetitions: " << repetitions << '\n';

    benchmark(
        qse::pricing::OptionType::Call,
        "Call"
    );

    benchmark(
        qse::pricing::OptionType::Put,
        "Put"
    );

    return 0;
}
