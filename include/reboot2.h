/* SPDX-License-Identifier: BSD-2-Clause.  Ours.  <reboot2.h>: liblaunch's published one (launchd-842, Apache 2.0) has reboot2 only; the reboot(8) and
 * shutdown(8) of macOS 26 call reboot3(howto), which libxpc exports and which returns 0 on success. */
#pragma once
#include <sys/cdefs.h>
#include <sys/reboot.h>
#include <stdint.h>
__BEGIN_DECLS
#define RB2_FULLREBOOT 0x8000000000000000llu
void *reboot2(uint64_t flags);
int reboot3(uint64_t flags);
__END_DECLS
