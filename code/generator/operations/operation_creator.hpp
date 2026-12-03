#pragma once
#include "generator/engine.hpp"
#include "generator/operations/lookup_operation_creator.hpp"
#include "generator/operations/operations.hpp"
#include "generator/operations/route_operation_creator.hpp"
#include "generator/operations/tenant_operation_creator.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include "generator/routes/prefix_address_creator.hpp"
#include "generator/routes/route_creator.hpp"
#include "generator/state/installed_prefixes.hpp"
#include <optional>

namespace mtlpm::generator
{
class OperationCreator
{
  public:
    explicit OperationCreator(const OperationParameters &anOperationParameters,
                              const LookupParameters &aLookupParameters,
                              PrefixAddressCreator &aPrefixAddressCreator,
                              RouteCreator &aRouteCreator,
                              const InstalledPrefixes &aInstalledPrefixes);

    auto nextOperation(Engine &anEngine) -> std::optional<Operation>;

  private:
    auto getOperationKind(Engine &anEngine) -> OperationKind;

    DiscreteDist theOperationKindDistribution;
    LookupOperationCreator theLookupOperationCreator;
    RouteOperationCreator theRouteOperationCreator;
    TenantOperationCreator theTenantOperationCreator;
};

} // namespace mtlpm::generator
