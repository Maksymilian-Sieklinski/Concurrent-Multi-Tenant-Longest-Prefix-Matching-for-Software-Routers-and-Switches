#pragma once
#include "core/shared_types.hpp"

namespace mtlpm::generator
{
struct TenantPrefix
{
    TenantId theTenantId;
    Prefix thePrefix;

    auto operator==(const TenantPrefix &) const -> bool = default;
};
} // namespace mtlpm::generator

template <>
struct std::hash<mtlpm::generator::TenantPrefix>
{
    auto operator()(const mtlpm::generator::TenantPrefix &aTenantPrefix) const noexcept
        -> std::size_t
    {
        constexpr std::uint64_t myMultiplier = 0x9e3779b97f4a7c15U;
        const std::uint64_t myTenantHash = std::hash<mtlpm::TenantId>{}(aTenantPrefix.theTenantId);
        const std::uint64_t myPrefixHash = std::hash<mtlpm::Prefix>{}(aTenantPrefix.thePrefix);
        return (myTenantHash * myMultiplier) ^ myPrefixHash;
    }
};