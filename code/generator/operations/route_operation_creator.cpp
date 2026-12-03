#include "generator/operations/route_operation_creator.hpp"
#include "generator/state/tenant_prefix.hpp"
#include "utils/percentages.hpp"
#include <optional>

namespace mtlpm::generator
{

RouteOperationCreator::RouteOperationCreator(const OperationParameters &anOperationParameters,
                                             RouteCreator &aRouteCreator,
                                             const InstalledPrefixes &aInstalledPrefixes)
    : theNewPrefixInsertionDistribution{utils::convertToProbabilityFromPercentages(
          anOperationParameters.theNewPrefixInsertionProbabilityInPercentage)},
      theRouteCreator{aRouteCreator}, theInstalledPrefixes{aInstalledPrefixes}
{
}

auto RouteOperationCreator::createUpdate(Engine &anEngine) -> std::optional<Update>
{
    const auto myTarget = theInstalledPrefixes.getRandomTenantPrefixFromAll(anEngine);
    if (!myTarget)
        return std::nullopt;
    const auto [myTenantId, myPrefix] = *myTarget;
    if (theNewPrefixInsertionDistribution(anEngine))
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
}

auto RouteOperationCreator::createRemove(Engine &anEngine) -> std::optional<Remove>
{
    const auto myTarget = theInstalledPrefixes.getRandomTenantPrefixFromAll(anEngine);
    if (!myTarget)
        return std::nullopt;
    const auto [myTenantId, myPrefix] = *myTarget;
    return Remove{
        .theTenantId = myTenantId,
        .thePrefix = myPrefix,
    };
}

} // namespace mtlpm::generator
