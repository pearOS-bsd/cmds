/* SPDX-License-Identifier: BSD-2-Clause.  Ours: <apfs/apfs_fsctl.h> is not published.  Only what file_cmds/mtree needs; both values are read from macOS 26.7's
 * own /usr/sbin/mtree (otool: movl $0x40084a47 before fsctl, movzwl on the result). */
#pragma once
#include <sys/ioccom.h>
#include <stdint.h>
#define APFSIOC_GET_PURGEABLE_FILE_FLAGS _IOR('J', 71, uint64_t)
#define APFS_PURGEABLE_FLAGS_MASK 0xffff
/* the object id of an extended attribute that is a data stream (macOS' mtree: fsctl 0xc0104a35) */
struct xdstream_obj_id {
	const char *xdi_name;
	uint64_t xdi_xdtream_obj_id;
};
#define APFSIOC_XDSTREAM_OBJ_ID _IOWR('J', 53, struct xdstream_obj_id)
