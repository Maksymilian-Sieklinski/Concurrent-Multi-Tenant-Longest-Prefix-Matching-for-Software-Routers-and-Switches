#include "generator/operations/tenant_operation_creator.hpp"
#include "core/shared_types.hpp"
#include <optional>

namespace mtlpm::generator
{

TenantOperationCreator::TenantOperationCreator(RouteCreator &aRouteCreator,
                                               const InstalledPrefixes &aInstalledPrefixes)
    : theRouteCreator{aRouteCreator}, theInstalledPrefixes{aInstalledPrefixes}
{
}

auto TenantOperationCreator::createAddTenant(Engine &anEngine) -> std::optional<AddTenant>
{
    const auto myTenantId = theInstalledPrefixes.getRandomAbsentTenant(anEngine);
    if (!myTenantId)
        return std::nullopt;
    return AddTenant{
        .theTenantId = *myTenantId,
        .theTenantRoutes = theRouteCreator.createTenantRoutes(*myTenantId, anEngine),
    };
}

auto TenantOperationCreator::createRemoveTenant(Engine &anEngine) -> std::optional<RemoveTenant>
{
    const auto myTenantId = theInstalledPrefixes.getRandomPresentTenant(anEngine);
    if (!myTenantId)
        return std::nullopt;
    return RemoveTenant{.theTenantId = *myTenantId};
}

} // namespace mtlpm::generator
