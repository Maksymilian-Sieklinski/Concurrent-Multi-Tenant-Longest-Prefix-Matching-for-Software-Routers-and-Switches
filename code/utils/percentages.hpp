#pragma once
#include <cstdint>

namespace utils
{
constexpr auto convertToProbabilityFromPercentages(std::uint32_t aPercentage) -> double
{
    return static_cast<double>(aPercentage) / 100.;
}

constexpr auto convertToProbabilityFromPerMille(std::uint32_t aPerMille) -> double
{
    return static_cast<double>(aPerMille) / 1000.;
}
} // namespace utils