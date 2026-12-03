#include "generator/operations/lookup_operation_creator.hpp"
#include "utils/percentages.hpp"
#include <optional>

namespace mtlpm::generator
{

LookupOperationCreator::LookupOperationCreator(const LookupParameters &aLookupParameters,
                                               PrefixAddressCreator &aPrefixAddressCreator,
                                               const InstalledPrefixes &aInstalledPrefixes)
    : theRandomAddressLookupDistribution{utils::convertToProbabilityFromPercentages(
          aLookupParameters.theRandomAddressLookupProbabilityInPercentage)},
      theHotRouteLookupDistribution{utils::convertToProbabilityFromPercentages(
          aLookupParameters.theLookupsToHotRoutesInPercentage)},
      thePrefixAddressCreator{aPrefixAddressCreator}, theInstalledPrefixes{aInstalledPrefixes}
{
}

auto LookupOperationCreator::createLookup(Engine &anEngine) -> std::optional<Lookup>
{
    return theRandomAddressLookupDistribution(anEngine) ? createRandomAddressLookup(anEngine)
                                                        : createInstalledAddressLookup(anEngine);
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

auto LookupOperationCreator::createInstalledAddressLookup(Engine &anEngine) -> std::optional<Lookup>
{
    const auto myTarget = getLookupTarget(anEngine);
    if (!myTarget)
        return std::nullopt;
    const auto [myTenantId, myPrefix] = *myTarget;
    return Lookup{
        .theTenantId = myTenantId,
        .theAddress = thePrefixAddressCreator.getAddressFromPrefix(myPrefix, anEngine),
    };
}

auto LookupOperationCreator::getLookupTarget(Engine &anEngine) -> std::optional<TenantPrefix>
{
    if (theHotRouteLookupDistribution(anEngine))
        if (const auto myHotTarget = theInstalledPrefixes.getRandomTenantPrefixFromHot(anEngine))
            return myHotTarget;
    return theInstalledPrefixes.getRandomTenantPrefixFromAll(anEngine);
}

} // namespace mtlpm::generator
