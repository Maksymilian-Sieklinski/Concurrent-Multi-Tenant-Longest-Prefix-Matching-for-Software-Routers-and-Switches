#include "generator/workload_builder.hpp"
#include "core/shared_types.hpp"
#include "generator/operations/operations.hpp"
#include "generator/workload.hpp"
#include <ranges>

namespace mtlpm::generator
{

auto WorkloadBuilder::build() -> Workload
{
    auto myInitialTenants = createInitialTenants();

    for (const auto &[myIndex, myTenantRoutes] : std::views::enumerate(myInitialTenants))
        theInstalledPrefixes.addTenant(TenantId{static_cast<std::uint32_t>(myIndex)},
                                       myTenantRoutes, theEngine);

    return Workload{
        .theTenantCapacity = theTenantCapacity,
        .theInitialTenants = std::move(myInitialTenants),
        .theOperations = createOperations(),
    };
}

auto WorkloadBuilder::createInitialTenants() -> std::vector<TenantRoutes>
{
    std::vector<TenantRoutes> myInitialTenants;
    myInitialTenants.reserve(theInitialTenantCount);
    for (const auto myTenantId : std::views::iota(std::uint32_t{0}, theInitialTenantCount))
        myInitialTenants.emplace_back(
            theRouteCreator.createTenantRoutes(TenantId{myTenantId}, theEngine));
    return myInitialTenants;
}

auto WorkloadBuilder::createOperations() -> std::vector<Operation>
{
    std::vector<Operation> myOperations;
    myOperations.reserve(theNumberOfOperations);
    auto myCounter{0U};
    while (myCounter < theNumberOfOperations)
    {
        auto myOperation = theOperationCreator.nextOperation(theEngine);
        myCounter++;
        if (!myOperation)
            continue; // skip impossible to complete operations
        theInstalledPrefixes.applyOperation(*myOperation, theEngine);
        myOperations.emplace_back(std::move(*myOperation));
    }
    return myOperations;
}

} // namespace mtlpm::generator