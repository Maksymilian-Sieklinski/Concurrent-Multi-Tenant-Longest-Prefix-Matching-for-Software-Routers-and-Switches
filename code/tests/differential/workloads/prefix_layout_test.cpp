#include "core/ipv4_notation.hpp"
#include "core/shared_types.hpp"
#include "tests/differential/base_parameters.hpp"
#include "tests/differential/expect_no_mismatch.hpp"
#include "tests/implementations.hpp"
#include <algorithm>
#include <array>
#include <gtest/gtest.h>
#include <ranges>

namespace mtlpm::tests::differential
{

template <typename Table>
class PrefixLayout : public ::testing::Test
{
};
TYPED_TEST_SUITE(PrefixLayout, DifferentialImplementations, ImplementationNames);

TYPED_TEST(PrefixLayout, PrefixesNestInOneNarrowRange)
{
    const auto myRoot = makePrefix(10, 0, 0, 0, 16);
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.thePrefixParameters.theAddressRanges = {{.theWeight = 1, .theRoot = myRoot}};
    std::ranges::fill(myParameters.thePrefixParameters.theLengthWeights |
                          std::views::take(myRoot.theLength()),
                      0);

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

TYPED_TEST(PrefixLayout, EveryTenantHasDefaultRoute)
{
    const auto myDefaultPrefix = makePrefix(0, 0, 0, 0, 0);
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.thePrefixParameters.theDefaultPrefixes = {myDefaultPrefix};

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

} // namespace mtlpm::tests::differential
