#pragma once
#include "core/shared_types.hpp"
#include "forwarding_tables/multi_tenant/multi_tenant_forwarding_table.hpp"
#include "generator/generator.hpp"
#include "generator/parameters/validated_workload_parameters.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include "tests/differential/differential.hpp"
#include "tests/implementations.hpp"
#include <format>
#include <gtest/gtest.h>
#include <span>

namespace mtlpm::tests::differential
{

template <multi_tenant::MultiTenantForwardingTable Table>
auto expectNoMismatch(const generator::WorkloadParameters &aWorkloadParameters,
                      std::span<const Seed> aSeeds) -> void
{
    const generator::Generator myGenerator{
        generator::ValidatedWorkloadParameters::validate(aWorkloadParameters)};
    for (const auto mySeed : aSeeds)
    {
        SCOPED_TRACE(std::format("seed {}", mySeed));
        const auto myMismatch =
            runDifferential<Oracle, Table>(myGenerator.generateWorkload(mySeed));
        EXPECT_FALSE(myMismatch.has_value()) << *myMismatch;
    }
}

} // namespace mtlpm::tests::differential
