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
class TenantChurn : public ::testing::Test
{
};
TYPED_TEST_SUITE(TenantChurn, DifferentialImplementations, ImplementationNames);

TYPED_TEST(TenantChurn, TenantsChurnConstantly)
{
    const generator::OperationMix myOperationMix{
        .theLookupWeight = 2,
        .theAddTenantWeight = 1,
        .theRemoveTenantWeight = 1,
    };
    const std::uint32_t myNumberOfOperations = 5000;
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};
    auto myParameters = baseParameters();
    myParameters.theOperationParameters.theNumberOfOperations = myNumberOfOperations;
    myParameters.theOperationParameters.theOperationMix = myOperationMix;

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

} // namespace mtlpm::tests::differential
