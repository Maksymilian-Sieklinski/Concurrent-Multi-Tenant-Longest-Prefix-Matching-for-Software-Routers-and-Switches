#pragma once
#include "generator/engine.hpp"
#include "generator/installed_prefixes.hpp"
#include "generator/lookup_operation_creator.hpp"
#include "generator/operations.hpp"
#include "generator/prefix_address_creator.hpp"
#include "generator/route_creator.hpp"
#include "generator/route_operation_creator.hpp"
#include "generator/tenant_operation_creator.hpp"
#include "generator/workload_parameters.hpp"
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
