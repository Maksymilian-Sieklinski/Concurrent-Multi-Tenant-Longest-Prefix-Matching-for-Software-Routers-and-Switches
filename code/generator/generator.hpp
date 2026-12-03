#pragma once
#include "core/shared_types.hpp"
#include "generator/workload.hpp"
#include "generator/workload_parameters.hpp"
#include <utility>

namespace mtlpm::generator
{
class Generator
{
  public:
    explicit Generator(WorkloadParameters aWorkloadParameters)
        : theWorkloadParameters{std::move(aWorkloadParameters)}
    {
    }

    [[nodiscard]] auto generateWorkload(Seed aSeed) const -> Workload;

  private:
    WorkloadParameters theWorkloadParameters;
};

} // namespace mtlpm::generator
