// SPDX-FileCopyrightText: Copyright 2014 Emil Velikov
// SPDX-License-Identifier: BSD-2-Clause

#pragma once

#include <EGL/egl.h>

#include "wcore_platform.h"
#include "wcore_util.h"

#include "wegl_imports.h"

struct wegl_platform {
    struct wcore_platform wcore;

    // An EGL_PLATFORM_* enum, such as EGL_PLATFORM_GBM_KHR.
    EGLenum egl_platform;

    /// @brief Value of EGLConfig attribute EGL_SURFACE_TYPE
    ///
    /// When calling eglChooseConfig, Waffle sets the EGL_SURFACE_TYPE attribute
    /// to this value.  Since most Waffle EGL platforms call
    /// eglCreatePlatformWindowSurface() from waffle_window_create(),
    /// wegl_platform_init() initializes this to EGL_WINDOW_BIT.
    ///
    /// This field exists because not all EGL platforms support EGL_WINDOW_BIT;
    /// namely, Mesa's "surfaceless" platform.
    EGLint egl_surface_type_mask;

    // See https://www.khronos.org/registry/egl/extensions/EXT/EGL_EXT_client_extensions.txt
    const char *client_extensions;

    struct {
        void *handle;

        PFNEGLMAKECURRENTPROC MakeCurrent;
        PFNEGLGETPROCADDRESSPROC GetProcAddress;

        // display
        PFNEGLGETDISPLAYPROC GetDisplay;
        PFNEGLINITIALIZEPROC Initialize;
        PFNEGLQUERYSTRINGPROC QueryString;

        PFNEGLGETERRORPROC GetError;
        PFNEGLTERMINATEPROC Terminate;

        // config
        PFNEGLCHOOSECONFIGPROC ChooseConfig;

        // context
        PFNEGLBINDAPIPROC BindAPI;
        PFNEGLCREATECONTEXTPROC CreateContext;
        PFNEGLDESTROYCONTEXTPROC DestroyContext;

        // window
        PFNEGLGETCONFIGATTRIBPROC GetConfigAttrib;
        PFNEGLCREATEWINDOWSURFACEPROC CreateWindowSurface;
        PFNEGLCREATEPBUFFERSURFACEPROC CreatePbufferSurface;
        PFNEGLDESTROYSURFACEPROC DestroySurface;
        PFNEGLSWAPBUFFERSPROC SwapBuffers;

        // Optional
        // EGL 1.5
        PFNEGLGETPLATFORMDISPLAYPROC GetPlatformDisplay;

        // EGL_EXT_platform_display
        PFNEGLGETPLATFORMDISPLAYEXTPROC GetPlatformDisplayEXT;

        // EGL_EXT_image_dma_buf_import_modifiers
        PFNEGLQUERYDMABUFFORMATSEXTPROC QueryDmaBufFormatsEXT;
        PFNEGLQUERYDMABUFMODIFIERSEXTPROC QueryDmaBufModifiersEXT;
    } egl;
};

DEFINE_CONTAINER_CAST_FUNC(wegl_platform,
                           struct wegl_platform,
                           struct wcore_platform,
                           wcore)

bool
wegl_platform_teardown(struct wegl_platform *self);

bool
wegl_platform_init(struct wegl_platform *self, EGLenum egl_platform);


// Can eglGetPlatformDisplay can be used for this platform?
//
// True if libEGL exposes the eglGetPlatformDisplay function; and if EGL
// supports the needed platform extension.
bool
wegl_platform_can_use_eglGetPlatformDisplay(const struct wegl_platform *plat);

// Can eglGetPlatformDisplayEXT can be used for this platform?
//
// True if libEGL exposes the eglGetPlatformDisplayEXT function; and if EGL
// supports the needed platform extension.
bool
wegl_platform_can_use_eglGetPlatformDisplayEXT(const struct wegl_platform *plat);
