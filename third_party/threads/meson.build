# SPDX-FileCopyrightText: Copyright © 2018 Intel Corporation
# SPDX-License-Identifier: BSD-2-Clause

if ['cygwin', 'windows'].contains(host_machine.system())
  files_threads = files('threads_win32.c')
else
  files_threads = files('threads_posix.c')
endif

libthreads = static_library(
  'threads',
  files_threads,
  gnu_symbol_visibility : 'hidden',
  )

idep_threads = declare_dependency(
  link_with : libthreads,
  dependencies : dep_threads,
  include_directories : include_directories('.', is_system : true),
)

install_data('LICENSE', rename : 'LICENSE-threads.txt', install_dir : docdir)
