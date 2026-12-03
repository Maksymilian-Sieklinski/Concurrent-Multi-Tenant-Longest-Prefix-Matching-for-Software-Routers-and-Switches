#pragma once

#include "core/shared_types.hpp"
#include "generator/engine.hpp"
#include "generator/operations/operation_creator.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include "generator/routes/prefix_address_creator.hpp"
#include "generator/routes/prefix_pools.hpp"
#include "generator/routes/route_creator.hpp"
#include "generator/routes/tenant_attributes.hpp"
#include "generator/state/installed_prefixes.hpp"
#include "generator/workload.hpp"
namespace mtlpm::generator
{
class WorkloadBuilder
{
  public:
    explicit WorkloadBuilder(const WorkloadParameters &aWorkloadParameters, Seed aSeed)
        : theTenantCapacity{aWorkloadParameters.theTenantParameters.theCapacity},
          theInitialTenantCount{aWorkloadParameters.theTenantParameters.theInitialCount},
          theNumberOfOperations{aWorkloadParameters.theOperationParameters.theNumberOfOperations},
          theEngine{aSeed.value()},
          thePrefixAddressCreator{aWorkloadParameters.thePrefixParameters},
          theTenantAttributes{aWorkloadParameters.theTenantParameters,
                              aWorkloadParameters.thePrefixParameters, theEngine},
          thePrefixPools{aWorkloadParameters.thePrefixParameters, thePrefixAddressCreator,
                         theTenantAttributes, theEngine},
          theRouteCreator{aWorkloadParameters.thePrefixParameters,
                          aWorkloadParameters.theRouteParameters, thePrefixAddressCreator,
                          thePrefixPools, theTenantAttributes},
          theInstalledPrefixes{TenantCapacity{theTenantCapacity},
                               aWorkloadParameters.theRouteParameters},
          theOperationCreator{aWorkloadParameters.theOperationParameters,
                              aWorkloadParameters.theLookupParameters, thePrefixAddressCreator,
                              theRouteCreator, theInstalledPrefixes}
    {
    }
    WorkloadBuilder(const WorkloadBuilder &) = delete;
    WorkloadBuilder(WorkloadBuilder &&) = delete;
    auto operator=(const WorkloadBuilder &) -> WorkloadBuilder & = delete;
    auto operator=(WorkloadBuilder &&) -> WorkloadBuilder & = delete;
    ~WorkloadBuilder() = default;

    auto build() -> Workload;

  private:
    auto createInitialTenants() -> std::vector<TenantRoutes>;

    auto createOperations() -> std::vector<Operation>;

    TenantCapacity theTenantCapacity;
    std::uint32_t theInitialTenantCount;
    std::uint32_t theNumberOfOperations;
    Engine theEngine;
    PrefixAddressCreator thePrefixAddressCreator;
    TenantAttributes theTenantAttributes;
    PrefixPools thePrefixPools;
    RouteCreator theRouteCreator;
    InstalledPrefixes theInstalledPrefixes;
    OperationCreator theOperationCreator;
};
} // namespace mtlpm::generator