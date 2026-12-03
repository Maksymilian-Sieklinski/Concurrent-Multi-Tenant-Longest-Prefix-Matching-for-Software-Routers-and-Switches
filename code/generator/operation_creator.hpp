#pragma once
#include "core/shared_types.hpp"
#include "generator/engine.hpp"
#include "generator/installed_prefixes.hpp"
#include "generator/operations.hpp"
#include "generator/prefix_address_creator.hpp"
#include "generator/route_creator.hpp"
#include "generator/workload_parameters.hpp"
#include <optional>
#include <random>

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

    auto createLookup(Engine &anEngine) -> std::optional<Lookup>;
    auto createRandomAddressLookup(Engine &anEngine) -> std::optional<Lookup>;
    auto createInstalledAddressLookup(Engine &anEngine) -> std::optional<Lookup>;
    auto getLookupTarget(Engine &anEngine) -> std::optional<TenantPrefix>;

    auto createUpdate(Engine &anEngine) -> std::optional<Update>;
    auto createRemove(Engine &anEngine) -> std::optional<Remove>;
    auto createAddTenant(Engine &anEngine) -> std::optional<AddTenant>;
    auto createRemoveTenant(Engine &anEngine) -> std::optional<RemoveTenant>;

    std::bernoulli_distribution theNewPrefixInsertionDistribiution;
    std::bernoulli_distribution theRandomAddressLookupDistribiution;
    std::bernoulli_distribution theHotRouteLookupDistribiution;
    DiscreteDist theOpeartionKindDistribiution;
    PrefixAddressCreator &thePrefixAddressCreator;
    RouteCreator &theRouteCreator;
    const InstalledPrefixes &theInstalledPrefixes;
};

} // namespace mtlpm::generator