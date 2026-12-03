#include "generator/routes/prefix_address_creator.hpp"
#include "core/prefix.hpp"
#include "core/shared_types.hpp"
#include "generator/engine.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include "utils/split_by_weights.hpp"
#include <algorithm>
#include <iterator>
#include <ranges>

namespace mtlpm::generator
{

namespace
{
auto extractRootPrefixes(const PrefixParameters &aPrefixParameters) -> std::vector<Prefix>
{
    const auto &myAddressRanges = aPrefixParameters.theAddressRanges;
    return myAddressRanges | std::views::transform(&AddressRange::theRoot) |
           std::ranges::to<std::vector>();
}

auto createRootPrefixDistribution(const PrefixParameters &aPrefixParameters) -> DiscreteDist
{
    const auto &myAddressRanges = aPrefixParameters.theAddressRanges;
    const auto myWeights = myAddressRanges | std::views::transform(&AddressRange::theWeight);
    return DiscreteDist(myWeights.begin(), myWeights.end());
}

auto createPrefixLengthDistribution(const PrefixParameters &aPrefixParameters) -> DiscreteDist
{
    const auto &myLengthWeights = aPrefixParameters.theLengthWeights;
    return DiscreteDist{myLengthWeights.begin(), myLengthWeights.end()};
}
} // namespace

PrefixAddressCreator::PrefixAddressCreator(const PrefixParameters &aPrefixParameters)
    : theRootPrefixes(extractRootPrefixes(aPrefixParameters)),
      theRootPrefixDistribution(createRootPrefixDistribution(aPrefixParameters)),
      thePrefixLengthDistribution(createPrefixLengthDistribution(aPrefixParameters)),
      theLengthWeights(aPrefixParameters.theLengthWeights)
{
}

auto PrefixAddressCreator::getPrefix(AddressRangeIndex aRange, Engine &anEngine) -> Prefix
{
    const auto myLength = static_cast<std::uint8_t>(thePrefixLengthDistribution(anEngine));
    return createPrefix(aRange, myLength, anEngine);
}

auto PrefixAddressCreator::getPrefixes(AddressRangeIndex aRange, std::uint32_t aCount,
                                       Engine &anEngine) -> std::vector<Prefix>
{
    std::vector<Prefix> myPrefixes;
    myPrefixes.reserve(aCount);
    for (const auto [myLength, myCount] :
         std::views::enumerate(utils::splitByWeights(aCount, theLengthWeights)))
        std::generate_n(
            std::back_inserter(myPrefixes), myCount, [&] -> Prefix
            { return createPrefix(aRange, static_cast<std::uint8_t>(myLength), anEngine); });
    std::ranges::shuffle(myPrefixes, anEngine);
    return myPrefixes;
}

auto PrefixAddressCreator::createPrefix(AddressRangeIndex aRange, std::uint8_t aLength,
                                        Engine &anEngine) -> Prefix
{
    return Prefix{getAddress(aRange, anEngine).value(), aLength};
}

auto PrefixAddressCreator::getAddress(AddressRangeIndex aRange, Engine &anEngine) -> Address
{
    return getAddressFromPrefix(theRootPrefixes[aRange.value()], anEngine);
}

auto PrefixAddressCreator::getRandomRangeAddress(Engine &anEngine) -> Address
{
    const auto myRandomRange = getRandomAddressRangeIndex(anEngine);
    return getAddress(myRandomRange, anEngine);
}

auto PrefixAddressCreator::getAddressFromPrefix(Prefix aPrefix, Engine &anEngine) -> Address
{
    auto myAddressBits = theRandomBitsDistribution(anEngine);
    myAddressBits &= ~prefixMask(aPrefix.theLength());
    myAddressBits |= aPrefix.theBits();
    return Address{myAddressBits};
}

auto PrefixAddressCreator::getRandomAddressRangeIndex(Engine &anEngine) -> AddressRangeIndex
{
    return AddressRangeIndex{theRootPrefixDistribution(anEngine)};
}

} // namespace mtlpm::generator