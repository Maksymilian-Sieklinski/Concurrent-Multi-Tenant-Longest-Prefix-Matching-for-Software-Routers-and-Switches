#pragma once
#include "core/prefix.hpp"
#include "core/shared_types.hpp"
#include <cstdint>
#include <format>
#include <string>

namespace mtlpm
{

constexpr auto makeAddress(std::uint8_t aFirstOctet, std::uint8_t aSecondOctet,
                           std::uint8_t aThirdOctet, std::uint8_t aFourthOctet) -> Address
{
    const std::uint32_t myValue = (std::uint32_t{aFirstOctet} << 24U) |
                                  (std::uint32_t{aSecondOctet} << 16U) |
                                  (std::uint32_t{aThirdOctet} << 8U) | std::uint32_t{aFourthOctet};
    return Address{myValue};
}

constexpr auto makePrefix(std::uint8_t aFirstOctet, std::uint8_t aSecondOctet,
                          std::uint8_t aThirdOctet, std::uint8_t aFourthOctet,
                          std::uint8_t aPrefixLength) -> Prefix
{
    const auto myBits = makeAddress(aFirstOctet, aSecondOctet, aThirdOctet, aFourthOctet).value();
    return Prefix{myBits, aPrefixLength};
}

inline auto formatAddress(Address anAddress) -> std::string
{
    const auto myBits = anAddress.value();
    // NOLINTBEGIN(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
    return std::format("{}.{}.{}.{}", myBits >> 24U, (myBits >> 16U) & 0xFFU,
                       (myBits >> 8U) & 0xFFU, myBits & 0xFFU);
    // NOLINTEND(cppcoreguidelines-avoid-magic-numbers, readability-magic-numbers)
}

inline auto formatPrefix(const Prefix &aPrefix) -> std::string
{
    return std::format("{}/{}", formatAddress(Address{aPrefix.theBits()}), aPrefix.theLength());
}

} // namespace mtlpm
