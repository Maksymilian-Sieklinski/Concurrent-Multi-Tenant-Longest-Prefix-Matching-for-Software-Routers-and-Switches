#pragma once
#include "core/shared_types.hpp"
#include "forwarding_tables/multi_tenant/multi_tenant_forwarding_table.hpp"
#include "generator/operations/operations.hpp"
#include "generator/workload.hpp"
#include "tests/differential/mismatch.hpp"
#include "utils/overload.hpp"
#include <cstddef>
#include <cstdint>
#include <exception>
#include <optional>
#include <ranges>
#include <utility>
#include <variant>

namespace mtlpm::tests::differential
{

template <multi_tenant::MultiTenantForwardingTable Table>
auto applyOperation(Table &aTable, const generator::Operation &anOperation) -> Outcome
{
    const auto myOverload = utils::Overload{
        [&](const generator::Lookup &aLookup) -> Outcome
        { return aTable.findNextHop(aLookup.theTenantId, aLookup.theAddress); },
        [&](const generator::Update &anUpdate) -> Outcome
        {
            aTable.update(anUpdate.theTenantId, anUpdate.thePrefix, anUpdate.theNextHop);
            return std::monostate{};
        },
        [&](const generator::Remove &aRemove) -> Outcome
        {
            aTable.remove(aRemove.theTenantId, aRemove.thePrefix);
            return std::monostate{};
        },
        [&](const generator::AddTenant &anAddTenant) -> Outcome
        {
            aTable.addTenant(anAddTenant.theTenantId, anAddTenant.theTenantRoutes);
            return std::monostate{};
        },
        [&](const generator::RemoveTenant &aRemoveTenant) -> Outcome
        {
            aTable.removeTenant(aRemoveTenant.theTenantId);
            return std::monostate{};
        },
    };
    try
    {
        return std::visit(myOverload, anOperation);
    }
    catch (...)
    {
        return std::current_exception();
    }
}

template <multi_tenant::MultiTenantForwardingTable Expected,
          multi_tenant::MultiTenantForwardingTable Actual>
auto compareOperation(Expected &anExpected, Actual &anActual,
                      std::optional<std::size_t> anOperationIndex,
                      const generator::Operation &anOperation) -> std::optional<Mismatch>
{
    auto myExpectedOutcome = applyOperation(anExpected, anOperation);
    auto myActualOutcome = applyOperation(anActual, anOperation);
    if (myExpectedOutcome == myActualOutcome)
        return std::nullopt;
    return Mismatch{
        .theOperationIndex = anOperationIndex,
        .theOperation = anOperation,
        .theExpected = std::move(myExpectedOutcome),
        .theActual = std::move(myActualOutcome),
    };
}

template <multi_tenant::MultiTenantForwardingTable Expected,
          multi_tenant::MultiTenantForwardingTable Actual>
auto runDifferential(const generator::Workload &aWorkload) -> std::optional<Mismatch>
{
    Expected myExpected{aWorkload.theTenantCapacity};
    Actual myActual{aWorkload.theTenantCapacity};

    for (const auto &[myIndex, myTenantRoutes] : std::views::enumerate(aWorkload.theInitialTenants))
    {
        const generator::Operation myAddTenant = generator::AddTenant{
            .theTenantId = TenantId{static_cast<std::uint32_t>(myIndex)},
            .theTenantRoutes = myTenantRoutes,
        };
        if (auto myMismatch = compareOperation(myExpected, myActual, std::nullopt, myAddTenant))
            return myMismatch;
    }

    for (const auto &[myIndex, myOperation] : std::views::enumerate(aWorkload.theOperations))
        if (auto myMismatch = compareOperation(myExpected, myActual,
                                               static_cast<std::size_t>(myIndex), myOperation))
            return myMismatch;

    return std::nullopt;
}

} // namespace mtlpm::tests::differential
