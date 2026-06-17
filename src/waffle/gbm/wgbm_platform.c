// SPDX-FileCopyrightText: Copyright 2012 Intel Corporation
// SPDX-License-Identifier: BSD-2-Clause

#include <dlfcn.h>
#include <stdlib.h>

#include "wcore_error.h"

#include "posix_platform.h"

#include "wegl_config.h"
#include "wegl_context.h"
#include "wegl_platform.h"
#include "wegl_util.h"

#include "wgbm_config.h"
#include "wgbm_display.h"
#include "wgbm_platform.h"
#include "wgbm_window.h"

static const char *libgbm_filename = "libgbm.so.1";
static const char *libdrm_filename = "libdrm.so.2";

static const struct wcore_platform_vtbl wgbm_platform_vtbl;

static bool
wgbm_platform_destroy(struct wcore_platform *wc_self)
{
    struct wgbm_platform *self = wgbm_platform(wegl_platform(wc_self));
    bool ok = true;

    if (self->drm.handle) {
        if (dlclose(self->drm.handle)) {
            ok = false;
            wcore_errorf(WAFFLE_ERROR_UNKNOWN,
                         "dlclose(\"%s\") failed: %s",
                         libdrm_filename, dlerror());
        }
    }

    if (self->gbm.handle) {
        if (dlclose(self->gbm.handle)) {
            ok &= false;
            wcore_errorf(WAFFLE_ERROR_UNKNOWN,
                         "dlclose(\"%s\") failed: %s",
                         libgbm_filename, dlerror());
        }
    }

    ok &= wegl_platform_teardown(&self->wegl);

    free(self);
    return ok;
}

struct wcore_platform *
wgbm_platform_create(void)
{
    struct wgbm_platform *self = wcore_calloc(sizeof(*self));
    if (self == NULL)
        return NULL;

    if (!wegl_platform_init(&self->wegl, EGL_PLATFORM_GBM_KHR))
        goto error;

    self->gbm.handle = dlopen(libgbm_filename, RTLD_LAZY | RTLD_LOCAL);
    if (!self->gbm.handle) {
        wcore_errorf(WAFFLE_ERROR_FATAL,
                     "dlopen(\"%s\") failed: %s",
                     libgbm_filename, dlerror());
        goto error;
    }

#define RETRIEVE_GBM_SYMBOL(function)                                          \
    self->gbm.function = dlsym(self->gbm.handle, "gbm_" #function);            \
    if (!self->gbm.function) {                                                 \
        wcore_errorf(WAFFLE_ERROR_FATAL, "dlsym(\"%s\", \"%s\") failed: %s",   \
                     libgbm_filename, "gbm_" #function, dlerror());            \
        goto error;                                                            \
    }

    RETRIEVE_GBM_SYMBOL(create_device);
    RETRIEVE_GBM_SYMBOL(device_get_fd);
    RETRIEVE_GBM_SYMBOL(device_destroy);
    RETRIEVE_GBM_SYMBOL(surface_create);
    RETRIEVE_GBM_SYMBOL(surface_destroy);
    RETRIEVE_GBM_SYMBOL(surface_lock_front_buffer);
    RETRIEVE_GBM_SYMBOL(surface_release_buffer);

#define RETRIEVE_GBM_SYMBOL_OPTIONAL(function)                                 \
    self->gbm.function = dlsym(self->gbm.handle, "gbm_" #function);

    RETRIEVE_GBM_SYMBOL_OPTIONAL(surface_create_with_modifiers);

#undef RETRIEVE_GBM_SYMBOL_OPTIONAL
#undef RETRIEVE_GBM_SYMBOL

    self->drm.handle = dlopen(libdrm_filename, RTLD_LAZY | RTLD_LOCAL);
    if (!self->drm.handle) {
        wcore_errorf(WAFFLE_ERROR_FATAL,
                     "dlopen(\"%s\") failed: %s",
                     libdrm_filename, dlerror());
        goto error;
    }

#define RETRIEVE_DRM_SYMBOL(function)                                  \
    self->drm.function = dlsym(self->drm.handle, "drm" #function);     \
    if (!self->drm.function) {                                         \
        wcore_errorf(WAFFLE_ERROR_FATAL,                               \
                     "dlsym(\"%s\", \"%s\") failed: %s",               \
                     libdrm_filename, "drm" #function, dlerror());     \
        goto error;                                                    \
    }

    RETRIEVE_DRM_SYMBOL(GetDevices2);
    RETRIEVE_DRM_SYMBOL(FreeDevices);
#undef RETRIEVE_DRM_SYMBOL

    self->wegl.wcore.vtbl = &wgbm_platform_vtbl;
    return &self->wegl.wcore;

error:
    wgbm_platform_destroy(&self->wegl.wcore);
    return NULL;
}

static union waffle_native_context*
wgbm_context_get_native(struct wcore_context *wc_ctx)
{
    struct wgbm_display *dpy = wgbm_display(wegl_display(wc_ctx->display));
    struct wegl_context *ctx = wegl_context(wc_ctx);
    union waffle_native_context *n_ctx;

    WCORE_CREATE_NATIVE_UNION(n_ctx, gbm);
    if (!n_ctx)
        return NULL;

    wgbm_display_fill_native(dpy, &n_ctx->gbm->display);
    n_ctx->gbm->egl_context = ctx->egl;

    return n_ctx;
}

static const struct wcore_platform_vtbl wgbm_platform_vtbl = {
    .destroy = wgbm_platform_destroy,

    .make_current = wegl_make_current,
    .get_proc_address = wegl_get_proc_address,
    .dl_can_open = posix_platform_can_dlopen,
    .dl_sym = posix_platform_dlsym,

    .display = {
        .connect = wgbm_display_connect,
        .destroy = wgbm_display_destroy,
        .supports_context_api = wegl_display_supports_context_api,
        .get_native = wgbm_display_get_native,
    },

    .config = {
        .choose = wegl_config_choose,
        .destroy = wegl_config_destroy,
        .get_native = wgbm_config_get_native,
    },

    .context = {
        .create = wegl_context_create,
        .destroy = wegl_context_destroy,
        .get_native = wgbm_context_get_native,
    },

    .window = {
        .create = wgbm_window_create,
        .destroy = wgbm_window_destroy,
        .show = wgbm_window_show,
        .swap_buffers = wgbm_window_swap_buffers,
        .resize = wgbm_window_resize,
        .get_native = wgbm_window_get_native,
    },
};
