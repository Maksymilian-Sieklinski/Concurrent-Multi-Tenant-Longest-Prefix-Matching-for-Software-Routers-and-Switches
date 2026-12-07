#pragma once
#include "generator/engine.hpp"
#include "generator/operations/operations.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include "generator/routes/prefix_address_creator.hpp"
#include "generator/state/installed_prefixes.hpp"
#include "generator/state/tenant_prefix.hpp"
#include <cstdint>
#include <optional>
#include <random>

namespace mtlpm::generator
{
enum class LookupTargetKind : std::uint8_t
{
    InstalledPrefix,
    RandomAddress,
    RemovedPrefix,
};

class LookupOperationCreator
{
  public:
    explicit LookupOperationCreator(const LookupParameters &aLookupParameters,
                                    PrefixAddressCreator &aPrefixAddressCreator,
                                    const InstalledPrefixes &aInstalledPrefixes);

    auto createLookup(Engine &anEngine) -> std::optional<Lookup>;

  private:
    auto getLookupTargetKind(Engine &anEngine) -> LookupTargetKind;
    auto createRandomAddressLookup(Engine &anEngine) -> std::optional<Lookup>;
    auto createLookupInInstalledPrefix(Engine &anEngine) -> std::optional<Lookup>;
    auto createLookupInRemovedPrefix(Engine &anEngine) -> std::optional<Lookup>;
    auto getInstalledTarget(Engine &anEngine) -> std::optional<TenantPrefix>;

    DiscreteDist theLookupTargetKindDistribution;
    std::bernoulli_distribution theHotRouteLookupDistribution;
    PrefixAddressCreator &thePrefixAddressCreator;
    const InstalledPrefixes &theInstalledPrefixes;
};

} // namespace mtlpm::generator
