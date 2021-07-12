// SPDX-FileCopyrightText: Copyright 2012 Intel Corporation
// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include <stdbool.h>
#include <stdlib.h>
#include <gbm.h>
#include <xf86drm.h>

#undef linux

#include "wegl_platform.h"
#include "wcore_util.h"

struct wgbm_platform {
    struct wegl_platform wegl;

    struct {
        void *handle;

        struct gbm_device *(*create_device)(int fd);
        int (*device_get_fd)(struct gbm_device *dev);
        void (*device_destroy)(struct gbm_device *dev);
        struct gbm_surface *(*surface_create)(struct gbm_device *gbm,
                                              uint32_t width,
                                              uint32_t height,
                                              uint32_t format,
                                              uint32_t flags);

        void (*surface_destroy)(struct gbm_surface *surface);
        struct gbm_bo *(*surface_lock_front_buffer)(struct gbm_surface *surface);

        void (*surface_release_buffer)(struct gbm_surface *surface,
                                       struct gbm_bo *bo);
        // Optional
        struct gbm_surface *(*surface_create_with_modifiers)(
            struct gbm_device *gbm,
            uint32_t width,
            uint32_t height,
            uint32_t format,
            const uint64_t *modifiers,
            const unsigned int count);
    } gbm;

    struct {
        void *handle;

        int (*GetDevices2)(uint32_t flags, drmDevicePtr devices[],
                           int max_devices);

        void (*FreeDevices)(drmDevicePtr devices[], int count);
    } drm;
};

DEFINE_CONTAINER_CAST_FUNC(wgbm_platform,
                           struct wgbm_platform,
                           struct wegl_platform,
                           wegl)

struct wcore_platform *
wgbm_platform_create(void);
