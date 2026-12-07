#pragma once
#include "core/prefix.hpp"
#include "core/shared_types.hpp"
#include "generator/engine.hpp"
#include "generator/operations/operations.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include "generator/state/tenant_prefix.hpp"
#include "utils/random_access_set.hpp"
#include <optional>
#include <random>
#include <unordered_set>
#include <vector>

namespace mtlpm::generator
{
class InstalledPrefixes
{
  public:
    explicit InstalledPrefixes(TenantCapacity aTenantCapacity,
                               const RouteParameters &aRouteParameters);

    auto addTenant(TenantId aTenantId, const TenantRoutes &aTenantRoutes, Engine &anEngine) -> void;

    [[nodiscard]] auto getRandomTenantPrefixFromAll(Engine &anEngine) const
        -> std::optional<TenantPrefix>;

    [[nodiscard]] auto getRandomTenantPrefixFromHot(Engine &anEngine) const
        -> std::optional<TenantPrefix>;

    [[nodiscard]] auto getRandomTenantPrefixFromRemoved(Engine &anEngine) const
        -> std::optional<TenantPrefix>;

    [[nodiscard]] auto getRandomAbsentTenant(Engine &anEngine) const -> std::optional<TenantId>;

    [[nodiscard]] auto getRandomPresentTenant(Engine &anEngine) const -> std::optional<TenantId>;

    auto applyOperation(const Operation &anOperation, Engine &anEngine) -> void;

  private:
    auto insertPrefix(TenantId aTenantId, Prefix aPrefix, Engine &anEngine) -> void;
    auto removePrefix(TenantId aTenantId, Prefix aPrefix) -> void;
    auto removeTenant(TenantId aTenantId) -> void;

    utils::RandomAccessSet<TenantPrefix> theAllSet;
    utils::RandomAccessSet<TenantPrefix> theHotSet;
    utils::RandomAccessSet<TenantPrefix> theRemovedSet;
    utils::RandomAccessSet<TenantId> thePresentTenants;
    utils::RandomAccessSet<TenantId> theAbsentTenants;
    std::vector<std::unordered_set<Prefix>> thePrefixesPerTenant;
    std::bernoulli_distribution theIsHotPrefixDistribution;
};

} // namespace mtlpm::generator