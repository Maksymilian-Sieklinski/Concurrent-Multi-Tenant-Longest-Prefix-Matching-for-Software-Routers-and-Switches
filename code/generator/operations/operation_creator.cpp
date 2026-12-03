#include "generator/operations/operation_creator.hpp"
#include <optional>
#include <utility>

namespace mtlpm::generator
{

namespace
{
auto createOperationKindDistribution(const OperationMix &anOperationMix) -> DiscreteDist
{
    const auto myWeights = anOperationMix.toWeightsArray();
    return DiscreteDist{myWeights.begin(), myWeights.end()};
}

} // namespace

OperationCreator::OperationCreator(const OperationParameters &anOperationParameters,
                                   const LookupParameters &aLookupParameters,
                                   PrefixAddressCreator &aPrefixAddressCreator,
                                   RouteCreator &aRouteCreator,
                                   const InstalledPrefixes &aInstalledPrefixes)
    : theOperationKindDistribution(
          createOperationKindDistribution(anOperationParameters.theOperationMix)),
      theLookupOperationCreator{aLookupParameters, aPrefixAddressCreator, aInstalledPrefixes},
      theRouteOperationCreator{anOperationParameters, aRouteCreator, aInstalledPrefixes},
      theTenantOperationCreator{aRouteCreator, aInstalledPrefixes}
{
}

auto OperationCreator::nextOperation(Engine &anEngine) -> std::optional<Operation>
{
    switch (getOperationKind(anEngine))
    {
    case OperationKind::Lookup:
        return theLookupOperationCreator.createLookup(anEngine);
    case OperationKind::Update:
        return theRouteOperationCreator.createUpdate(anEngine);
    case OperationKind::Remove:
        return theRouteOperationCreator.createRemove(anEngine);
    case OperationKind::AddTenant:
        return theTenantOperationCreator.createAddTenant(anEngine);
    case OperationKind::RemoveTenant:
        return theTenantOperationCreator.createRemoveTenant(anEngine);
    }
    std::unreachable();
}

auto OperationCreator::getOperationKind(Engine &anEngine) -> OperationKind
{
    return static_cast<OperationKind>(theOperationKindDistribution(anEngine));
}

} // namespace mtlpm::generator
