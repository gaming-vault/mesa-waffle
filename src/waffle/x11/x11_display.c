// SPDX-FileCopyrightText: Copyright 2012 Intel Corporation
// SPDX-License-Identifier: BSD-2-Clause

#include <assert.h>

#include "wcore_error.h"

#include "x11_display.h"
#include "x11_wrappers.h"

static xcb_screen_t *
get_xcb_screen(const xcb_setup_t *setup, int screen)
{
    xcb_screen_iterator_t iter;

    iter = xcb_setup_roots_iterator(setup);
    for (; iter.rem; --screen, xcb_screen_next(&iter))
        if (screen == 0)
            return iter.data;

    return NULL;
}

bool
x11_display_init(struct x11_display *self, const char *name)
{
    self->xlib = wrapped_XOpenDisplay(name);
    if (!self->xlib) {
        wcore_errorf(WAFFLE_ERROR_UNKNOWN, "%s() failed", "XOpenDisplay");
        return false;
    }

    self->xcb = wrapped_XGetXCBConnection(self->xlib);
    if (!self->xcb) {
        wcore_errorf(WAFFLE_ERROR_UNKNOWN, "%s() failed", "XGetXCBConnection");
        goto error;
    }

    self->screen = DefaultScreen(self->xlib);

    const xcb_setup_t *setup = xcb_get_setup(self->xcb);
    if (!setup) {
        wcore_errorf(WAFFLE_ERROR_UNKNOWN, "%s() failed", "xcb_get_setup");
        goto error;
    }

    self->xcb_screen = get_xcb_screen(setup, self->screen);
    if (!self->xcb_screen) {
        wcore_errorf(WAFFLE_ERROR_UNKNOWN, "failed to get xcb screen");
        goto error;
    }

    return true;

error:
    x11_display_teardown(self);
    return false;
}

bool
x11_display_teardown(struct x11_display *self)
{
    if (!self->xlib)
        return true;

    int error = wrapped_XCloseDisplay(self->xlib);
    if (error)
        wcore_errorf(WAFFLE_ERROR_UNKNOWN, "%s() failed", "XCloseDisplay");

    return !error;
}
