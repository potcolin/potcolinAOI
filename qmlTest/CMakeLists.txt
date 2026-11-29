cmake_minimum_required(VERSION 3.16)

project(qmlTest VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Network)

qt_standard_project_setup(REQUIRES 6.10)

# Content of downloaded design from Figma to Qt or similar
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/importedcontent)
endif()

qt_add_executable(appqmlTest
    main.cpp
    mainviewmodel.cpp mainviewmodel.h
    services/weatherservice.cpp services/weatherservice.h
)

# 让源文件统一按工程根目录写 include 路径（如 "services/weatherservice.h"）
target_include_directories(appqmlTest PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

qt_add_qml_module(appqmlTest
    URI qmlTest
    QML_FILES
    Main.qml
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appqmlTest PROPERTIES
    #    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appqmlTest
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# 源文件中含有中文字符串，需让 MSVC 按 UTF-8 解析
target_compile_options(appqmlTest
    PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>
)

target_link_libraries(appqmlTest
    PRIVATE Qt6::Quick Qt6::Network
)

install(TARGETS appqmlTest
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
