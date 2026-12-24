/* SPDX-License-Identifier: BSD-2-Clause.  Ours: <os/variant_private.h> with the questions the tools ask.  pearOS is never an internal or recovery build. */
#pragma once
#include <stdbool.h>
#define os_variant_has_internal_content(x) (false)
#define os_variant_has_internal_diagnostics(x) (false)
#define os_variant_allows_internal_security_policies(x) (false)
#define os_variant_is_recovery(x) (false)
#define os_variant_is_darwinos(x) (false)
#define os_variant_is_basesystem(x) (false)
