include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE
    SYSTEM
)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

file(GLOB_RECURSE INTEGRATION_SOURCES CONFIGURE_DEPENDS "integration/*.cpp")
add_executable(integration_tests ${INTEGRATION_SOURCES})
target_link_libraries(integration_tests PRIVATE project_compilation_options forwarding_tables GTest::gtest_main)
gtest_discover_tests(integration_tests NO_PRETTY_TYPES TEST_PREFIX "Integration.")

file(GLOB_RECURSE DIFFERENTIAL_SOURCES CONFIGURE_DEPENDS "differential/*.cpp")
add_executable(differential_tests ${DIFFERENTIAL_SOURCES})
target_link_libraries(differential_tests PRIVATE project_compilation_options forwarding_tables generator GTest::gtest_main)
gtest_discover_tests(differential_tests NO_PRETTY_TYPES TEST_PREFIX "Differential.")
