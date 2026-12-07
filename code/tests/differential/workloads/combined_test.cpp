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
class Combined : public ::testing::Test
{
};
TYPED_TEST_SUITE(Combined, DifferentialImplementations, ImplementationNames);

TYPED_TEST(Combined, TenantsSharingEveryPrefixUnderChurn)
{
    const std::uint8_t mySharedPrefixProbabilityInPercentage = 100;
    const generator::OperationMix myOperationMix{
        .theLookupWeight = 2,
        .theAddTenantWeight = 1,
        .theRemoveTenantWeight = 1,
    };
    const std::uint32_t myNumberOfOperations = 5000;
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.theOperationParameters.theNumberOfOperations = myNumberOfOperations;
    myParameters.thePrefixParameters.theSharedPrefixProbabilityInPercentage =
        mySharedPrefixProbabilityInPercentage;
    myParameters.theOperationParameters.theOperationMix = myOperationMix;

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

TYPED_TEST(Combined, RemovedSharedPrefixesAreLookedUp)
{
    const std::uint8_t mySharedPrefixProbabilityInPercentage = 100;
    const generator::LookupTargetMix myLookupTargetMix{
        .theInstalledPrefixWeight = 0,
        .theRandomAddressWeight = 0,
        .theRemovedPrefixWeight = 1,
    };
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.thePrefixParameters.theSharedPrefixProbabilityInPercentage =
        mySharedPrefixProbabilityInPercentage;
    myParameters.theLookupParameters.theLookupTargetMix = myLookupTargetMix;

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

TYPED_TEST(Combined, RemovedTenantsAreLookedUp)
{
    const generator::OperationMix myOperationMix{
        .theLookupWeight = 2,
        .theAddTenantWeight = 1,
        .theRemoveTenantWeight = 1,
    };
    const generator::LookupTargetMix myLookupTargetMix{
        .theInstalledPrefixWeight = 0,
        .theRandomAddressWeight = 0,
        .theRemovedPrefixWeight = 1,
    };
    const std::uint32_t myNumberOfOperations = 5000;
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.theOperationParameters.theNumberOfOperations = myNumberOfOperations;
    myParameters.theOperationParameters.theOperationMix = myOperationMix;
    myParameters.theLookupParameters.theLookupTargetMix = myLookupTargetMix;

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

} // namespace mtlpm::tests::differential
