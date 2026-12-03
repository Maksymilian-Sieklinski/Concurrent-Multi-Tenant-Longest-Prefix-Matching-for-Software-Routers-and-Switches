#pragma once
#include "generator/parameters/workload_parameters.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <format>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace mtlpm::generator
{

class ValidatedWorkloadParameters
{
  public:
    [[nodiscard]] static constexpr auto validate(WorkloadParameters aWorkloadParameters)
        -> ValidatedWorkloadParameters
    {
        validateTenantParameters(aWorkloadParameters.theTenantParameters,
                                 aWorkloadParameters.thePrefixParameters.theDefaultPrefixes.size());
        validatePrefixParameters(aWorkloadParameters.thePrefixParameters);
        validateRouteParameters(aWorkloadParameters.theRouteParameters);
        validateLookupParameters(aWorkloadParameters.theLookupParameters);
        validateOperationParameters(aWorkloadParameters.theOperationParameters);
        return ValidatedWorkloadParameters{std::move(aWorkloadParameters)};
    }

    [[nodiscard]] constexpr auto get() const noexcept -> const WorkloadParameters &
    {
        return theWorkloadParameters;
    }

  private:
    static constexpr std::uint32_t MAX_PERCENTAGE = 100;
    static constexpr std::uint32_t MAX_PER_MILLE = 1000;

    static constexpr void checkHasPositiveWeight(std::ranges::input_range auto &&aWeights,
                                                 std::string_view aFieldName)
    {
        if (std::ranges::none_of(aWeights,
                                 [](std::uint32_t aWeight) -> bool { return aWeight > 0; }))
            throw std::invalid_argument(
                std::format("{} must have at least one non-zero weight", aFieldName));
    }

    static constexpr void checkAtMost(std::uint32_t aValue, std::uint32_t aLimit,
                                      std::string_view aFieldName)
    {
        if (aValue > aLimit)
            throw std::invalid_argument(
                std::format("{} is {}, more than {}", aFieldName, aValue, aLimit));
    }

    explicit constexpr ValidatedWorkloadParameters(WorkloadParameters &&aWorkloadParameters)
        : theWorkloadParameters{std::move(aWorkloadParameters)}
    {
    }

    static constexpr void validateTenantParameters(const TenantParameters &aTenantParameters,
                                                   std::size_t aNumberOfDefaultPrefixes)
    {
        checkHasPositiveWeight(aTenantParameters.theSizeClasses |
                                   std::views::transform(&TenantSizeClass::theWeight),
                               "theSizeClasses");
        checkAtMost(aTenantParameters.theInitialCount, aTenantParameters.theCapacity,
                    "theInitialCount");

        const auto myTooSmallSizeClass = std::ranges::find_if(
            aTenantParameters.theSizeClasses, [&](const TenantSizeClass &aSizeClass) -> bool
            { return aSizeClass.theNumberOfRoutes < aNumberOfDefaultPrefixes; });
        if (myTooSmallSizeClass != aTenantParameters.theSizeClasses.end())
            throw std::invalid_argument(
                std::format("Size class of {} routes is smaller than the {} default prefixes",
                            myTooSmallSizeClass->theNumberOfRoutes, aNumberOfDefaultPrefixes));
    }

    static constexpr void validatePrefixParameters(const PrefixParameters &aPrefixParameters)
    {
        checkHasPositiveWeight(aPrefixParameters.theAddressRanges |
                                   std::views::transform(&AddressRange::theWeight),
                               "theAddressRanges");
        checkHasPositiveWeight(aPrefixParameters.theLengthWeights, "theLengthWeights");
        checkAtMost(aPrefixParameters.theSharedPrefixProbabilityInPercentage, MAX_PERCENTAGE,
                    "theSharedPrefixProbabilityInPercentage");
    }

    static constexpr void validateRouteParameters(const RouteParameters &aRouteParameters)
    {
        if (aRouteParameters.theNextHopsPerTenant == 0)
            throw std::invalid_argument("theNextHopsPerTenant must be at least 1");
        checkAtMost(aRouteParameters.theHotRoutesInPerMille, MAX_PER_MILLE,
                    "theHotRoutesInPerMille");
    }

    static constexpr void validateLookupParameters(const LookupParameters &aLookupParameters)
    {
        checkAtMost(aLookupParameters.theLookupsToHotRoutesInPercentage, MAX_PERCENTAGE,
                    "theLookupsToHotRoutesInPercentage");
        checkAtMost(aLookupParameters.theRandomAddressLookupProbabilityInPercentage, MAX_PERCENTAGE,
                    "theRandomAddressLookupProbabilityInPercentage");
    }

    static constexpr void
    validateOperationParameters(const OperationParameters &anOperationParameters)
    {
        const auto &myMix = anOperationParameters.theOperationMix;
        checkHasPositiveWeight(myMix.toWeightsArray(), "theOperationMix");
        checkAtMost(anOperationParameters.theNewPrefixInsertionProbabilityInPercentage,
                    MAX_PERCENTAGE, "theNewPrefixInsertionProbabilityInPercentage");
    }

    WorkloadParameters theWorkloadParameters;
};

} // namespace mtlpm::generator
