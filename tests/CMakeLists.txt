add_executable(test_statistics
    test_statistics.cpp
)

target_link_libraries(test_statistics PRIVATE qse_core)

add_test(
    NAME statistics_tests
    COMMAND test_statistics
)

add_executable(test_monte_carlo 
    test_monte_carlo.cpp
)

target_link_libraries(test_monte_carlo PRIVATE qse_core)

add_test(
    NAME monte_carlo_tests
    COMMAND test_monte_carlo
)

add_executable(test_integration test_integration.cpp)
target_link_libraries(test_integration PRIVATE qse_core)
add_test(NAME integration_tests COMMAND test_integration)

add_executable(test_variance_reduction test_variance_reduction.cpp)
target_link_libraries(test_variance_reduction PRIVATE qse_core)
add_test(NAME variance_reduction_tests COMMAND test_variance_reduction)

add_executable(test_control_variates test_control_variates.cpp)
target_link_libraries(test_control_variates PRIVATE qse_core)
add_test(NAME control_variates_tests COMMAND test_control_variates)