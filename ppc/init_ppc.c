/*
 * Copyright (C) 2026 Lubos Dolezel
 *
 * The initializer of the ppc slice of libSystem (init.c has the full sequence of the others).
 *
 * It runs the initializers of the libraries that have a ppc build, in the order init.c runs them:
 * libsystem_kernel, then libsystem_platform. libsystem_c, libsystem_m, libsystem_malloc, libsystem_pthread
 * and libunwind are re-exported already, but their initializers (and the rest of the sequence: libkeymgr, libdyld)
 * are not run yet: they need the dyld and emulator side (thread specific data, comm page) to be decided.
 */
#include <stddef.h>
#include <_libkernel_init.h>

extern void __libplatform_init(void *future_use, const char *envp[], const char *apple[],
    const struct ProgramVars *vars);

__attribute__((constructor))
static void
libSystem_initializer(int argc, const char *argv[], const char *envp[], const char *apple[],
    const struct ProgramVars *vars)
{
	/* No libc, libpthread or dyld to hand to libsystem_kernel yet: every optional entry is NULL. */
	static const struct _libkernel_functions libkernel_funcs = {
		.version = 4,
	};

	__libkernel_init(&libkernel_funcs, envp, apple, vars);
	__libplatform_init(NULL, envp, apple, vars);
}
