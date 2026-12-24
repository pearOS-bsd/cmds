/* SPDX-License-Identifier: BSD-2-Clause.  Ours.  Apple's private <SoftLinking/SoftLinking.h>: the two macros shell_cmds/su uses.  A library is opened
 * with dlopen when first asked for and a function is looked up once; is<lib><fn>Available() answers whether both worked. */
#pragma once
#include <dlfcn.h>
#include <stdbool.h>
#include <stddef.h>
#define SOFT_LINK_DYLIB(lib) \
	static void *lib##Handle(void) { static void *h; static int done; \
		if (!done) { h = dlopen("/usr/lib/" #lib ".dylib", RTLD_LAZY); done = 1; } return h; }
#define SOFT_LINK_FUNCTION(lib, fn, softfn, ret, params, args) \
	static ret (*softfn##_ptr) params; \
	__attribute__((unused)) static bool is##lib##fn##Available(void) { \
		if (!softfn##_ptr && lib##Handle()) *(void **)&softfn##_ptr = dlsym(lib##Handle(), #fn); \
		return softfn##_ptr != NULL; } \
	static ret softfn params { if (is##lib##fn##Available()) softfn##_ptr args; }
