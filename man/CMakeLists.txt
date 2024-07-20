# SPDX-FileCopyrightText: Copyright 2012 Intel Corporation
# SPDX-License-Identifier: BSD-2-Clause

set(common_sources
    common/author-chad.versace.xml
    common/copyright.xml
    common/issues.xml
    common/error-codes.xml
    common/legalnotice.xml
    common/return-value.xml
    )

if(waffle_build_manpages)
    include(manpages.cmake)
endif()

if(waffle_build_htmldocs)
    include(html.cmake)
endif()
