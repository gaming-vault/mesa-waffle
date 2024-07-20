# SPDX-FileCopyrightText: Copyright © 2018 Intel Corporation
# SPDX-License-Identifier: BSD-2-Clause

install_data(
  'Makefile.example', 'gl_basic.c', 'simple-x11-egl.c',
  install_dir : join_paths(docdir, 'examples'),
)

if build_x11_egl
  executable(
    'simple-x11-egl',
    'simple-x11-egl.c',
    dependencies : ext_waffle,
  )
endif

if build_cgl
  # We need to force wflinfo.c to be compiled as if it were objc, to do that we
  # copy it into the build directory as a .m file
  files_gl_basic = configure_file(
    input : 'gl_basic.c',
    output : 'gl_basic.m',
    copy : true,
  )
else
  files_gl_basic = files('gl_basic.c')
endif

executable(
  'gl_basic',
  files_gl_basic,
  dependencies : [ext_waffle, dep_core_foundation, dep_cocoa, idep_getopt],
)
