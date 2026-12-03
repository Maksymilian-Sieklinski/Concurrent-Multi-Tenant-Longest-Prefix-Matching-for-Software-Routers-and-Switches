#pragma once
#include "generator/engine.hpp"
#include "generator/operations/operations.hpp"
#include "generator/routes/route_creator.hpp"
#include "generator/state/installed_prefixes.hpp"
#include <optional>

namespace mtlpm::generator
{
class TenantOperationCreator
{
  public:
    explicit TenantOperationCreator(RouteCreator &aRouteCreator,
                                    const InstalledPrefixes &aInstalledPrefixes);

    auto createAddTenant(Engine &anEngine) -> std::optional<AddTenant>;
    auto createRemoveTenant(Engine &anEngine) -> std::optional<RemoveTenant>;

  private:
    RouteCreator &theRouteCreator;
    const InstalledPrefixes &theInstalledPrefixes;
};

} // namespace mtlpm::generator
