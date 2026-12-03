#pragma once

#include "core/address_bits.hpp"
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
    std::vector<AddressRange> theAddressRanges;
    std::array<std::uint32_t, std::size_t{ADDRESS_BITS} + 1> theLengthWeights;
    std::vector<Prefix> theDefaultPrefixes;
    std::uint8_t theSharedPrefixProbabilityInPercentage;
};
static_assert(std::is_aggregate<PrefixParameters>());

struct RouteParameters
{
    std::uint16_t theNextHopsPerTenant;
    std::uint16_t theHotRoutesInPerMille;
};
static_assert(std::is_aggregate<RouteParameters>());

struct LookupParameters
{
    std::uint8_t theLookupsToHotRoutesInPercentage;
    std::uint8_t theRandomAddressLookupProbabilityInPercentage;
};
static_assert(std::is_aggregate<LookupParameters>());

struct OperationMix
{
    std::uint32_t theLookupWeight;
    std::uint32_t theUpdateWeight;
    std::uint32_t theRemoveWeight;
    std::uint32_t theAddTenantWeight;
    std::uint32_t theRemoveTenantWeight;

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
