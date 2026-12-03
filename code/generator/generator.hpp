#pragma once
#include "core/shared_types.hpp"
#include "generator/parameters/validated_workload_parameters.hpp"
#include "generator/workload.hpp"
#include <utility>

namespace mtlpm::generator
{
class Generator
{
  public:
    explicit Generator(ValidatedWorkloadParameters aWorkloadParameters)
        : theWorkloadParameters{std::move(aWorkloadParameters)}
    {
    }

    [[nodiscard]] auto generateWorkload(Seed aSeed) const -> Workload;

  private:
    ValidatedWorkloadParameters theWorkloadParameters;
};

} // namespace mtlpm::generator
