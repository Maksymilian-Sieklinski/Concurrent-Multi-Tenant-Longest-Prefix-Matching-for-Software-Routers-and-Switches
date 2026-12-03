#pragma once

#include "core/prefix.hpp"
#include "core/shared_types.hpp"
#include "generator/engine.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include "generator/routes/prefix_address_creator.hpp"
#include "generator/routes/prefix_pools.hpp"
#include "generator/routes/tenant_attributes.hpp"
#include <cstdint>
#include <random>
#include <vector>

namespace mtlpm::generator
{

class RouteCreator
{
  public:
    RouteCreator(const PrefixParameters &aPrefixParameters, const RouteParameters &aRouteParameters,
                 PrefixAddressCreator &aPrefixAddressCreator, PrefixPools &aPrefixPools,
                 TenantAttributes &aTenantAttributes);
    auto createTenantRoutes(TenantId aTenantId, Engine &anEngine) -> TenantRoutes;
    auto getRandomNextHop(Engine &anEngine) -> NextHop;
    auto getRandomRoute(TenantId aTenantId, Engine &anEngine) -> Route;

  private:
    auto createTenantPrefixes(TenantId aTenantId, Engine &anEngine) const -> std::vector<Prefix>;
    auto getSharedCount(std::uint32_t aCount, Engine &anEngine) const -> std::uint32_t;
    auto createRoutes(const std::vector<Prefix> &aPrefixes, Engine &anEngine) -> std::vector<Route>;

    std::bernoulli_distribution theIsSharedDistribution;
    std::uniform_int_distribution<std::uint16_t> theNextHopDistribution;
    std::vector<Prefix> theDefaultPrefixes;
    PrefixAddressCreator &thePrefixAddressCreator;
    PrefixPools &thePrefixPools;
    TenantAttributes &theTenantAttributes;
};

} // namespace mtlpm::generator