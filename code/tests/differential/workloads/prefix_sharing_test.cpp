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
class PrefixSharing : public ::testing::Test
{
};
TYPED_TEST_SUITE(PrefixSharing, DifferentialImplementations, ImplementationNames);

TYPED_TEST(PrefixSharing, TenantsShareNoPrefixes)
{
    const std::uint8_t mySharedPrefixProbabilityInPercentage = 0;
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.thePrefixParameters.theSharedPrefixProbabilityInPercentage =
        mySharedPrefixProbabilityInPercentage;

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

TYPED_TEST(PrefixSharing, TenantsShareEveryPrefix)
{
    const std::uint8_t mySharedPrefixProbabilityInPercentage = 100;
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.thePrefixParameters.theSharedPrefixProbabilityInPercentage =
        mySharedPrefixProbabilityInPercentage;

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

} // namespace mtlpm::tests::differential
