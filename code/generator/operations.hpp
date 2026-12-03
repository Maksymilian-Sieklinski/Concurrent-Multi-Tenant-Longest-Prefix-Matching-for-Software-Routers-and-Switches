#pragma once
#include "core/shared_types.hpp"
#include <cstdint>
#include <type_traits>
#include <variant>

namespace mtlpm::generator
{

struct Lookup
{
    TenantId theTenantId;
    Address theAddress;
};
static_assert(std::is_aggregate<Lookup>());

struct Update
{
    TenantId theTenantId;
    Prefix thePrefix;
    NextHop theNextHop;
};
static_assert(std::is_aggregate<Update>());

struct Remove
{
    TenantId theTenantId;
    Prefix thePrefix;
};
static_assert(std::is_aggregate<Remove>());

struct AddTenant
{
    TenantId theTenantId;
    TenantRoutes theTenantRoutes;
};
static_assert(std::is_aggregate<AddTenant>());

struct RemoveTenant
{
    TenantId theTenantId;
};
static_assert(std::is_aggregate<RemoveTenant>());

using Operation = std::variant<Lookup, Update, Remove, AddTenant, RemoveTenant>;

enum class OperationKind : std::uint8_t
{
    Lookup,
    Update,
    Remove,
    AddTenant,
    RemoveTenant,
};
} // namespace mtlpm::generator