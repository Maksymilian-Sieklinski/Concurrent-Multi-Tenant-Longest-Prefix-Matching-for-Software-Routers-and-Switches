#include "generator/state/installed_prefixes.hpp"
#include "core/prefix.hpp"
#include "core/shared_types.hpp"
#include "generator/engine.hpp"
#include "generator/operations/operations.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include "utils/overload.hpp"
#include "utils/percentages.hpp"
#include "utils/random_access_set.hpp"
#include <cassert>
#include <optional>
#include <ranges>
#include <variant>

namespace mtlpm::generator
{

namespace
{
template <typename T>
auto getRandomIfNotEmpty(const utils::RandomAccessSet<T> &aSet, Engine &anEngine)
    -> std::optional<T>
{
    if (aSet.empty())
        return std::nullopt;
    return aSet.getRandom(anEngine);
}
} // namespace

InstalledPrefixes::InstalledPrefixes(TenantCapacity aTenantCapacity,
                                     const RouteParameters &aRouteParameters)
    : thePrefixesPerTenant(aTenantCapacity.value()),
      theIsHotPrefixDistribution{
          utils::convertToProbabilityFromPerMille(aRouteParameters.theHotRoutesInPerMille)}
{
    for (const auto myTenantId : std::views::iota(std::uint32_t{0}, aTenantCapacity.value()))
        theAbsentTenants.insert(TenantId{myTenantId});
}

auto InstalledPrefixes::addTenant(TenantId aTenantId, const TenantRoutes &aTenantRoutes,
                                  Engine &anEngine) -> void
{
    assert(theAbsentTenants.contains(aTenantId));

    thePresentTenants.insert(aTenantId);
    theAbsentTenants.erase(aTenantId);

    for (const auto &myRoute : aTenantRoutes.theRoutes)
        insertPrefix(aTenantId, myRoute.thePrefix, anEngine);
}

auto InstalledPrefixes::getRandomTenantPrefixFromAll(Engine &anEngine) const
    -> std::optional<TenantPrefix>
{
    return getRandomIfNotEmpty(theAllSet, anEngine);
}

auto InstalledPrefixes::getRandomTenantPrefixFromHot(Engine &anEngine) const
    -> std::optional<TenantPrefix>
{
    return getRandomIfNotEmpty(theHotSet, anEngine);
}

auto InstalledPrefixes::getRandomTenantPrefixFromRemoved(Engine &anEngine) const
    -> std::optional<TenantPrefix>
{
    return getRandomIfNotEmpty(theRemovedSet, anEngine);
}

auto InstalledPrefixes::getRandomAbsentTenant(Engine &anEngine) const -> std::optional<TenantId>
{
    return getRandomIfNotEmpty(theAbsentTenants, anEngine);
}

auto InstalledPrefixes::getRandomPresentTenant(Engine &anEngine) const -> std::optional<TenantId>
{
    return getRandomIfNotEmpty(thePresentTenants, anEngine);
}

auto InstalledPrefixes::applyOperation(const Operation &anOperation, Engine &anEngine) -> void
{
    const auto myOverload = utils::Overload{
        [](const Lookup &) -> void {},
        [&](const Update &anUpdate) -> void
        { insertPrefix(anUpdate.theTenantId, anUpdate.thePrefix, anEngine); },
        [&](const Remove &aRemove) -> void
        { removePrefix(aRemove.theTenantId, aRemove.thePrefix); },
        [&](const AddTenant &anAddTenant) -> void
        { addTenant(anAddTenant.theTenantId, anAddTenant.theTenantRoutes, anEngine); },
        [&](const RemoveTenant &aRemoveTenant) -> void { removeTenant(aRemoveTenant.theTenantId); },
    };
    std::visit(myOverload, anOperation);
}

auto InstalledPrefixes::insertPrefix(TenantId aTenantId, Prefix aPrefix, Engine &anEngine) -> void
{
    assert(thePresentTenants.contains(aTenantId));
    const auto myIsNew = thePrefixesPerTenant[aTenantId.value()].insert(aPrefix).second;

    if (!myIsNew)
        return;

    const auto myTenantPrefix = TenantPrefix{.theTenantId = aTenantId, .thePrefix = aPrefix};
    theAllSet.insert(myTenantPrefix);
    theRemovedSet.erase(myTenantPrefix);
    if (theIsHotPrefixDistribution(anEngine))
        theHotSet.insert(myTenantPrefix);
}

auto InstalledPrefixes::removePrefix(TenantId aTenantId, Prefix aPrefix) -> void
{
    assert(thePresentTenants.contains(aTenantId));
    assert(thePrefixesPerTenant[aTenantId.value()].contains(aPrefix));

    const auto myTenantPrefix = TenantPrefix{.theTenantId = aTenantId, .thePrefix = aPrefix};
    theAllSet.erase(myTenantPrefix);
    theHotSet.erase(myTenantPrefix);
    theRemovedSet.insert(myTenantPrefix);
    thePrefixesPerTenant[aTenantId.value()].erase(aPrefix);
}

auto InstalledPrefixes::removeTenant(TenantId aTenantId) -> void
{
    assert(thePresentTenants.contains(aTenantId));
    for (const auto &myPrefix : thePrefixesPerTenant[aTenantId.value()])
    {
        const auto myTenantPrefix = TenantPrefix{.theTenantId = aTenantId, .thePrefix = myPrefix};
        theAllSet.erase(myTenantPrefix);
        theHotSet.erase(myTenantPrefix);
        theRemovedSet.insert(myTenantPrefix);
    }

    thePresentTenants.erase(aTenantId);
    theAbsentTenants.insert(aTenantId);
    thePrefixesPerTenant[aTenantId.value()].clear();
}
} // namespace mtlpm::generator