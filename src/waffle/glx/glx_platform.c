// SPDX-FileCopyrightText: Copyright 2012 Intel Corporation
// SPDX-License-Identifier: BSD-2-Clause

#include <dlfcn.h>
#include <stdlib.h>

#include "wcore_error.h"

#include "posix_platform.h"

#include "glx_config.h"
#include "glx_context.h"
#include "glx_display.h"
#include "glx_platform.h"
#include "glx_window.h"
#include "glx_wrappers.h"

static const char *libGL_filename = "libGL.so.1";

static const struct wcore_platform_vtbl glx_platform_vtbl;

static bool
glx_platform_destroy(struct wcore_platform *wc_self)
{
    struct glx_platform *self = glx_platform(wc_self);
    bool ok = true;

    if (self->glx.handle) {
        if (dlclose(self->glx.handle)) {
            ok &= false;
            wcore_errorf(WAFFLE_ERROR_UNKNOWN,
                         "dlclose(\"%s\") failed: %s",
                         libGL_filename, dlerror());
        }
    }

    posix_platform_teardown(wc_self);
    free(self);
    return ok;
}

struct wcore_platform*
glx_platform_create(void)
{
    static const char *const dso_names[] = {
        "libGL.so.1",
        "libGLESv1_CM.so.1",
        "libGLESv2.so.2",
    };
    struct glx_platform *self;

    self = wcore_calloc(sizeof(*self));
    if (self == NULL)
        return NULL;

    wcore_platform_init(&self->wcore);
    posix_platform_init(&self->wcore, dso_names);

    self->glx.handle = dlopen(libGL_filename, RTLD_LAZY | RTLD_LOCAL);
    if (!self->glx.handle) {
        wcore_errorf(WAFFLE_ERROR_FATAL,
                     "dlopen(\"%s\") failed: %s",
                     libGL_filename, dlerror());
        goto error;
    }

#define RETRIEVE_GLX_SYMBOL(function)                                          \
    self->glx.function = dlsym(self->glx.handle, "glX" #function);             \
    if (!self->glx.function) {                                                 \
        wcore_errorf(WAFFLE_ERROR_FATAL, "dlsym(\"%s\", \"%s\") failed: %s",   \
                     libGL_filename, "glX" #function, dlerror());              \
        goto error;                                                            \
    }

    RETRIEVE_GLX_SYMBOL(CreateNewContext);
    RETRIEVE_GLX_SYMBOL(DestroyContext);
    RETRIEVE_GLX_SYMBOL(MakeCurrent);

    RETRIEVE_GLX_SYMBOL(QueryExtensionsString);
    RETRIEVE_GLX_SYMBOL(GetProcAddress);

    RETRIEVE_GLX_SYMBOL(GetVisualFromFBConfig);
    RETRIEVE_GLX_SYMBOL(GetFBConfigAttrib);
    RETRIEVE_GLX_SYMBOL(ChooseFBConfig);

    RETRIEVE_GLX_SYMBOL(SwapBuffers);

#define RETRIEVE_GLX_SYMBOL_OPTIONAL(function)                                 \
    self->glx.function =                                                       \
        (__typeof__(self->glx.function))self->glx.GetProcAddress(              \
            (const uint8_t *)"glX" #function);

    RETRIEVE_GLX_SYMBOL_OPTIONAL(CreateContextAttribsARB);

#undef RETRIEVE_GLX_SYMBOL_OPTIONAL
#undef RETRIEVE_GLX_SYMBOL

    self->wcore.vtbl = &glx_platform_vtbl;
    return &self->wcore;

error:
    glx_platform_destroy(&self->wcore);
    return NULL;
}

static bool
glx_platform_make_current(struct wcore_platform *wc_self,
                          struct wcore_display *wc_dpy,
                          struct wcore_window *wc_window,
                          struct wcore_context *wc_ctx)
{
    struct glx_platform *self = glx_platform(wc_self);
    Display *dpy = glx_display(wc_dpy)->x11.xlib;
    GLXDrawable win = wc_window ? glx_window(wc_window)->x11.xcb : 0;
    GLXContext ctx = wc_ctx ? glx_context(wc_ctx)->glx : NULL;
    bool ok;

    ok = wrapped_glXMakeCurrent(self, dpy, win, ctx);
    if (!ok) {
        wcore_errorf(WAFFLE_ERROR_UNKNOWN, "%s() failed", "glXMakeCurrent");
    }

    return ok;
}

static void*
glx_platform_get_proc_address(struct wcore_platform *wc_self,
                              const char *name)
{
    struct glx_platform *self = glx_platform(wc_self);
    return self->glx.GetProcAddress((const GLubyte *)name);
}

static const struct wcore_platform_vtbl glx_platform_vtbl = {
    .destroy = glx_platform_destroy,

    .make_current = glx_platform_make_current,
    .get_proc_address = glx_platform_get_proc_address,
    .dl_can_open = posix_platform_can_dlopen,
    .dl_sym = posix_platform_dlsym,

    .display = {
        .connect = glx_display_connect,
        .destroy = glx_display_destroy,
        .supports_context_api = glx_display_supports_context_api,
        .get_native = glx_display_get_native,
    },

    .config = {
        .choose = glx_config_choose,
        .destroy = glx_config_destroy,
        .get_native = glx_config_get_native,
    },

    .context = {
        .create = glx_context_create,
        .destroy = glx_context_destroy,
        .get_native = glx_context_get_native,
    },

    .window = {
        .create = glx_window_create,
        .destroy = glx_window_destroy,
        .show = glx_window_show,
        .resize = glx_window_resize,
        .swap_buffers = glx_window_swap_buffers,
        .get_native = glx_window_get_native,
    },
};
