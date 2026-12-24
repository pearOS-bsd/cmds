/* SPDX-License-Identifier: BSD-2-Clause.  Ours.  The I/O policy type of HFS case sensitivity, not in the SDK nor in xnu's published sys/resource.h:
 * macOS 26.7's /usr/sbin/taskpolicy calls setiopolicy_np(1, IOPOL_SCOPE_PROCESS, 1) for it (otool). */
#pragma once
#include <sys/resource.h>
#define IOPOL_TYPE_VFS_HFS_CASE_SENSITIVITY 1
#define IOPOL_VFS_HFS_CASE_SENSITIVITY_DEFAULT 0
#define IOPOL_VFS_HFS_CASE_SENSITIVITY_FORCE_CASE_SENSITIVE 1
/* posix_spawnattr_set_darwin_role_np: macOS 26.7's taskpolicy passes 2 for the UI role. */
#define PRIO_DARWIN_ROLE_UI 2
