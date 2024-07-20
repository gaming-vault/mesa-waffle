# SPDX-FileCopyrightText: Copyright © 2018 Intel Corporation
# SPDX-License-Identifier: BSD-2-Clause

if cc.get_argument_syntax() == 'msvc'
  _c_args = '/w'
elif cc.get_argument_syntax() == 'gcc'
  _c_args = '-w'
else
  _c_args = []
endif

libgetopt = static_library(
  'getopt',
  ['getopt_long.c'],
  c_args : _c_args,
)

idep_getopt = declare_dependency(
  link_with : libgetopt,
  include_directories : include_directories('.', is_system : true),
)

install_data('LICENSE', rename : 'LICENSE-getopt.txt', install_dir : docdir)
