// SPDX-FileCopyrightText: Copyright 2015 Emil Velikov
// SPDX-License-Identifier: BSD-2-Clause

/// @file
/// @brief Wrappers for Wayland-client functions
///
/// Many of the wayland functions are defined as static inline within the
/// public headers. In order to avoid the static(link-time) dependency, we
/// provide the required symbols with this file.
///
/// This is achieved by declaring wrapper functions, around which we define the
/// needed (base) wayland ones. After that we include the public header, at
/// which point the pre-processor/compiler will use our defines.
///
/// Each wrapper is initialised via dlsym to retrieve the relevant symbol from
/// the library libwayland-client.so.0


#include <stdbool.h>
#include <dlfcn.h>

#include "wcore_error.h"

#include "wayland_wrapper.h"

// dlopen handle for libwayland-client.so.0
static void *dl_wl_client;

static const char *libwl_client_filename = "libwayland-client.so.0";

#define WAFFLE_WAYLAND_SYM(rc, fn, params) \
    pfn_##fn wfl_##fn = NULL;
#include "wayland_sym.h"
#undef WAFFLE_WAYLAND_SYM

bool
wayland_wrapper_teardown(void)
{
    bool ok = true;
    int error;

    if (dl_wl_client) {
        error = dlclose(dl_wl_client);
        if (error) {
            ok &= false;
            wcore_errorf(WAFFLE_ERROR_UNKNOWN,
                         "dlclose(\"%s\") failed: %s",
                         libwl_client_filename, dlerror());
        }
    }

    return ok;
}

// On failure the caller of wayland_wrapper_init will trigger it's own
// destruction which will execute wayland_wrapper_teardown.
bool
wayland_wrapper_init(void)
{
    dl_wl_client = dlopen(libwl_client_filename, RTLD_LAZY | RTLD_LOCAL);
    if (!dl_wl_client) {
        wcore_errorf(WAFFLE_ERROR_FATAL,
                     "dlopen(\"%s\") failed: %s",
                     libwl_client_filename, dlerror());
        return false;
    }

#define WAFFLE_WAYLAND_SYM(rc, fn, params)                                     \
    wfl_##fn = (pfn_##fn)dlsym(dl_wl_client, #fn);                             \
    if (!wfl_##fn) {                                                           \
        wcore_errorf(WAFFLE_ERROR_FATAL, "dlsym(\"%s\", \"%s\") failed: %s",   \
                     libwl_client_filename, #fn, dlerror());                   \
        return false;                                                          \
    }
#include "wayland_sym.h"
#undef WAFFLE_WAYLAND_SYM

    return true;
}
