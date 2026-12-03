#pragma once
#include <algorithm>
#include <cstdint>
#include <functional>
#include <vector>

namespace utils
{

inline auto splitByWeights(std::uint32_t aTotal, std::ranges::forward_range auto &&aWeights)
    -> std::vector<std::uint32_t>
{
    const auto myTotalWeight = std::ranges::fold_left(aWeights, std::uint64_t{0}, std::plus{});
    std::uint64_t myCumulativeWeight{0};
    std::uint32_t myCount{0};
    std::vector<std::uint32_t> myCounts;
    myCounts.reserve(std::ranges::distance(aWeights));
    for (const auto myWeight : aWeights)
    {
        myCumulativeWeight += myWeight;
        const auto myCountUpToThisPoint = static_cast<std::uint32_t>(
            ((aTotal * myCumulativeWeight) + (myTotalWeight / 2)) / myTotalWeight);
        myCounts.push_back(myCountUpToThisPoint - myCount);
        myCount = myCountUpToThisPoint;
    }
    return myCounts;
}

} // namespace utils