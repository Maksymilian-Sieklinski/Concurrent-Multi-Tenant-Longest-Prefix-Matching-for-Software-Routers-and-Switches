#include "core/shared_types.hpp"
#include "tests/differential/base_parameters.hpp"
#include "tests/differential/expect_no_mismatch.hpp"
#include "tests/implementations.hpp"
#include <array>
#include <gtest/gtest.h>

namespace mtlpm::tests::differential
{

template <typename Table>
class MixedWorkload : public ::testing::Test
{
};
TYPED_TEST_SUITE(MixedWorkload, DifferentialImplementations, ImplementationNames);

TYPED_TEST(MixedWorkload, MatchesOracle)
{
    const auto myParameters = baseParameters();
    const std::array mySeeds{Seed{1}, Seed{2}, Seed{3}};

    expectNoMismatch<TypeParam>(myParameters, mySeeds);
}

} // namespace mtlpm::tests::differential
