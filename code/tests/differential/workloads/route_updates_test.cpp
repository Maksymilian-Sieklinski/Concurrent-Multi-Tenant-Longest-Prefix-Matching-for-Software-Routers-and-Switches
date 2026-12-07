#include "core/shared_types.hpp"
#include "tests/differential/base_parameters.hpp"
#include "tests/differential/expect_no_mismatch.hpp"
#include "tests/implementations.hpp"
#include <array>
#include <cstdint>
#include <gtest/gtest.h>

namespace mtlpm::tests::differential
{

template <typename Table>
class RouteUpdates : public ::testing::Test
{
};
TYPED_TEST_SUITE(RouteUpdates, DifferentialImplementations, ImplementationNames);

TYPED_TEST(RouteUpdates, UpdatesOverwriteExistingPrefixes)
{
    const std::uint8_t myNewPrefixInsertionProbabilityInPercentage = 0;
    const generator::OperationMix myOperationMix{
        .theLookupWeight = 1,
        .theUpdateWeight = 1,
    };
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.theOperationParameters.theNewPrefixInsertionProbabilityInPercentage =
        myNewPrefixInsertionProbabilityInPercentage;
    myParameters.theOperationParameters.theOperationMix = myOperationMix;

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

TYPED_TEST(RouteUpdates, UpdatesInsertNewPrefixes)
{
    const std::uint8_t myNewPrefixInsertionProbabilityInPercentage = 100;
    const generator::OperationMix myOperationMix{
        .theLookupWeight = 1,
        .theUpdateWeight = 1,
    };
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.theOperationParameters.theNewPrefixInsertionProbabilityInPercentage =
        myNewPrefixInsertionProbabilityInPercentage;
    myParameters.theOperationParameters.theOperationMix = myOperationMix;

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

} // namespace mtlpm::tests::differential
