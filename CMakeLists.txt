cmake_minimum_required(VERSION 3.19)
project(potcolinAOI LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

include(FetchContent)

# spdlog v1.17.0，首次配置时下载并编译为静态库。
# 离线环境可预先下载同一 tarball 解压，配置时加 -DFETCHCONTENT_SOURCE_DIR_SPDLOG=<解压目录>。
FetchContent_Declare(spdlog
    URL https://codeload.github.com/gabime/spdlog/tar.gz/refs/tags/v1.17.0
    URL_HASH SHA256=d8862955c6d74e5846b3f580b1605d2428b11d97a410d86e2fb13e857cd3a744
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE
)
set(SPDLOG_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SPDLOG_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(spdlog)

qt_standard_project_setup()

qt_add_executable(potcolinAOI
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    src/camera/camera.h
    src/camera/cameradevice.cpp
    src/camera/cameradevice.h
)

target_include_directories(potcolinAOI
    PRIVATE
        src
)

target_link_libraries(potcolinAOI
    PRIVATE
        Qt::Core
        Qt::Widgets
        spdlog::spdlog
)

# 构建后把 Qt 运行时（DLL + 平台插件）放到 exe 旁边，这样可以直接双击 exe 运行，
# 不依赖 Qt Creator 注入的 PATH。
if(WIN32)
    get_target_property(_qmake_location Qt6::qmake IMPORTED_LOCATION)
    get_filename_component(_qt_bin_dir "${_qmake_location}" DIRECTORY)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")

    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET potcolinAOI POST_BUILD
            COMMAND "${WINDEPLOYQT_EXECUTABLE}"
                --no-translations
                "$<TARGET_FILE:potcolinAOI>"
        )
    else()
        message(WARNING "windeployqt 未找到，exe 无法脱离 Qt Creator 单独运行")
    endif()
endif()

install(TARGETS potcolinAOI
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET potcolinAOI
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
