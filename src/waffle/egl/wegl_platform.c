// SPDX-FileCopyrightText: Copyright 2014 Emil Velikov
// SPDX-License-Identifier: BSD-2-Clause

#define _POSIX_C_SOURCE 200112 // glib feature macro for unsetenv()

#include <assert.h>
#include <dlfcn.h>

#include "wcore_error.h"

#include "posix_platform.h"

#include "wegl_platform.h"

#ifdef WAFFLE_HAS_ANDROID
static const char *libEGL_filename = "libEGL.so";
#else
static const char *libEGL_filename = "libEGL.so.1";
#endif

static void
setup_env(const struct wegl_platform *self)
{
    switch (self->egl_platform) {
        case EGL_PLATFORM_ANDROID_KHR:
            // Don't set EGL_PLATFORM because I don't know the impact doing so
            // on Android. Does anything other than Mesa use it?
            break;
        case EGL_PLATFORM_GBM_KHR:
            setenv("EGL_PLATFORM", "drm", true);
            break;
        case EGL_PLATFORM_WAYLAND_KHR:
            setenv("EGL_PLATFORM", "wayland", true);
            break;
        case EGL_PLATFORM_X11_KHR:
            setenv("EGL_PLATFORM", "x11", true);
            break;
        case EGL_PLATFORM_SURFACELESS_MESA:
            setenv("EGL_PLATFORM", "surfaceless", true);
            break;
        default:
            assert(!"bad egl_platform enum");
            break;
    }
}

bool
wegl_platform_teardown(struct wegl_platform *self)
{
    bool ok = true;

    if (!wegl_platform_can_use_eglGetPlatformDisplay(self) &&
        !wegl_platform_can_use_eglGetPlatformDisplayEXT(self) &&
        self->egl_platform != EGL_PLATFORM_ANDROID_KHR) {
        unsetenv("EGL_PLATFORM");
    }

    if (self->egl.handle) {
        if (dlclose(self->egl.handle)) {
            ok = false;
            wcore_errorf(WAFFLE_ERROR_UNKNOWN,
                         "dlclose(\"%s\") failed: %s",
                         libEGL_filename, dlerror());
        }
    }

    posix_platform_teardown(&self->wcore);
    return ok;
}

bool
wegl_platform_init(struct wegl_platform *self, EGLenum egl_platform)
{
    static const char *const dso_names[] = {
        "libGL.so.1",
        "libGLESv1_CM.so.1",
        "libGLESv2.so.2",
    };
    bool ok = true;

    wcore_platform_init(&self->wcore);
    posix_platform_init(&self->wcore, dso_names);

    self->egl_platform = egl_platform;

    // Most Waffle platforms will call eglCreateWindowSurface.
    self->egl_surface_type_mask = EGL_WINDOW_BIT;

    self->egl.handle = dlopen(libEGL_filename, RTLD_LAZY | RTLD_LOCAL);
    if (!self->egl.handle) {
        wcore_errorf(WAFFLE_ERROR_FATAL,
                     "dlopen(\"%s\") failed: %s",
                     libEGL_filename, dlerror());
        ok = false;
        goto error;
    }

#define RETRIEVE_EGL_SYMBOL(function)                                          \
    self->egl.function = dlsym(self->egl.handle, "egl" #function);             \
    if (!self->egl.function) {                                                 \
        wcore_errorf(WAFFLE_ERROR_FATAL, "dlsym(\"%s\", \"%s\") failed: %s",   \
                     libEGL_filename, "egl" #function, dlerror());             \
        ok = false;                                                            \
        goto error;                                                            \
    }

    // Use eglGetProcAddress to get EGL 1.5 symbols, not dlsym, because the
    // EGL 1.5 spec requires that implementors support eglGetProcAddress for
    // all symbols.
    //
    // From the EGL 1.5 spec:
    //
    //   eglGetProcAddress may be queried for all EGL and client API functions
    //   supported by the implementation (whether those functions are
    //   extensions or not, and whether they are supported by the current
    //   client API context or not).
    //
    //   For functions that are queryable with eglGetProcAddress,
    //   implementations may choose to also export those functions statically
    //   from the object libraries implementing those functions. However,
    //   portable clients cannot rely on this behavior.
    //
#define RETRIEVE_EGL_SYMBOL_OPTIONAL(function)                                 \
    self->egl.function = (void *)self->egl.GetProcAddress("egl" #function);

    RETRIEVE_EGL_SYMBOL(MakeCurrent);
    RETRIEVE_EGL_SYMBOL(GetProcAddress);

    // display
    RETRIEVE_EGL_SYMBOL(GetDisplay);
    RETRIEVE_EGL_SYMBOL(Initialize);
    RETRIEVE_EGL_SYMBOL(QueryString);
    RETRIEVE_EGL_SYMBOL(GetError);
    RETRIEVE_EGL_SYMBOL(Terminate);

    // config
    RETRIEVE_EGL_SYMBOL(ChooseConfig);

    // context
    RETRIEVE_EGL_SYMBOL(BindAPI);
    RETRIEVE_EGL_SYMBOL(CreateContext);
    RETRIEVE_EGL_SYMBOL(DestroyContext);

    // window
    RETRIEVE_EGL_SYMBOL(GetConfigAttrib);
    RETRIEVE_EGL_SYMBOL(CreateWindowSurface);
    RETRIEVE_EGL_SYMBOL(CreatePbufferSurface);
    RETRIEVE_EGL_SYMBOL(DestroySurface);
    RETRIEVE_EGL_SYMBOL(SwapBuffers);

    // EGL 1.5
    RETRIEVE_EGL_SYMBOL_OPTIONAL(GetPlatformDisplay);

    // EGL_EXT_platform_display
    RETRIEVE_EGL_SYMBOL_OPTIONAL(GetPlatformDisplayEXT);

    // EGL_EXT_image_dma_buf_import_modifiers
    RETRIEVE_EGL_SYMBOL_OPTIONAL(QueryDmaBufFormatsEXT);
    RETRIEVE_EGL_SYMBOL_OPTIONAL(QueryDmaBufModifiersEXT);

#undef RETRIEVE_EGL_SYMBOL
#undef RETRIEVE_EGL_SYMBOL_OPTIONAL

    self->client_extensions =
        self->egl.QueryString(EGL_NO_DISPLAY, EGL_EXTENSIONS);

    if (!wegl_platform_can_use_eglGetPlatformDisplay(self) &&
        !wegl_platform_can_use_eglGetPlatformDisplayEXT(self)) {
        setup_env(self);
    }

error:
    // On failure the caller of wegl_platform_init will trigger it's own
    // destruction which will execute wegl_platform_teardown.
    return ok;
}

bool
wegl_platform_can_use_eglGetPlatformDisplay(const struct wegl_platform *plat)
{
    const char *ext;

    if (!plat->egl.GetPlatformDisplay)
        return false;

    switch (plat->egl_platform) {
        case EGL_PLATFORM_ANDROID_KHR:
            ext = "EGL_KHR_platform_android";
            break;
        case EGL_PLATFORM_GBM_KHR:
            ext = "EGL_KHR_platform_gbm";
            break;
        case EGL_PLATFORM_WAYLAND_KHR:
            ext = "EGL_KHR_platform_wayland";
            break;
        case EGL_PLATFORM_X11_KHR:
            ext = "EGL_KHR_platform_x11";
            break;
        case EGL_PLATFORM_SURFACELESS_MESA:
            ext = "EGL_MESA_platform_surfaceless";
            break;
        default:
            assert(!"bad egl_platform enum");
            return false;
    }

    return waffle_is_extension_in_string(plat->client_extensions, ext);
}

bool
wegl_platform_can_use_eglGetPlatformDisplayEXT(const struct wegl_platform *plat)
{
    const char *ext;

    if (!plat->egl.GetPlatformDisplayEXT)
        return false;

    switch (plat->egl_platform) {
        case EGL_PLATFORM_ANDROID_KHR:
            // There exist no Android extension for eglGetPlatformDisplayEXT.
            return false;
        case EGL_PLATFORM_GBM_KHR:
            ext = "EGL_MESA_platform_gbm";
            break;
        case EGL_PLATFORM_WAYLAND_KHR:
            ext = "EGL_EXT_platform_wayland";
            break;
        case EGL_PLATFORM_X11_KHR:
            ext = "EGL_EXT_platform_x11";
            break;
        case EGL_PLATFORM_SURFACELESS_MESA:
            ext = "EGL_MESA_platform_surfaceless";
            break;
        default:
            assert(!"bad egl_platform enum");
            return false;
    }

    return waffle_is_extension_in_string(plat->client_extensions, ext);
}
