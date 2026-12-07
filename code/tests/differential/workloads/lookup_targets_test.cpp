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
class LookupTargets : public ::testing::Test
{
};
TYPED_TEST_SUITE(LookupTargets, DifferentialImplementations, ImplementationNames);

TYPED_TEST(LookupTargets, RemovedPrefixesAreLookedUp)
{
    const generator::LookupTargetMix myLookupTargetMix{
        .theInstalledPrefixWeight = 0,
        .theRandomAddressWeight = 0,
        .theRemovedPrefixWeight = 1,
    };
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.theLookupParameters.theLookupTargetMix = myLookupTargetMix;

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

TYPED_TEST(LookupTargets, RandomAddressesAreLookedUp)
{
    const generator::LookupTargetMix myLookupTargetMix{
        .theInstalledPrefixWeight = 0,
        .theRandomAddressWeight = 1,
        .theRemovedPrefixWeight = 0,
    };
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.theLookupParameters.theLookupTargetMix = myLookupTargetMix;

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

TYPED_TEST(LookupTargets, OnlyHotPrefixesAreLookedUp)
{
    const std::uint8_t myHotInstalledPrefixLookupsInPercentage = 100;
    const generator::LookupTargetMix myLookupTargetMix{
        .theInstalledPrefixWeight = 1,
        .theRandomAddressWeight = 0,
        .theRemovedPrefixWeight = 0,
    };
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.theLookupParameters.theHotInstalledPrefixLookupsInPercentage =
        myHotInstalledPrefixLookupsInPercentage;
    myParameters.theLookupParameters.theLookupTargetMix = myLookupTargetMix;

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

} // namespace mtlpm::tests::differential
