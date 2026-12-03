#include "generator/routes/tenant_attributes.hpp"
#include "utils/split_by_weights.hpp"
#include <algorithm>
#include <ranges>

namespace mtlpm::generator
{

namespace
{
auto getRangesInIncreasingSize(std::uint32_t aCount,
                               const std::vector<AddressRange> &anAddressRanges)
    -> std::vector<AddressRangeIndex>
{
    const auto myCounts = utils::splitByWeights(
        aCount, anAddressRanges | std::views::transform(&AddressRange::theWeight));
    std::vector<AddressRangeIndex> myRanges;
    myRanges.reserve(aCount);

    for (const auto [myIndex, myCount] : std::views::enumerate(myCounts))
        myRanges.insert(myRanges.end(), myCount,
                        AddressRangeIndex{static_cast<std::size_t>(myIndex)});

    std::ranges::sort(myRanges, std::ranges::greater{},
                      [&](AddressRangeIndex aRange) -> std::uint8_t
                      {
                          return anAddressRanges[aRange.value()].theRoot.theLength();
                      }); // bigger length of prefix, is smaller size
    return myRanges;
}

auto getSizesInIncreasingSize(std::uint32_t aCount,
                              const std::vector<TenantSizeClass> &aSizeClasses)
    -> std::vector<std::uint32_t>
{
    const auto myCounts = utils::splitByWeights(
        aCount, aSizeClasses | std::views::transform(&TenantSizeClass::theWeight));
    std::vector<std::uint32_t> mySizes;
    mySizes.reserve(aCount);
    for (const auto &[mySizeClass, myCount] : std::views::zip(aSizeClasses, myCounts))
        mySizes.insert(mySizes.end(), myCount, mySizeClass.theNumberOfRoutes);

    std::ranges::sort(mySizes);
    return mySizes;
}
} // namespace

TenantAttributes::TenantAttributes(const TenantParameters &aTenantParameters,
                                   const PrefixParameters &aPrefixParameters, Engine &anEngine)
{
    const auto myInitialCount = aTenantParameters.theInitialCount;
    theAttributes.reserve(aTenantParameters.theCapacity);
    for (const auto myCount : {myInitialCount, aTenantParameters.theCapacity - myInitialCount})
    {
        const auto myGroupStart = std::ssize(theAttributes);

        theAttributes.append_range(std::views::zip_transform(
            [](AddressRangeIndex aRange, std::uint32_t aSize) -> Attributes
            { return Attributes{.theAddressRangeIndex = aRange, .theSize = aSize}; },

            getRangesInIncreasingSize(myCount, aPrefixParameters.theAddressRanges),
            getSizesInIncreasingSize(myCount, aTenantParameters.theSizeClasses)));

        std::ranges::shuffle(theAttributes | std::views::drop(myGroupStart), anEngine);
    }
}

auto TenantAttributes::getRangeIndex(TenantId aTenantId) const noexcept -> AddressRangeIndex
{
    return theAttributes[aTenantId.value()].theAddressRangeIndex;
}

auto TenantAttributes::getSize(TenantId aTenantId) const noexcept -> std::uint32_t
{
    return theAttributes[aTenantId.value()].theSize;
}

auto TenantAttributes::getLargestSize(AddressRangeIndex aRange) const -> std::uint32_t
{
    return std::ranges::fold_left(
        theAttributes |
            std::views::filter([aRange](const Attributes &anAttributes) -> bool
                               { return anAttributes.theAddressRangeIndex == aRange; }) |
            std::views::transform(&Attributes::theSize),
        std::uint32_t{0}, std::ranges::max);
}

} // namespace mtlpm::generator