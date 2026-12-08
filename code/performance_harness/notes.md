# Performance harness

## Runs
- Separate executable, not gtest.
- One process run = one structure, one experiment, one seed.
- Single-threaded for now; the design must allow multi-threading later.
- Phases: generate workload (not measured) → setup (initial tenants) → operations (measured).
- No metric covers workload generation.
- Results dump to a file: a stub function for now, implemented later.

| Mode | Metrics |
|---|---|
| Throughput | throughput, cache misses |
| Latency | latency, memory |

## Throughput

**Reported**
- Throughput over the operation loop.

**Collected**
- Throughput mode.

**Method**
- Clock read once before and once after the operation loop.

**Caveats**
- None.

**Checks**
- None.

**Rejected**
- None.

**Open**
- None.

## Latency

**Reported**
- Burst latency: time to look up one burst; reported as burst latency, not per-lookup latency.
- Per burst and per operation kind (excluding lookup): p50, p99.
- Stated with the results: burst size, timer overhead.

**Collected**
- Latency mode.
- Warm-up: the first N bursts are discarded (N a named constant).

**Method**
- Lookups timed in bursts, one timestamp per burst boundary; every other operation timed individually.
- Bursts contain only lookups; other operations run between bursts.
- Burst size is a named constant (32: DPDK, OVS-DPDK).
- Timer: TSC (`rdtscp` + `lfence`); timer overhead measured.
- TSC → ns: ratio of TSC and `steady_clock` deltas between the start and end of the operation loop.
- Raw samples in a preallocated buffer; percentiles computed afterwards.
- Lookup results are consumed so the compiler cannot remove the lookups; within a burst the CPU may overlap lookups, across burst boundaries it may not (fences).

**Caveats**
- Update latency includes memory-counting overhead (accepted) and reclamation work done by the writer (what we want).

**Checks**
- None.

**Rejected**
- Per-lookup timing: on the test machine a fenced TSC read costs ~36 ns at 10 ns resolution, against expected lookups of 20–150 ns. Subtracting it is not feasible: its cost is not constant, and the noise of a general-purpose OS can only be removed with a dedicated OS (as Poptrie did), which is out of scope.
- Cycle counts via `rdpmc`: results are wanted in ns.
- Inferring per-lookup latency from burst samples by assuming normality: 32 samples are too few for the CLT, and latencies are multimodal (L1, L2, L3, DRAM hits), not normal.
- Repeating lookups for more samples: averages out the p99 being measured.
- Wall-time check (sum of all samples ≈ operation-loop wall time): the harness does untimed work between windows (storing samples, consuming results, fences), so a gap exists by design and any tolerance would be arbitrary.

**Open**
- None.

## Memory

**Reported**
- Bytes requested from allocators, per category: lookup state and writer state.
- Per category: after setup and peak across all operations

**Collected**
- Latency mode only, read outside the timed windows: after setup, after operations.
- Throughput mode uses the uncounted policies.

**Method**
- Each structure receives two policies (lookup, writer) as template parameters. Each policy wraps any underlying allocator, and is either counting or uncounted.
- Each counter tracks live bytes and their maximum; the peak is read at the end.
- Structures choose the underlying allocator per use: `new` by default, a custom allocator (e.g. buddy) where needed.
- Custom allocators contain no counting.
- All of a structure's allocations go through its policies.
- Reclamation frees through the allocator (deleter and size per retired entry). 
- Only the writer frees.

**Caveats**
- Allocator overhead is not counted: per-allocation headers, rounding to size classes or powers of two, fragmentation.
- Regions custom allocators take directly from the OS (`mmap`) are not counted.
- Allocations not routed through the policies are not counted. (implementation bug, no way to detect)
- Retired memory may wait while the writer is idle.

**Checks**
- After destruction, each category's counter is 0.

**Rejected**
- Global `operator new` hook as a check (lookup + writer = hook total): custom allocators reserve large regions up front (e.g. Poptrie's buddy region) and use only part of them, so the totals cannot match.
- Structures self-reporting their memory: puts measuring work on the implementations. Policies keep it outside them, and uncounted policies add no overhead.

**Open**
- None.

## Cache misses

**Reported**
- Counts over the operation loop of:
  - `cycles`
  - `instructions`
  - `ls_dmnd_fills_from_sys.all` (L1d demand misses)
  - `ls_dmnd_fills_from_sys.local_ccx` (L3 hits)
  - `ls_dmnd_fills_from_sys.dram_io_near` (L3 misses)
  - `ls_l1_d_tlb_miss.all_l2_miss` (page walks)

**Collected**
- Throughput mode only.
- Group enabled once before the operation loop and disabled once after.

**Method**
- Raw `perf_event_open` syscall, one event group.
- Preferred: 9 events. Zen 4 has 6 counters, so one group of 6 is used.
- The design must make switching to two groups measured in two runs (all 9 events) simple.

**Caveats**
- Left out: `ls_dispatch.ld_dispatch` (L1d accesses), `ls_dmnd_fills_from_sys.local_l2` (L2 hits; ≈ all − local_ccx − dram_io_near), `ls_l1_d_tlb_miss.all` (L1 dTLB misses).

**Checks**
- Fail loudly if the group was not fully scheduled.
- Validation microbenchmark: pointer chase over arrays sized for L2, L3 and DRAM, to check the events count what we assume.

**Rejected**
- perf-cpp: the raw syscall is used so it is understood fully.

**Open**
- Where the validation microbenchmark lives.

## Deferred
- Second machine's CPU (native Linux with powerful CPU)
- WSL or native Linux for the final numbers
- Buddy region ownership: process-wide singleton or one per structure.
