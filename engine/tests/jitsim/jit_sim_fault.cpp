// Fault hook of the Unicorn test build with UC_JIT_SIM (emulated Apple-Silicon per-thread JIT write
// protection). On a Mac each of these is an Instruction Abort / data abort (SIGBUS) in the JIT region.
#include <atomic>
#include <cstdio>
#include <cstdlib>
std::atomic<long> g_jitSimFaults{ 0 };
extern "C" void uc_jit_sim_fault(const char* what)
{
    if (g_jitSimFaults.fetch_add(1) < 5)
        std::fprintf(stderr, "JIT-SIM FAULT: %s\n", what);
    if (std::getenv("JIT_SIM_ABORT"))
        std::abort();
}
