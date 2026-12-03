#include "generator/routes/prefix_pools.hpp"
#include "core/prefix.hpp"
#include "generator/routes/tenant_attributes.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <random>
#include <ranges>

namespace mtlpm::generator
{

namespace
{
auto getPoolSize(std::uint32_t aLargestTenantSize, std::uint8_t aSharedPrefixPercentage)
    -> std::uint32_t
{
    constexpr std::size_t MIN_POOL_SIZE = 10;
    constexpr std::size_t MAX_PERCENTAGE = 100;
    const std::size_t myLargestTenantSize = aLargestTenantSize;
    const std::size_t myPercentage = aSharedPrefixPercentage;
    return static_cast<std::uint32_t>(
        std::max(((myLargestTenantSize * myPercentage) + MAX_PERCENTAGE - 1) / MAX_PERCENTAGE,
                 MIN_POOL_SIZE)); // rounded up
}

auto getRandomIndex(const std::vector<Prefix> &aPrefixPool, Engine &anEngine) -> std::size_t
{
    return std::uniform_int_distribution<std::size_t>{0, aPrefixPool.size() - 1}(anEngine);
}
} // namespace

PrefixPools::PrefixPools(const PrefixParameters &aPrefixParameters,
                         PrefixAddressCreator &aPrefixAddressCreator,
                         const TenantAttributes &aTenantAttributes, Engine &anEngine)
{
    const auto myNumberOfRanges = aPrefixParameters.theAddressRanges.size();
    thePrefixPools.resize(myNumberOfRanges);

    for (const auto myIndex : std::views::iota(std::size_t{0}, myNumberOfRanges))
    {
        const AddressRangeIndex myAddressRangeIndex{myIndex};
        const auto myLargestTenantSize = aTenantAttributes.getLargestSize(myAddressRangeIndex);
        const auto mySize = getPoolSize(myLargestTenantSize,
                                        aPrefixParameters.theSharedPrefixProbabilityInPercentage);
        thePrefixPools[myIndex] =
            aPrefixAddressCreator.getPrefixes(myAddressRangeIndex, mySize, anEngine);
    }
}

auto PrefixPools::getPrefixes(AddressRangeIndex anAddressRangeIndex, std::uint32_t aCount,
                              Engine &anEngine) const -> std::vector<Prefix>
{
    if (aCount == 0)
        return {};
    const auto &myPrefixPool = thePrefixPools[anAddressRangeIndex.value()];
    const auto myCount = std::min<std::size_t>(aCount, myPrefixPool.size());
    const auto myStart = getRandomIndex(myPrefixPool, anEngine);
    return std::views::iota(myStart, myStart + myCount) |
           std::views::transform([&](std::size_t anIndex) -> Prefix
                                 { return myPrefixPool[anIndex % myPrefixPool.size()]; }) |
           std::ranges::to<std::vector>();
}

auto PrefixPools::getPrefix(AddressRangeIndex anAddressRangeIndex, Engine &anEngine) const -> Prefix
{
    const auto &myPrefixPool = thePrefixPools[anAddressRangeIndex.value()];
    assert(!myPrefixPool.empty());
    return myPrefixPool[getRandomIndex(myPrefixPool, anEngine)];
}

} // namespace mtlpm::generator
