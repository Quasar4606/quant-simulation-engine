cmake_minimum_required(VERSION 3.20)

project(QuantSimulationEngine
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(qse_core STATIC
    src/math/math.cpp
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

add_executable(qse
    src/main.cpp
)

target_link_libraries(qse PRIVATE qse_core)

target_compile_options(qse PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_executable(probability_estimation examples/probability_estimation.cpp)
target_link_libraries(probability_estimation PRIVATE qse_core)

add_executable(control_variates examples/control_variates.cpp)
target_link_libraries(control_variates PRIVATE qse_core)

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()