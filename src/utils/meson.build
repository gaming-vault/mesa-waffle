# SPDX-FileCopyrightText: Copyright © 2017 Intel Corporation
# SPDX-License-Identifier: BSD-2-Clause

if build_cgl
  # We need to force wflinfo.c to be compiled as if it were objc, to do that we
  # copy it into the build directory as a .m file
  files_wflinfo = configure_file(
    input : 'wflinfo.c',
    output : 'wlfinfo.m',
    copy : true,
  )
else
  files_wflinfo = files('wflinfo.c')
endif

wflinfo = executable(
  'wflinfo',
  files_wflinfo,
  include_directories : [inc_waffle, inc_include],
  link_with : libwaffle,
  dependencies : [dep_cocoa, idep_getopt],
  install : true,
)

meson.override_find_program('wflinfo', wflinfo)
