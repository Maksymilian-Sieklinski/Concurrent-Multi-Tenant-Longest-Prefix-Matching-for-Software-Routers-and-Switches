#include "generator/route_creator.hpp"
#include "core/shared_types.hpp"
#include "generator/tenant_attributes.hpp"
#include "utils/percentages.hpp"
#include <algorithm>
#include <iterator>
#include <random>
#include <vector>

namespace mtlpm::generator
{
RouteCreator::RouteCreator(const PrefixParameters &aPrefixParameters,
                           const RouteParameters &aRouteParameters,
                           PrefixAddressCreator &aPrefixAddressCreator, PrefixPools &aPrefixPools,
                           TenantAttributes &aTenantAttributes)
    : theIsSharedDistribiution{utils::convertToProbabilityFromPercentages(
          aPrefixParameters.theSharedPrefixProbabilityInPercentage)},
      theNextHopDistribiution{
          0, static_cast<std::uint16_t>(aRouteParameters.theNextHopsPerTenant - 1)},
      theDefaultPrefixes{aPrefixParameters.theDefaultPrefixes},
      thePrefixAddressCreator{aPrefixAddressCreator}, thePrefixPools{aPrefixPools},
      theTenantAttributes{aTenantAttributes}
{
}

auto RouteCreator::createTenantRoutes(TenantId aTenantId, Engine &anEngine) -> TenantRoutes
{
    const auto myPrefixes = createTenantPrefixes(aTenantId, anEngine);
    return TenantRoutes{.theRoutes = createRoutes(myPrefixes, anEngine)};
}

auto RouteCreator::createTenantPrefixes(TenantId aTenantId, Engine &anEngine) const
    -> std::vector<Prefix>
{
    const auto myTenantRange = theTenantAttributes.getRangeIndex(aTenantId);
    const auto myNumberOfRoutes = theTenantAttributes.getSize(aTenantId);

    auto myPrefixes = theDefaultPrefixes;
    myPrefixes.reserve(myNumberOfRoutes);

    const auto myNonDefaultCount =
        myNumberOfRoutes -
        std::min(myNumberOfRoutes, static_cast<std::uint32_t>(theDefaultPrefixes.size()));
    myPrefixes.append_range(thePrefixPools.getPrefixes(
        myTenantRange, getSharedCount(myNonDefaultCount, anEngine), anEngine));

    while (myPrefixes.size() < myNumberOfRoutes)
        myPrefixes.push_back(thePrefixAddressCreator.getPrefix(myTenantRange, anEngine));

    return myPrefixes;
}

auto RouteCreator::getSharedCount(std::uint32_t aCount, Engine &anEngine) const -> std::uint32_t
{
    return std::binomial_distribution<std::uint32_t>{aCount,
                                                     theIsSharedDistribiution.p()}(anEngine);
}

auto RouteCreator::createRoutes(const std::vector<Prefix> &aPrefixes, Engine &anEngine)
    -> std::vector<Route>
{
    std::vector<Route> myRoutes;
    myRoutes.reserve(aPrefixes.size());
    std::ranges::transform(aPrefixes, std::back_inserter(myRoutes),
                           [&](Prefix aPrefix) -> Route
                           {
                               return Route{
                                   .thePrefix = aPrefix,
                                   .theNextHop = getRandomNextHop(anEngine),
                               };
                           });
    return myRoutes;
}

auto RouteCreator::getRandomNextHop(Engine &anEngine) -> NextHop
{
    return NextHop{theNextHopDistribiution(anEngine)};
}

auto RouteCreator::getRandomRoute(TenantId aTenantId, Engine &anEngine) -> Route
{
    const auto myTenantRange = theTenantAttributes.getRangeIndex(aTenantId);
    const auto myPrefix = theIsSharedDistribiution(anEngine)
                              ? thePrefixPools.getPrefix(myTenantRange, anEngine)
                              : thePrefixAddressCreator.getPrefix(myTenantRange, anEngine);
    return Route{.thePrefix = myPrefix, .theNextHop = getRandomNextHop(anEngine)};
}

} // namespace mtlpm::generator