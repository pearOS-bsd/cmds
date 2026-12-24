/* SPDX-License-Identifier: BSD-2-Clause.  Ours.  Headers of Apple's open projects name the bridgeos platform, which the public SDK's Availability
 * macros do not know: define it as they would. */
#pragma once
#include <Availability.h>
#define __API_AVAILABLE_PLATFORM_bridgeos(x) macos,introduced=10.0
#define __API_UNAVAILABLE_PLATFORM_bridgeos macos,introduced=10.0
