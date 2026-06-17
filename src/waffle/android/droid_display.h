// SPDX-FileCopyrightText: Copyright 2012 Intel Corporation
// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "wegl_display.h"

struct droid_surfaceflinger_container;

struct droid_display {
    /// Used by droid_surfaceflinger.cpp.
    struct droid_surfaceflinger_container *pSFContainer;
    struct wegl_display wegl;
};

DEFINE_CONTAINER_CAST_FUNC(droid_display,
                           struct droid_display,
                           struct wegl_display,
                           wegl)

struct wcore_display*
droid_display_connect(struct wcore_platform *wc_plat,
                      const char *name);

bool
droid_display_disconnect(struct wcore_display *wc_self);
