import sys
from pathlib import Path
root = Path(sys.argv[1]) / "unicorn-2.1.1/src"
mode = sys.argv[2]  # "sim" (instrumentation only) or "fix" (instrumentation + state fix)
def edit(rel, a, b, count=1):
    p = root / rel; s = p.read_text()
    assert s.count(a) >= count, (rel, a[:60])
    s = s.replace(a, b) if count == -1 else s.replace(a, b, count)
    p.write_text(s)
APPLE = "defined(__APPLE__) && defined(HAVE_PTHREAD_JIT_PROTECT) && defined(HAVE_SPRR) && (defined(__arm__) || defined(__aarch64__))"
# --- 1. one switch UC_APPLE_JIT; UC_JIT_SIM emulates the per-thread APRR state on any host (tests) ---
edit("qemu/include/tcg/tcg-apple-jit.h", "#if " + APPLE + "\n",
"""#if """ + APPLE + """
#define UC_APPLE_JIT 1
""")
edit("qemu/include/tcg/tcg-apple-jit.h", "#else /* defined(__aarch64__) && defined(CONFIG_DARWIN) */\n",
"""#elif defined(UC_JIT_SIM)
/* Test build: emulates the per-thread JIT write protection of Apple Silicon. Executing generated code
   while the thread is writable, or writing code while it is executable, calls uc_jit_sim_fault(). */
#define UC_APPLE_JIT 1
#include <stdbool.h>
extern __thread int uc_jit_sim_executable;
void uc_jit_sim_fault(const char *what);
static inline void jit_write_protect(int enabled)
{
    uc_jit_sim_executable = enabled ? 1 : 0;
}
__attribute__((unused)) static inline bool thread_executable(void)
{
    return uc_jit_sim_executable == 1;
}
__attribute__((unused)) static inline bool thread_writeable(void)
{
    return uc_jit_sim_executable == 0;
}
#define JIT_CALLBACK_GUARD(x)                       \\
{                                                   \\
    bool executable = uc->current_executable;       \\
    x;                                              \\
    if (executable != thread_executable()) {        \\
        jit_write_protect(executable);              \\
    }                                               \\
}
#define JIT_CALLBACK_GUARD_VAR(var, x)                  \\
{                                                       \\
    bool executable = uc->current_executable;           \\
    var = x;                                            \\
    if (executable != thread_executable()) {            \\
        jit_write_protect(executable);                  \\
    }                                                   \\
}
#else /* defined(__aarch64__) && defined(CONFIG_DARWIN) */
""")
edit("uc.c", "#if defined(__APPLE__) && defined(HAVE_PTHREAD_JIT_PROTECT) &&                 \\\n    defined(HAVE_SPRR) && (defined(__arm__) || defined(__aarch64__))\nstatic void save_jit_state",
     "#if defined(UC_APPLE_JIT)\nstatic void save_jit_state")
edit("qemu/accel/tcg/translate-all.c", "#if " + APPLE + "\nstatic bool tb_exec_is_locked", "#if defined(UC_APPLE_JIT)\nstatic bool tb_exec_is_locked")
edit("qemu/accel/tcg/translate-all.c", "#ifdef HAVE_PTHREAD_JIT_PROTECT\n    tb_exec_unlock(cpu->uc);\n#endif",
     "#if defined(HAVE_PTHREAD_JIT_PROTECT) || defined(UC_JIT_SIM)\n    tb_exec_unlock(cpu->uc);\n#endif\n#ifdef UC_JIT_SIM\n    if (!thread_writeable()) {\n        uc_jit_sim_fault(\"code generation while the thread is executable\");\n    }\n#endif")
edit("qemu/accel/tcg/cpu-exec.c", "    tb_exec_lock(cpu->uc);\n    ret = tcg_qemu_tb_exec(env, tb_ptr);",
     "    tb_exec_lock(cpu->uc);\n#ifdef UC_JIT_SIM\n    if (!thread_executable()) {\n        uc_jit_sim_fault(\"executing generated code while the thread is writable\");\n    }\n#endif\n    ret = tcg_qemu_tb_exec(env, tb_ptr);")
edit("uc.c", "static void clear_deleted_hooks(uc_engine *uc);",
     "#ifdef UC_JIT_SIM\n__thread int uc_jit_sim_executable = 1;\n#endif\nstatic void clear_deleted_hooks(uc_engine *uc);")
if mode == "fix":
    # --- 2. the fix: never trust the cached per-engine state, compare with the thread's real state and keep
    #        uc->current_executable equal to it after every change ---
    edit("qemu/include/tcg/tcg-apple-jit.h", """    bool executable = uc->current_executable;       \\
    assert (executable == thread_executable());     \\
    x;                                              \\
    if (executable != thread_executable()) {        \\
        jit_write_protect(executable);              \\
    }                                               \\
}""", """    bool executable = uc->current_executable;       \\
    x;                                              \\
    if (executable != thread_executable()) {        \\
        jit_write_protect(executable);              \\
    }                                               \\
    uc->current_executable = executable;            \\
}""")
    edit("qemu/include/tcg/tcg-apple-jit.h", """    bool executable = uc->current_executable;           \\
    assert (executable == thread_executable());         \\
    var = x;                                            \\
    if (executable != thread_executable()) {            \\
        jit_write_protect(executable);                  \\
    }                                                   \\
}""", """    bool executable = uc->current_executable;           \\
    var = x;                                            \\
    if (executable != thread_executable()) {            \\
        jit_write_protect(executable);                  \\
    }                                                   \\
    uc->current_executable = executable;                \\
}""")
    # same for the simulation guards
    edit("qemu/include/tcg/tcg-apple-jit.h", """    x;                                              \\
    if (executable != thread_executable()) {        \\
        jit_write_protect(executable);              \\
    }                                               \\
}
#define JIT_CALLBACK_GUARD_VAR""", """    x;                                              \\
    if (executable != thread_executable()) {        \\
        jit_write_protect(executable);              \\
    }                                               \\
    uc->current_executable = executable;            \\
}
#define JIT_CALLBACK_GUARD_VAR""")
    edit("qemu/include/tcg/tcg-apple-jit.h", """    var = x;                                            \\
    if (executable != thread_executable()) {            \\
        jit_write_protect(executable);                  \\
    }                                                   \\
}
#else /* defined(__aarch64__) && defined(CONFIG_DARWIN) */""", """    var = x;                                            \\
    if (executable != thread_executable()) {            \\
        jit_write_protect(executable);                  \\
    }                                                   \\
    uc->current_executable = executable;                \\
}
#else /* defined(__aarch64__) && defined(CONFIG_DARWIN) */""")
    edit("qemu/accel/tcg/translate-all.c", """static void tb_exec_change(struct uc_struct *uc, bool executable)
{
    assert(uc->current_executable == thread_executable());
    if (uc->current_executable != executable) {
        jit_write_protect(executable);
        uc->current_executable = executable;
        assert(
            executable == thread_executable()
        );
    }
}""", """static void tb_exec_change(struct uc_struct *uc, bool executable)
{
    /* The JIT write protection is per thread and other code on the thread (a nested uc_emu_start, a
       hook, another Unicorn engine) can change it: check the real state, not the cached one. */
    if (thread_executable() != executable) {
        jit_write_protect(executable);
    }
    uc->current_executable = executable;
}""")
    edit("uc.c", """        assert(uc->current_executable == thread_executable());
        if (uc->current_executable != uc->thread_executable_entry) {
            if (uc->thread_executable_entry) {
                jit_write_protect(true);
            } else {
                jit_write_protect(false);
            }
        }""", """        if (thread_executable() != uc->thread_executable_entry) {
            jit_write_protect(uc->thread_executable_entry);
        }
        uc->current_executable = uc->thread_executable_entry;""")
    # uc_emu_stop may be called from another thread (documented use: timeouts). It runs no code, so it must
    # not save/restore the calling thread's JIT state or touch the (non-atomic) nesting counter of the engine.
    edit("uc.c", """uc_err uc_emu_stop(uc_engine *uc)
{
    UC_INIT(uc);
    uc->stop_request = true;
    uc_err err = break_translation_loop(uc);
    restore_jit_state(uc);
    return err;
}""", """uc_err uc_emu_stop(uc_engine *uc)
{
    if (unlikely(!uc->init_done)) {
        return UC_ERR_OK;
    }
    uc->stop_request = true;
    return break_translation_loop(uc);
}""")
print("patched", mode)
