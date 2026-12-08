
# Quantitative Simulation & Risk Engine (QSE)

A modular C++23 library for Monte Carlo simulation, numerical integration, variance reduction, stochastic process simulation, and European option pricing.

The project focuses on building reusable quantitative simulation components while exploring modern C++, numerical methods, probability, and quantitative finance.

---

## Features

### 1. Random Number Generation
- Reproducible random number generation using `std::mt19937_64`.
- Explicit seed management.
- Separation of random number generation from probability distributions.

### 2. Probability Distributions
- Bernoulli distribution
- Uniform distribution
- Normal distribution

### 3. Monte Carlo Simulation
- Generic simulation framework supporting user-defined experiments.
- Online calculation of mean and sample variance using Welford's algorithm.
- Standard deviation and standard error estimation.
- Confidence intervals using the normal approximation.

### 4. Numerical Integration
- Monte Carlo estimation of definite integrals.
- Support for arbitrary user-defined integrands.
- Estimation of variance, standard error, and confidence intervals.

### 5. Variance Reduction
- **Antithetic variates:** Uses negatively correlated samples to reduce estimator variance.
- **Control variates:** Uses correlated variables with known expectations to improve estimation accuracy.

### 6. Stochastic Processes
- Brownian motion simulation.
- Geometric Brownian motion (GBM).
- Exact GBM transitions over discrete time intervals.

### 7. European Option Pricing
- Monte Carlo pricing of European call and put options.
- Risk-neutral GBM simulation.
- Discounted expected payoff estimation.
- Standard error and confidence interval reporting.

---

## Project Structure

```text
quant-simulation-engine/
│
├── include/
│   └── qse/
│       ├── distributions/
│       │   ├── bernoulli.hpp
│       │   ├── normal.hpp
│       │   └── uniform.hpp
│       │
│       ├── integration/
│       │   ├── integration_result.hpp
│       │   └── monte_carlo_integrator.hpp
│       │
│       ├── pricing/
│       │   ├── european_option_pricer.hpp
│       │   ├── option_result.hpp
│       │   └── option_type.hpp
│       │
│       ├── random/
│       │   └── random.hpp
│       │
│       ├── simulation/
│       │   ├── monte_carlo.hpp
│       │   └── simulation_result.hpp
│       │
│       ├── statistics/
│       │   └── normal_quantile.hpp
│       │
│       ├── stochastic/
│       │   ├── brownian_motion.hpp
│       │   └── geometric_brownian_motion.hpp
│       │
│       └── variance_reduction/
│           ├── antithetic.hpp
│           └── control_variates.hpp
│
├── src/
│   ├── distributions/
│   │   ├── bernoulli.cpp
│   │   ├── normal.cpp
│   │   └── uniform.cpp
│   │
│   ├── pricing/
│   │   └── european_option_pricer.cpp
│   │
│   ├── random/
│   │   └── random.cpp
│   │
│   ├── statistics/
│   │   └── normal_quantile.cpp
│   │
│   └── stochastic/
│       ├── brownian_motion.cpp
│       └── geometric_brownian_motion.cpp
│
├── tests/
│   ├── CMakeLists.txt
│   ├── test_brownian_motion.cpp
│   ├── test_control_variates.cpp
│   ├── test_distribution.cpp
│   ├── test_european_option_pricer.cpp
│   ├── test_geometric_brownian_motion.cpp
│   ├── test_integration.cpp
│   ├── test_monte_carlo.cpp
│   ├── test_random.cpp
│   ├── test_statistics.cpp
│   └── test_variance_reduction.cpp
│
├── benchmarks/
│   ├── benchmark_control_variates.cpp
│   ├── benchmark_monte_carlo.cpp
│   ├── benchmark_option_pricing.cpp
│   └── benchmark_variance_reduction.cpp
│
├── examples/
│   ├── antithetic_variates.cpp
│   ├── basic_monte_carlo.cpp
│   ├── brownian_motion.cpp
│   ├── control_variates.cpp
│   ├── geometric_brownian_motion.cpp
│   ├── numerical_integration.cpp
│   ├── option_pricing.cpp
│   └── probability_estimation.cpp
│
├── CMakeLists.txt
├── .gitignore
└── README.md
```

---

## Getting Started

### Requirements

- C++23-compatible compiler
- CMake 3.20 or newer
- Ninja build system (optional)

### Clone the Repository

```bash
git clone https://github.com/Quasar4606/quant-simulation-engine.git
cd quant-simulation-engine
```

### Build the Project

Configure a Debug build:

```bash
cmake -S . -B build-debug -G Ninja \
    -DCMAKE_BUILD_TYPE=Debug \
    -DBUILD_BENCHMARKS=OFF
```

Compile:

```bash
cmake --build build-debug
```

### Run Tests

```bash
ctest --test-dir build-debug --output-on-failure
```

The project currently contains 10 test executables covering random number generation, distributions, simulation, statistics, integration, variance reduction, stochastic processes, and option pricing.

All 10 tests passed in the Debug configuration.

---

## Examples

The `examples/` directory contains standalone programs demonstrating the library's functionality.

| Example | Description |
|---|---|
| `basic_monte_carlo` | Demonstrates generic Monte Carlo simulation |
| `probability_estimation` | Estimates probabilities using Monte Carlo simulation |
| `numerical_integration` | Estimates definite integrals |
| `antithetic_variates` | Demonstrates antithetic variance reduction |
| `control_variates` | Demonstrates control variates |
| `brownian_motion` | Simulates Brownian motion paths |
| `geometric_brownian_motion` | Simulates GBM paths |
| `option_pricing` | Prices European call and put options |

Run an example:

```bash
./build-debug/basic_monte_carlo
```

For example, the numerical integration example estimates

$$
\int_0^1 x^2\,dx = \frac{1}{3}
$$

using Monte Carlo sampling.

---

## Mathematical Foundations

### 1. Monte Carlo Estimation

For independent samples $X_1,\ldots,X_N$, an expectation is estimated using

$$
\hat{\mu} = \frac{1}{N}\sum_{i=1}^{N}X_i
$$

The sample variance is

$$
s^2 = \frac{1}{N-1}\sum_{i=1}^{N}(X_i-\hat{\mu})^2
$$

The standard error is

$$
SE(\hat{\mu}) = \frac{s}{\sqrt{N}}
$$

A normal-approximation confidence interval is

$$
\hat{\mu} \pm z_{\alpha/2}\frac{s}{\sqrt{N}}
$$

### 2. Numerical Integration

For a function $f$ over $[a,b]$,

$$
\int_a^b f(x)\,dx
= (b-a)\mathbb{E}[f(U)]
$$

where

$$
U \sim \mathcal{U}(a,b)
$$

The integral is estimated by sampling uniformly over the integration interval and averaging the function evaluations.

### 3. Antithetic Variates

For a uniform random variable

$$
U \sim \mathcal{U}(0,1)
$$

antithetic sampling uses the pair

$$
U,\quad 1-U
$$

The paired observation is

$$
Y = \frac{f(U)+f(1-U)}{2}
$$

This can reduce estimator variance by exploiting negative correlation between paired observations.

For the example $f(U)=U^2$, the theoretical equal-cost estimator variance reduction is

$$
\frac{\operatorname{Var}(\hat{\mu}_{\text{standard}})}
{\operatorname{Var}(\hat{\mu}_{\text{antithetic}})}
= 8
$$

corresponding to an 87.5% variance reduction.

### 4. Control Variates

Given a target variable $X$ and a correlated variable $Y$ with known expectation $\mathbb{E}[Y]$, an adjusted estimator is

$$
X_{\mathrm{CV}}
= X-\beta(Y-\mathbb{E}[Y])
$$

The optimal coefficient is

$$
\beta^*
= \frac{\operatorname{Cov}(X,Y)}
{\operatorname{Var}(Y)}
$$

The implementation estimates the coefficient using an independent pilot sample before running the main simulation.

### 5. Brownian Motion

A discretized Brownian motion is simulated using

$$
W_{t+\Delta t}
= W_t+\sqrt{\Delta t}Z
$$

where

$$
Z \sim \mathcal{N}(0,1)
$$

### 6. Geometric Brownian Motion

The GBM process follows

$$
dS_t = \mu S_t\,dt+\sigma S_t\,dW_t
$$

Its exact transition over a discrete time interval is

$$
S_{t+\Delta t}
=
S_t\exp\left[
\left(\mu-\frac{\sigma^2}{2}\right)\Delta t
+\sigma\sqrt{\Delta t}Z
\right]
$$

where $Z\sim\mathcal{N}(0,1)$.

### 7. European Option Pricing

Under the risk-neutral measure, the price of a European option is

$$
V_0 = e^{-rT}\mathbb{E}^{\mathbb{Q}}
[\operatorname{Payoff}(S_T)]
$$

For a call option,

$$
C_T = \max(S_T-K,0)
$$

For a put option,

$$
P_T = \max(K-S_T,0)
$$

where $S_T$ is the underlying asset price at maturity and $K$ is the strike price.

The engine estimates the discounted expected payoff using Monte Carlo simulation.

---

## Benchmarks

Benchmarks were run using a Release build. Reported timings are median execution times across repeated runs.

### 1. Monte Carlo Throughput

The benchmark estimates

$$
\mathbb{E}[U^2] = \frac{1}{3},
\qquad U\sim\mathcal{U}(0,1)
$$

| Trials | Median Time | Throughput |
|---:|---:|---:|
| 10,000 | 0.096 ms | 103.67 M/s |
| 100,000 | 1.191 ms | 83.93 M/s |
| 1,000,000 | 9.187 ms | 108.85 M/s |
| 5,000,000 | 34.201 ms | 146.20 M/s |

### 2. Antithetic Variance Reduction

The standard Monte Carlo estimator and antithetic estimator were compared at equal total function-evaluation budgets.

| Number of Pairs | Variance Reduction |
|---:|---:|
| 10,000 | 8.03x |
| 100,000 | 8.00x |
| 1,000,000 | 8.00x |
| 5,000,000 | 8.00x |

For the test function $f(U)=U^2$, the theoretical equal-cost variance reduction is 8x, corresponding to an 87.5% reduction.

### 3. Control Variates

The benchmark estimates

$$
\mathbb{E}[e^U] = e-1,
\qquad U\sim\mathcal{U}(0,1)
$$

using $U$ as a control variable with known expectation

$$
\mathbb{E}[U] = \frac{1}{2}
$$

10% of the total simulation budget is used for pilot estimation of the control coefficient.

| Total Budget | Variance Reduction |
|---:|---:|
| 10,000 | 55.43x |
| 100,000 | 55.19x |
| 1,000,000 | 55.30x |
| 5,000,000 | 55.29x |

The reported variance reduction compares the main-sample estimator variance conditional on the pilot-estimated coefficient. It does not include variability in the pilot coefficient itself.

### 4. European Option Pricing

Monte Carlo prices were compared against Black–Scholes reference values using:

| Parameter | Value |
|---|---:|
| Initial asset price ($S_0$) | 100 |
| Strike price ($K$) | 100 |
| Risk-free rate ($r$) | 0.05 |
| Volatility ($\sigma$) | 0.20 |
| Time to maturity ($T$) | 1 year |
| Time steps | 252 |

Black–Scholes reference prices:

| Option | Reference Price |
|---|---:|
| European Call | 10.450583572 |
| European Put | 5.573526022 |

Monte Carlo estimates:

| Trials | Call Price | Put Price |
|---:|---:|---:|
| 10,000 | 10.436306 | 5.622324 |
| 100,000 | 10.451397 | 5.588104 |
| 1,000,000 | 10.453826 | 5.571259 |
| 5,000,000 | 10.450711 | 5.573580 |

The estimates approach the analytical Black–Scholes values as the number of simulation trials increases.

---

## Design Decisions

- **Modular architecture:** Separates random number generation, distributions, simulation, statistics, stochastic processes, and pricing.
- **Reusable components:** Simulation and variance-reduction methods support user-defined experiments.
- **Reproducibility:** Explicit random seeds allow simulations to be repeated.
- **Online statistics:** Welford's algorithm avoids storing every simulation observation when calculating running statistics.
- **CMake:** Provides a consistent build system and separates the core library from examples, tests, and benchmarks.
- **Testing:** Individual components are tested independently, with integration tests for more complex functionality.

---

## Limitations and Future Improvements

This project is an educational and experimental quantitative simulation library, not a production trading or risk-management system.

Potential future extensions include:

- Parallel Monte Carlo simulation.
- Additional variance-reduction techniques.
- More probability distributions.
- Additional stochastic models.
- More advanced derivative pricing methods.
- Performance optimizations and profiling.

---

## Technologies

- **Language:** C++23
- **Build System:** CMake
- **Build Generator:** Ninja
- **Random Number Generation:** C++ Standard Library
- **Testing:** CTest
- **Benchmarking:** Custom C++ benchmarks

---

## Author

Developed as a quantitative finance and modern C++ systems programming project.

GitHub: [Quasar4606](https://github.com/Quasar4606)
