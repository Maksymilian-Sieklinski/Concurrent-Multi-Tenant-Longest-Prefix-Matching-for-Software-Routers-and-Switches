#pragma once
#include "generator/engine.hpp"
#include "generator/operations/operations.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include "generator/routes/route_creator.hpp"
#include "generator/state/installed_prefixes.hpp"
#include <optional>
#include <random>

namespace mtlpm::generator
{
class RouteOperationCreator
{
  public:
    explicit RouteOperationCreator(const OperationParameters &anOperationParameters,
                                   RouteCreator &aRouteCreator,
                                   const InstalledPrefixes &aInstalledPrefixes);

    auto createUpdate(Engine &anEngine) -> std::optional<Update>;
    auto createRemove(Engine &anEngine) -> std::optional<Remove>;

  private:
    std::bernoulli_distribution theNewPrefixInsertionDistribution;
    RouteCreator &theRouteCreator;
    const InstalledPrefixes &theInstalledPrefixes;
};

} // namespace mtlpm::generator
