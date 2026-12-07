#include "generator/operations/lookup_operation_creator.hpp"
#include "utils/percentages.hpp"
#include <optional>
#include <utility>

namespace mtlpm::generator
{

namespace
{
auto createLookupTargetKindDistribution(const LookupTargetMix &aLookupTargetMix) -> DiscreteDist
{
    const auto myWeights = aLookupTargetMix.toWeightsArray();
    return DiscreteDist{myWeights.begin(), myWeights.end()};
}
} // namespace

LookupOperationCreator::LookupOperationCreator(const LookupParameters &aLookupParameters,
                                               PrefixAddressCreator &aPrefixAddressCreator,
                                               const InstalledPrefixes &aInstalledPrefixes)
    : theLookupTargetKindDistribution(
          createLookupTargetKindDistribution(aLookupParameters.theLookupTargetMix)),
      theHotRouteLookupDistribution{utils::convertToProbabilityFromPercentages(
          aLookupParameters.theHotInstalledPrefixLookupsInPercentage)},
      thePrefixAddressCreator{aPrefixAddressCreator}, theInstalledPrefixes{aInstalledPrefixes}
{
}

auto LookupOperationCreator::createLookup(Engine &anEngine) -> std::optional<Lookup>
{
    switch (getLookupTargetKind(anEngine))
    {
    case LookupTargetKind::InstalledPrefix:
        return createLookupInInstalledPrefix(anEngine);
    case LookupTargetKind::RandomAddress:
        return createRandomAddressLookup(anEngine);
    case LookupTargetKind::RemovedPrefix:
        return createLookupInRemovedPrefix(anEngine);
    }
    std::unreachable();
}

auto LookupOperationCreator::getLookupTargetKind(Engine &anEngine) -> LookupTargetKind
{
    return static_cast<LookupTargetKind>(theLookupTargetKindDistribution(anEngine));
}

auto LookupOperationCreator::createRandomAddressLookup(Engine &anEngine) -> std::optional<Lookup>
{
    const auto myTenantId = theInstalledPrefixes.getRandomPresentTenant(anEngine);
    if (!myTenantId)
        return std::nullopt;
    return Lookup{
        .theTenantId = *myTenantId,
        .theAddress = thePrefixAddressCreator.getRandomRangeAddress(anEngine),
    };
}

auto LookupOperationCreator::createLookupInInstalledPrefix(Engine &anEngine)
    -> std::optional<Lookup>
{
    const auto myTarget = getInstalledTarget(anEngine);
    if (!myTarget)
        return std::nullopt;
    const auto [myTenantId, myPrefix] = *myTarget;
    return Lookup{
        .theTenantId = myTenantId,
        .theAddress = thePrefixAddressCreator.getAddressFromPrefix(myPrefix, anEngine),
    };
}

auto LookupOperationCreator::createLookupInRemovedPrefix(Engine &anEngine) -> std::optional<Lookup>
{
    const auto myTarget = theInstalledPrefixes.getRandomTenantPrefixFromRemoved(anEngine);
    if (!myTarget)
        return std::nullopt;
    const auto [myTenantId, myPrefix] = *myTarget;
    return Lookup{
        .theTenantId = myTenantId,
        .theAddress = thePrefixAddressCreator.getAddressFromPrefix(myPrefix, anEngine),
    };
}

auto LookupOperationCreator::getInstalledTarget(Engine &anEngine) -> std::optional<TenantPrefix>
{
    if (theHotRouteLookupDistribution(anEngine))
        if (const auto myHotTarget = theInstalledPrefixes.getRandomTenantPrefixFromHot(anEngine))
            return myHotTarget;
    return theInstalledPrefixes.getRandomTenantPrefixFromAll(anEngine);
}

} // namespace mtlpm::generator
