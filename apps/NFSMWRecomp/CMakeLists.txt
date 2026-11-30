include(GNUInstallDirs)

if(REXSDK_DIR)
    add_subdirectory("${REXSDK_DIR}" rexglue-sdk)
else()
    find_package(rexglue REQUIRED CONFIG)
endif()
rexglue_project(NFSMWRecomp OUTPUT_DIR generated/default)

add_executable(NFSMWRecomp WIN32
    src/Patches/BlackEdition.cpp
    src/Patches/PostProcessing.cpp

    src/NFSMWRecomp.cpp
)

if(WIN32)
    set(PACKAGING_DIR ${CMAKE_CURRENT_SOURCE_DIR}/packaging/Windows)

    set(NFSMW_RECOMP_VERSION_RC "${PROJECT_VERSION_MAJOR},${PROJECT_VERSION_MINOR},${PROJECT_VERSION_PATCH},0")
    set(NFSMW_RECOMP_VERSION_MANIFEST "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH}.0")

    configure_file(
        ${PACKAGING_DIR}/NFSMWRecomp.rc.in
        ${CMAKE_CURRENT_BINARY_DIR}/NFSMWRecomp.rc
        @ONLY
    )
    configure_file(
        ${PACKAGING_DIR}/NFSMWRecomp.manifest.in
        ${CMAKE_CURRENT_BINARY_DIR}/NFSMWRecomp.manifest
        @ONLY
    )

    set_source_files_properties(${CMAKE_CURRENT_BINARY_DIR}/NFSMWRecomp.rc PROPERTIES
        INCLUDE_DIRECTORIES "${PACKAGING_DIR}"
    )

    target_sources(NFSMWRecomp PRIVATE
        ${CMAKE_CURRENT_BINARY_DIR}/NFSMWRecomp.rc
        ${CMAKE_CURRENT_BINARY_DIR}/NFSMWRecomp.manifest
    )
endif()

rexglue_setup_target(NFSMWRecomp)

target_compile_options(NFSMWRecomp PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wshadow
)

set_target_properties(NFSMWRecomp PROPERTIES
    INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE
)

install(TARGETS NFSMWRecomp
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

rexglue_get_runtime_files(NFSMWRecomp NFSMW_RUNTIME_FILES)
if(NFSMW_RUNTIME_FILES)
    install(FILES ${NFSMW_RUNTIME_FILES}
        DESTINATION ${CMAKE_INSTALL_BINDIR}
    )
endif()

if(LINUX)
    set(LINUX_PACKAGING_DIR ${CMAKE_CURRENT_SOURCE_DIR}/packaging/Linux)

    configure_file(
        ${LINUX_PACKAGING_DIR}/io.github.catuhana.NFSMWRecomp.desktop.in
        ${CMAKE_CURRENT_BINARY_DIR}/io.github.catuhana.NFSMWRecomp.desktop
        @ONLY
    )

    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/io.github.catuhana.NFSMWRecomp.desktop
        DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/applications
    )

    foreach(_icon_size 16x16 32x32 48x48 64x64)
        install(FILES
            ${LINUX_PACKAGING_DIR}/icons/hicolor/${_icon_size}/apps/io.github.catuhana.NFSMWRecomp.png
            DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/icons/hicolor/${_icon_size}/apps
        )
    endforeach()
endif()
