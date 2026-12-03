#pragma once
#include "core/prefix.hpp"
#include "core/shared_types.hpp"
#include "generator/engine.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include "generator/routes/prefix_address_creator.hpp"
#include "generator/routes/tenant_attributes.hpp"
#include <cstdint>
#include <vector>

namespace mtlpm::generator
{
class PrefixPools
{
  public:
    PrefixPools(const PrefixParameters &aPrefixParameters,
                PrefixAddressCreator &aPrefixAddressCreator,
                const TenantAttributes &aTenantAttributes, Engine &anEngine);

    [[nodiscard]] auto getPrefixes(AddressRangeIndex anAddressRangeIndex, std::uint32_t aCount,
                                   Engine &anEngine) const -> std::vector<Prefix>;
    [[nodiscard]] auto getPrefix(AddressRangeIndex anAddressRangeIndex, Engine &anEngine) const
        -> Prefix;

  private:
    std::vector<std::vector<Prefix>> thePrefixPools;
};
} // namespace mtlpm::generator