# SPDX-FileCopyrightText: Copyright © 2018 Intel Corporation
# SPDX-License-Identifier: BSD-2-Clause

subdir('threads')
if host_machine.system() == 'windows'
  subdir('getopt')
else
  idep_getopt = _dep_null
endif
