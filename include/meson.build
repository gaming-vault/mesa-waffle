# SPDX-FileCopyrightText: Copyright (c) 2017 Dylan Baker
# SPDX-License-Identifier: BSD-2-Clause

inc_include = include_directories('.')
inc_waffle = include_directories('waffle-1')

ver = meson.project_version().split('.')
data = configuration_data()
data.set('waffle_major_version', ver[0])
data.set('waffle_minor_version', ver[1])
data.set('waffle_patch_version', ver[2])

waffle_config_h = configure_file(
  configuration : data,
  input : 'waffle-1/waffle_version.h.in',
  output : 'waffle_version.h',
)

install_headers(
  'waffle-1/waffle.h',
  'waffle-1/waffle_gbm.h',
  'waffle-1/waffle_glx.h',
  'waffle-1/waffle_surfaceless_egl.h',
  'waffle-1/waffle_wayland.h',
  'waffle-1/waffle_x11_egl.h',
  waffle_config_h,
  subdir : waffle_name,
)
