#pragma once
#include "core/shared_types.hpp"
#include "generator/engine.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include "utils/tagged.hpp"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace mtlpm::generator
{
using AddressRangeIndex = utils::Tagged<std::size_t, struct AddressRangeIndexTag>;

class TenantAttributes
{
  public:
    TenantAttributes(const TenantParameters &aTenantParameters,
                     const PrefixParameters &aPrefixParameters, Engine &anEngine);

    [[nodiscard]] auto getRangeIndex(TenantId aTenantId) const noexcept -> AddressRangeIndex;
    [[nodiscard]] auto getSize(TenantId aTenantId) const noexcept -> std::uint32_t;
    [[nodiscard]] auto getLargestSize(AddressRangeIndex aRange) const -> std::uint32_t;

  private:
    struct Attributes
    {
        AddressRangeIndex theAddressRangeIndex;
        std::uint32_t theSize;
    };
    std::vector<Attributes> theAttributes;
};
} // namespace mtlpm::generator