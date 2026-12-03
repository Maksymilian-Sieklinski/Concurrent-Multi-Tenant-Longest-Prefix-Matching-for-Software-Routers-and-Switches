#include "generator/operation_creator.hpp"
#include "core/shared_types.hpp"
#include "generator/installed_prefixes.hpp"
#include "generator/operations.hpp"
#include "generator/prefix_address_creator.hpp"
#include "generator/route_creator.hpp"
#include "utils/percentages.hpp"
#include <array>
#include <bit>
#include <cstdint>
#include <optional>
#include <utility>
#include <variant>

namespace mtlpm::generator
{

namespace
{
auto createOperationKindDistribiution(const OperationMix &anOperationMix) -> DiscreteDist
{
    const auto myWeights =
        std::bit_cast<std::array<std::uint32_t, std::variant_size_v<Operation>>>(anOperationMix);
    return DiscreteDist{myWeights.begin(), myWeights.end()};
}

} // namespace

OperationCreator::OperationCreator(const OperationParameters &anOperationParameters,
                                   const LookupParameters &aLookupParameters,
                                   PrefixAddressCreator &aPrefixAddressCreator,
                                   RouteCreator &aRouteCreator,
                                   const InstalledPrefixes &aInstalledPrefixes)
    : theNewPrefixInsertionDistribiution{utils::convertToProbabilityFromPercentages(
          anOperationParameters.theNewPrefixInsertionProbabilityInPercentage)},
      theRandomAddressLookupDistribiution{utils::convertToProbabilityFromPercentages(
          aLookupParameters.theRandomAddressLookupProbabilityInPercentage)},
      theHotRouteLookupDistribiution{utils::convertToProbabilityFromPercentages(
          aLookupParameters.theLookupsToHotRoutesInPercentage)},
      theOpeartionKindDistribiution(
          createOperationKindDistribiution(anOperationParameters.theOperationMix)),
      thePrefixAddressCreator{aPrefixAddressCreator}, theRouteCreator{aRouteCreator},
      theInstalledPrefixes{aInstalledPrefixes}
{
}

auto OperationCreator::nextOperation(Engine &anEngine) -> std::optional<Operation>
{
    switch (getOperationKind(anEngine))
    {
    case OperationKind::Lookup:
        return createLookup(anEngine);
    case OperationKind::Update:
        return createUpdate(anEngine);
    case OperationKind::Remove:
        return createRemove(anEngine);
    case OperationKind::AddTenant:
        return createAddTenant(anEngine);
    case OperationKind::RemoveTenant:
        return createRemoveTenant(anEngine);
    }
    std::unreachable();
}

auto OperationCreator::getOperationKind(Engine &anEngine) -> OperationKind
{
    return static_cast<OperationKind>(theOpeartionKindDistribiution(anEngine));
}

auto OperationCreator::createLookup(Engine &anEngine) -> std::optional<Lookup>
{
    return theRandomAddressLookupDistribiution(anEngine) ? createRandomAddressLookup(anEngine)
                                                         : createInstalledAddressLookup(anEngine);
}

auto OperationCreator::createRandomAddressLookup(Engine &anEngine) -> std::optional<Lookup>
{
    const auto myTenantId = theInstalledPrefixes.getRandomPresentTenant(anEngine);
    const auto myAddress = thePrefixAddressCreator.getRandomRangeAddress(anEngine);
    return myTenantId.transform(
        [myAddress](TenantId aTenantId)
        { return Lookup{.theTenantId = aTenantId, .theAddress = myAddress}; });
}

auto OperationCreator::createInstalledAddressLookup(Engine &anEngine) -> std::optional<Lookup>
{
    return getLookupTarget(anEngine).transform(
        [&](TenantPrefix aTenantPrefix)
        {
            const auto [myTenantId, myPrefix] = aTenantPrefix;
            return Lookup{
                .theTenantId = myTenantId,
                .theAddress = thePrefixAddressCreator.getAddressFromPrefix(myPrefix, anEngine),
            };
        });
}

auto OperationCreator::getLookupTarget(Engine &anEngine) -> std::optional<TenantPrefix>
{
    if (theHotRouteLookupDistribiution(anEngine))
        if (const auto myHotTarget = theInstalledPrefixes.getRandomTenantPrefixFromHot(anEngine))
            return myHotTarget;
    return theInstalledPrefixes.getRandomTenantPrefixFromAll(anEngine);
}

auto OperationCreator::createUpdate(Engine &anEngine) -> std::optional<Update>
{
    return theInstalledPrefixes.getRandomTenantPrefixFromAll(anEngine).transform(
        [&](TenantPrefix aTenantPrefix)
        {
            const auto [myTenantId, myPrefix] = aTenantPrefix;
            if (theNewPrefixInsertionDistribiution(anEngine))
            {
                const auto myRoute = theRouteCreator.getRandomRoute(myTenantId, anEngine);
                return Update{
                    .theTenantId = myTenantId,
                    .thePrefix = myRoute.thePrefix,
                    .theNextHop = myRoute.theNextHop,
                };
            }
            return Update{
                .theTenantId = myTenantId,
                .thePrefix = myPrefix,
                .theNextHop = theRouteCreator.getRandomNextHop(anEngine),
            };
        });
}

auto OperationCreator::createRemove(Engine &anEngine) -> std::optional<Remove>
{
    return theInstalledPrefixes.getRandomTenantPrefixFromAll(anEngine).transform(
        [&](TenantPrefix aTenantPrefix)
        {
            const auto [myTenantId, myPrefix] = aTenantPrefix;
            return Remove{
                .theTenantId = myTenantId,
                .thePrefix = myPrefix,
            };
        });
}

auto OperationCreator::createAddTenant(Engine &anEngine) -> std::optional<AddTenant>
{
    return theInstalledPrefixes.getRandomAbsentTenant(anEngine).transform(
        [&](TenantId aTenantId)
        {
            return AddTenant{
                .theTenantId = aTenantId,
                .theTenantRoutes = theRouteCreator.createTenantRoutes(aTenantId, anEngine),
            };
        });
}

auto OperationCreator::createRemoveTenant(Engine &anEngine) -> std::optional<RemoveTenant>
{
    return theInstalledPrefixes.getRandomPresentTenant(anEngine).transform(
        [&](TenantId aTenantId) { return RemoveTenant{.theTenantId = aTenantId}; });
}

} // namespace mtlpm::generator