/* SPDX-License-Identifier: BSD-2-Clause.  Ours.  libsysmon's <sysmon.h> is not published.  The functions are exported by libsysmon.dylib (libsysmon.tbd in
 * the SDK); the types follow how adv_cmds/pkill uses them; the numbers are the arguments macOS 26.7's own /usr/bin/pkill passes (otool), in the
 * order of the calls in pkill.c. */
#pragma once
#include <sys/cdefs.h>
#include <stddef.h>
#include <stdint.h>
#include <xpc/xpc.h>
__BEGIN_DECLS
typedef struct sysmon_request *sysmon_request_t;
typedef struct sysmon_table *sysmon_table_t;
typedef struct sysmon_row *sysmon_row_t;
#define SYSMON_REQUEST_TYPE_PROCESS 1
#define SYSMON_ATTR_PROC_FLAGS 1
#define SYSMON_ATTR_PROC_PID 4
#define SYSMON_ATTR_PROC_PPID 5
#define SYSMON_ATTR_PROC_UID 6
#define SYSMON_ATTR_PROC_RUID 8
#define SYSMON_ATTR_PROC_RGID 9
#define SYSMON_ATTR_PROC_COMM 12
#define SYSMON_ATTR_PROC_PGID 15
#define SYSMON_ATTR_PROC_TDEV 17
#define SYSMON_ATTR_PROC_START 20
#define SYSMON_ATTR_PROC_ARGUMENTS 44
sysmon_request_t sysmon_request_create_with_error(int type, void (^handler)(sysmon_table_t table, const char *error_str));
void sysmon_request_add_attribute(sysmon_request_t request, int attribute);
void sysmon_request_execute(sysmon_request_t request);
sysmon_table_t sysmon_retain(sysmon_table_t table);
void sysmon_release(void *object);
size_t sysmon_table_get_count(sysmon_table_t table);
sysmon_row_t sysmon_table_get_row(sysmon_table_t table, size_t index);
xpc_object_t sysmon_row_get_value(sysmon_row_t row, int attribute);
__END_DECLS
