cmake_minimum_required(VERSION 3.25)

project(NFSMWRecomp
    VERSION 0.0.0
    DESCRIPTION "Recompiled Xbox 360 port of Need for Speed: Most Wanted (2005)"
    HOMEPAGE_URL "https://github.com/catuhana/NFSMWRecomp"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT APPLE)
    if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.29")
        set(CMAKE_LINKER_TYPE LLD)
    elseif(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        add_link_options(-fuse-ld=lld-link)
    else()
        add_link_options(-fuse-ld=lld)
    endif()
endif()

add_subdirectory(apps/NFSMWRecomp)
