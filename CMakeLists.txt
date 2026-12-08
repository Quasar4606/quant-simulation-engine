cmake_minimum_required(VERSION 3.20)

project(QuantSimulationEngine
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(qse_core STATIC
    src/random/random.cpp
    src/distributions/bernoulli.cpp
    src/distributions/uniform.cpp
    src/distributions/normal.cpp
    src/statistics/normal_quantile.cpp
    src/stochastic/brownian_motion.cpp
    src/stochastic/geometric_brownian_motion.cpp
    src/pricing/european_option_pricer.cpp
)

target_include_directories(qse_core
    PUBLIC include
)

target_compile_options(qse_core PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

#Examples
add_executable(probability_estimation examples/probability_estimation.cpp)
target_link_libraries(probability_estimation PRIVATE qse_core)

add_executable(basic_monte_carlo examples/basic_monte_carlo.cpp)
target_link_libraries(basic_monte_carlo PRIVATE qse_core)

add_executable(numerical_integration examples/numerical_integration.cpp)
target_link_libraries(numerical_integration PRIVATE qse_core)

add_executable(antithetic_variates examples/antithetic_variates.cpp)
target_link_libraries(antithetic_variates PRIVATE qse_core)

add_executable(control_variates examples/control_variates.cpp)
target_link_libraries(control_variates PRIVATE qse_core)

add_executable(brownian_motion examples/brownian_motion.cpp)
target_link_libraries(brownian_motion PRIVATE qse_core)

add_executable(geometric_brownian_motion examples/geometric_brownian_motion.cpp)
target_link_libraries(geometric_brownian_motion PRIVATE qse_core)

add_executable(option_pricing examples/option_pricing.cpp)
target_link_libraries(option_pricing PRIVATE qse_core)

option(BUILD_BENCHMARKS "Build performance benchmarks" OFF)

if(BUILD_BENCHMARKS)
    add_executable(benchmark_monte_carlo
        benchmarks/benchmark_monte_carlo.cpp
    )
    target_link_libraries(benchmark_monte_carlo PRIVATE qse_core)
    
    add_executable(benchmark_variance_reduction
        benchmarks/benchmark_variance_reduction.cpp
    )
    target_link_libraries(benchmark_variance_reduction PRIVATE qse_core)

    add_executable(benchmark_control_variates
        benchmarks/benchmark_control_variates.cpp
    )
    target_link_libraries(benchmark_control_variates PRIVATE qse_core)

    add_executable(benchmark_option_pricing
        benchmarks/benchmark_option_pricing.cpp
    )
    target_link_libraries(benchmark_option_pricing PRIVATE qse_core)
endif()

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()