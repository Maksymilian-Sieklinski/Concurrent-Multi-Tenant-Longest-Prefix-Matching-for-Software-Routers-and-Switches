#include "generator/tenant_operation_creator.hpp"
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
    return theInstalledPrefixes.getRandomAbsentTenant(anEngine).transform(
        [&](TenantId aTenantId)
        {
            return AddTenant{
                .theTenantId = aTenantId,
                .theTenantRoutes = theRouteCreator.createTenantRoutes(aTenantId, anEngine),
            };
        });
}

auto TenantOperationCreator::createRemoveTenant(Engine &anEngine) -> std::optional<RemoveTenant>
{
    return theInstalledPrefixes.getRandomPresentTenant(anEngine).transform(
        [&](TenantId aTenantId) { return RemoveTenant{.theTenantId = aTenantId}; });
}

} // namespace mtlpm::generator
