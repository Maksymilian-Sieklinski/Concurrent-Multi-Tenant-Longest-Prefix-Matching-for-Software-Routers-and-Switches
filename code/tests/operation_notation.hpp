#pragma once
#include "core/ipv4_notation.hpp"
#include "generator/operations/operations.hpp"
#include "utils/overload.hpp"
#include <format>
#include <string>
#include <variant>

namespace mtlpm::tests
{

inline auto formatOperation(const generator::Operation &anOperation) -> std::string
{
    const auto myOverload = utils::Overload{
        [](const generator::Lookup &aLookup) -> std::string
        {
            return std::format("Lookup tenant {} address {}", aLookup.theTenantId,
                               formatAddress(aLookup.theAddress));
        },
        [](const generator::Update &anUpdate) -> std::string
        {
            return std::format("Update tenant {} prefix {} next hop {}", anUpdate.theTenantId,
                               formatPrefix(anUpdate.thePrefix), anUpdate.theNextHop);
        },
        [](const generator::Remove &aRemove) -> std::string
        {
            return std::format("Remove tenant {} prefix {}", aRemove.theTenantId,
                               formatPrefix(aRemove.thePrefix));
        },
        [](const generator::AddTenant &anAddTenant) -> std::string
        {
            return std::format("AddTenant tenant {} with {} routes", anAddTenant.theTenantId,
                               anAddTenant.theTenantRoutes.theRoutes.size());
        },
        [](const generator::RemoveTenant &aRemoveTenant) -> std::string
        { return std::format("RemoveTenant tenant {}", aRemoveTenant.theTenantId); },
    };
    return std::visit(myOverload, anOperation);
}

} // namespace mtlpm::tests
