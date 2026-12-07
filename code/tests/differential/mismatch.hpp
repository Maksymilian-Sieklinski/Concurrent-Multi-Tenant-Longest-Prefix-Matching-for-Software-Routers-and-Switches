#pragma once
#include "core/shared_types.hpp"
#include "generator/operations/operations.hpp"
#include "tests/operation_notation.hpp"
#include "utils/exception_message.hpp"
#include "utils/overload.hpp"
#include <cstddef>
#include <exception>
#include <format>
#include <optional>
#include <ostream>
#include <string>
#include <variant>

namespace mtlpm::tests::differential
{

using Outcome = std::variant<std::monostate, std::optional<NextHop>, std::exception_ptr>;

struct Mismatch
{
    std::optional<std::size_t> theOperationIndex;
    generator::Operation theOperation;
    Outcome theExpected;
    Outcome theActual;
};

inline auto formatOutcome(const Outcome &anOutcome) -> std::string
{
    const auto myOverload = utils::Overload{
        [](std::monostate) -> std::string { return "successfully updated"; },
        [](const std::optional<NextHop> &aNextHop) -> std::string
        { return aNextHop ? std::format("next hop {}", *aNextHop) : "miss"; },
        [](const std::exception_ptr &anException) -> std::string
        { return std::format("threw: {}", utils::formatException(anException)); },
    };
    return std::visit(myOverload, anOutcome);
}

inline auto operator<<(std::ostream &anOutput, const Mismatch &aMismatch) -> std::ostream &
{
    const auto myOperationIndexOrSetup =
        aMismatch.theOperationIndex ? std::format("operation {}", *aMismatch.theOperationIndex)
                                    : "setup";
    return anOutput << std::format("{}: {}\n  expected: {}\n  actual:   {}",
                                   myOperationIndexOrSetup, formatOperation(aMismatch.theOperation),
                                   formatOutcome(aMismatch.theExpected),
                                   formatOutcome(aMismatch.theActual));
}

} // namespace mtlpm::tests::differential
