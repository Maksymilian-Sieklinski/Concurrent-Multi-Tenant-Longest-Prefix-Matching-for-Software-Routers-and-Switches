#pragma once
#include "generator/engine.hpp"
#include "generator/installed_prefixes.hpp"
#include "generator/operations.hpp"
#include "generator/route_creator.hpp"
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
