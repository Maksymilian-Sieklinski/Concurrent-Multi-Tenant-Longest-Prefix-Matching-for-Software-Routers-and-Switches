#pragma once
#include "core/address_bits.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include <array>
#include <cstddef>
#include <cstdint>

namespace mtlpm::tests::differential
{

inline auto baseParameters() -> generator::WorkloadParameters
{
    std::array<std::uint32_t, std::size_t{ADDRESS_BITS} + 1> myLengthWeights{};
    myLengthWeights.fill(1);

    const generator::WorkloadParameters myParameters{
        .theTenantParameters =
            {
                .theCapacity = 64,
                .theInitialCount = 32,
                .theSizeClasses =
                    {
                        {.theWeight = 3, .theNumberOfRoutes = 10},
                        {.theWeight = 1, .theNumberOfRoutes = 100},
                    },
            },
        .thePrefixParameters =
            {
                .theLengthWeights = myLengthWeights,
                .theSharedPrefixProbabilityInPercentage = 50,
            },
        .theRouteParameters = {.theNextHopsPerTenant = 10, .theHotRoutesInPerMille = 100},
        .theLookupParameters =
            {
                .theHotInstalledPrefixLookupsInPercentage = 50,
                .theLookupTargetMix =
                    {
                        .theInstalledPrefixWeight = 60,
                        .theRandomAddressWeight = 20,
                        .theRemovedPrefixWeight = 20,
                    },
            },
        .theOperationParameters =
            {
                .theNumberOfOperations = 20000,
                .theNewPrefixInsertionProbabilityInPercentage = 50,
                .theOperationMix =
                    {
                        .theLookupWeight = 60,
                        .theUpdateWeight = 15,
                        .theRemoveWeight = 15,
                        .theAddTenantWeight = 5,
                        .theRemoveTenantWeight = 5,
                    },
            },
    };
    return myParameters;
}

} // namespace mtlpm::tests::differential
