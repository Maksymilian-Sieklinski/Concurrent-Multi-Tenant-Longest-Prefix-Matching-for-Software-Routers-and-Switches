#include "generator/generator.hpp"
#include "core/shared_types.hpp"
#include "generator/workload.hpp"
#include "generator/workload_builder.hpp"

namespace mtlpm::generator
{

auto Generator::generateWorkload(Seed aSeed) const -> Workload
{
    return WorkloadBuilder{theWorkloadParameters.get(), aSeed}.build();
}

} // namespace mtlpm::generator
