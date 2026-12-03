#pragma once

#include "core/prefix.hpp"
#include "core/shared_types.hpp"
#include "generator/engine.hpp"
#include "generator/parameters/workload_parameters.hpp"
#include "generator/routes/tenant_attributes.hpp"
#include <array>
#include <cstdint>
#include <random>
#include <vector>
namespace mtlpm::generator
{
using DiscreteDist = std::discrete_distribution<std::size_t>;

class PrefixAddressCreator
{
  public:
    PrefixAddressCreator(const PrefixParameters &aPrefixParameters);
    auto getPrefix(AddressRangeIndex aRange, Engine &anEngine) -> Prefix;
    auto getPrefixes(AddressRangeIndex aRange, std::uint32_t aCount, Engine &anEngine)
        -> std::vector<Prefix>;

    auto getAddress(AddressRangeIndex aRange, Engine &anEngine) -> Address;
    auto getRandomRangeAddress(Engine &anEngine) -> Address;

    auto getAddressFromPrefix(Prefix aPrefix, Engine &anEngine) -> Address;

  private:
    auto getRandomAddressRangeIndex(Engine &anEngine) -> AddressRangeIndex;
    auto createPrefix(AddressRangeIndex aRange, std::uint8_t aLength, Engine &anEngine) -> Prefix;

    std::vector<Prefix> theRootPrefixes;
    DiscreteDist theRootPrefixDistribution;
    DiscreteDist thePrefixLengthDistribution;
    std::array<std::uint32_t, std::size_t{ADDRESS_BITS} + 1> theLengthWeights;
    std::uniform_int_distribution<std::uint32_t>
        theRandomBitsDistribution; // by default from 0 to max value of uint32
};

} // namespace mtlpm::generator