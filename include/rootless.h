/* SPDX-License-Identifier: BSD-2-Clause.  Ours.  <rootless.h> is private; shell_cmds/su uses one call of libsystem (libsystem_sandbox), whose
 * result it switches on: 0 not restricted, 1 restricted, anything else is an error (su/su.c around line 825). */
#pragma once
int rootless_restricted_environment(void);
