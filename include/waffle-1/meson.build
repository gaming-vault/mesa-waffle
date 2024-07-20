# SPDX-FileCopyrightText: Copyright © 2017 Intel Corporation
# SPDX-License-Identifier: BSD-2-Clause

split_version = meson.project_version().split('.')
conf_version = configuration_data()
conf_version.set('waffle_major_version', split_version[0])
conf_version.set('waffle_minor_version', split_version[1])
conf_version.set('waffle_patch_version', split_version[2])

waffle_version = configure_file(
  input : 'waffle_version.h.in',
  output : 'waffle_version.h',
  configuration : conf_version,
)

install_headers(['waffle.h', 'waffle_gbm.h', 'waffle_gxl.h', 'waffle_wayland.h',
                 'waffle_x11_egl.h', waffle_version],
                subdir : waffle_name)
