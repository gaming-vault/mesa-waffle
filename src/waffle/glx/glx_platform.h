// SPDX-FileCopyrightText: Copyright 2012 Intel Corporation
// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include <GL/glx.h>
#undef linux

#include "wcore_platform.h"
#include "wcore_util.h"

struct glx_platform {
    struct wcore_platform wcore;

    struct {
        void *handle;

        PFNGLXCREATENEWCONTEXTPROC CreateNewContext;
        void (*DestroyContext)(Display *dpy, GLXContext ctx);
        Bool (*MakeCurrent)(Display *dpy, GLXDrawable drawable, GLXContext ctx);

        const char *(*QueryExtensionsString)(Display *dpy, int screen);
        PFNGLXGETPROCADDRESSPROC GetProcAddress;

        PFNGLXGETVISUALFROMFBCONFIGPROC GetVisualFromFBConfig;
        PFNGLXGETFBCONFIGATTRIBPROC GetFBConfigAttrib;
        PFNGLXCHOOSEFBCONFIGPROC ChooseFBConfig;

        void (*SwapBuffers)(Display *dpy, GLXDrawable drawable);

        PFNGLXCREATECONTEXTATTRIBSARBPROC CreateContextAttribsARB;
    } glx;
};

DEFINE_CONTAINER_CAST_FUNC(glx_platform,
                           struct glx_platform,
                           struct wcore_platform,
                           wcore)

struct wcore_platform*
glx_platform_create(void);
