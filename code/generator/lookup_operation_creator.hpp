#pragma once
#include "generator/engine.hpp"
#include "generator/installed_prefixes.hpp"
#include "generator/operations.hpp"
#include "generator/prefix_address_creator.hpp"
#include "generator/tenant_prefix.hpp"
#include "generator/workload_parameters.hpp"
#include <optional>
#include <random>

namespace mtlpm::generator
{
class LookupOperationCreator
{
  public:
    explicit LookupOperationCreator(const LookupParameters &aLookupParameters,
                                    PrefixAddressCreator &aPrefixAddressCreator,
                                    const InstalledPrefixes &aInstalledPrefixes);

    auto createLookup(Engine &anEngine) -> std::optional<Lookup>;

  private:
    auto createRandomAddressLookup(Engine &anEngine) -> std::optional<Lookup>;
    auto createInstalledAddressLookup(Engine &anEngine) -> std::optional<Lookup>;
    auto getLookupTarget(Engine &anEngine) -> std::optional<TenantPrefix>;

    std::bernoulli_distribution theRandomAddressLookupDistribution;
    std::bernoulli_distribution theHotRouteLookupDistribution;
    PrefixAddressCreator &thePrefixAddressCreator;
    const InstalledPrefixes &theInstalledPrefixes;
};

} // namespace mtlpm::generator
