#pragma once

#include "core/address_bits.hpp"
#include "core/ipv4_notation.hpp"
#include "core/prefix.hpp"
#include "generator/operations/operations.hpp"
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <variant>
#include <vector>

namespace mtlpm::generator
{

struct TenantSizeClass
{
    std::uint32_t theWeight;
    std::uint32_t theNumberOfRoutes;
};
static_assert(std::is_aggregate<TenantSizeClass>());

struct TenantParameters
{
    std::uint32_t theCapacity;
    std::uint32_t theInitialCount;
    std::vector<TenantSizeClass> theSizeClasses;
};
static_assert(std::is_aggregate<TenantParameters>());

struct AddressRange
{
    std::uint32_t theWeight;
    Prefix theRoot;
};
static_assert(std::is_aggregate<AddressRange>());

struct PrefixParameters
{
    std::vector<AddressRange> theAddressRanges{
        {.theWeight = 1, .theRoot = makePrefix(0, 0, 0, 0, 0)},
    };
    std::array<std::uint32_t, std::size_t{ADDRESS_BITS} + 1> theLengthWeights;
    std::vector<Prefix> theDefaultPrefixes{};
    std::uint8_t theSharedPrefixProbabilityInPercentage{0};
};
static_assert(std::is_aggregate<PrefixParameters>());

struct RouteParameters
{
    std::uint16_t theNextHopsPerTenant;
    std::uint16_t theHotRoutesInPerMille{0};
};
static_assert(std::is_aggregate<RouteParameters>());

struct LookupTargetMix
{
    std::uint32_t theInstalledPrefixWeight;
    std::uint32_t theRandomAddressWeight;
    std::uint32_t theRemovedPrefixWeight{0};

    [[nodiscard]] constexpr auto toWeightsArray() const noexcept
    {
        return std::bit_cast<
            std::array<std::uint32_t, sizeof(LookupTargetMix) / sizeof(std::uint32_t)>>(*this);
    }
};
static_assert(std::is_aggregate<LookupTargetMix>());

struct LookupParameters
{
    std::uint8_t theHotInstalledPrefixLookupsInPercentage{0};
    LookupTargetMix theLookupTargetMix;
};
static_assert(std::is_aggregate<LookupParameters>());

struct OperationMix
{
    std::uint32_t theLookupWeight{0};
    std::uint32_t theUpdateWeight{0};
    std::uint32_t theRemoveWeight{0};
    std::uint32_t theAddTenantWeight{0};
    std::uint32_t theRemoveTenantWeight{0};

    [[nodiscard]] constexpr auto toWeightsArray() const noexcept
        -> std::array<std::uint32_t, std::variant_size_v<Operation>>
    {
        return std::bit_cast<std::array<std::uint32_t, std::variant_size_v<Operation>>>(*this);
    }
};
// ensure that every operation has its field
static_assert(std::variant_size_v<Operation> == sizeof(OperationMix) / sizeof(std::uint32_t));
static_assert(std::is_aggregate<OperationMix>());

struct OperationParameters
{
    std::uint32_t theNumberOfOperations;
    std::uint8_t theNewPrefixInsertionProbabilityInPercentage;
    OperationMix theOperationMix;
};
static_assert(std::is_aggregate<OperationParameters>());

struct WorkloadParameters
{
    TenantParameters theTenantParameters;
    PrefixParameters thePrefixParameters;
    RouteParameters theRouteParameters;
    LookupParameters theLookupParameters;
    OperationParameters theOperationParameters;
};
static_assert(std::is_aggregate<WorkloadParameters>());

} // namespace mtlpm::generator
