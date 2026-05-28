cmake_minimum_required(VERSION 3.16)

# Add vcpkg

# ##############################################################################
option(ENABLE_NCNN "Enable NCNN integration" OFF)
option(ENABLE_TOUPCAM "Enable ToupCam integration" ON)

# ##############################################################################
option(ENABLE_VCPKG "Enable vcpkg toolchain integration" OFF)

set(_vcpkg_toolchain "")
if(DEFINED ENV{VCPKG_ROOT})
    set(_vcpkg_toolchain "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
elseif(DEFINED VCPKG_ROOT)
    set(_vcpkg_toolchain "${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
endif()

if(ENABLE_VCPKG AND _vcpkg_toolchain AND EXISTS "${_vcpkg_toolchain}")
    include("${_vcpkg_toolchain}")
    message(STATUS "VCPKG_INSTALLED_DIR: ${VCPKG_INSTALLED_DIR}")
elseif(ENABLE_VCPKG)
    message(WARNING "vcpkg toolchain not found. Set VCPKG_ROOT or CMAKE_TOOLCHAIN_FILE to enable vcpkg.")
endif()

# ##############################################################################
# PROJECT
# ##############################################################################
# 设置项目名称和版本
project(MXKJ_LensRecognition VERSION 0.1 LANGUAGES CXX)
# 打印项目名称和当前平台/架构信息
message(STATUS "Project Name: " ${PROJECT_NAME})
message(STATUS "current platform/architecture: ${CMAKE_SYSTEM_NAME}/${CMAKE_HOST_SYSTEM_PROCESSOR}")

# 自动设置UI相关选项
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INSTALL_PREFIX install)

set(THIRD_PARTY_LIB_PATH "${PROJECT_SOURCE_DIR}")

# ##############################################################################
# find_package
# ##############################################################################
# Qt root helper (optional)
set(QT_ROOT "" CACHE PATH "Path to Qt installation root (e.g. ~/Qt/6.2.3/macos)")
if(NOT QT_ROOT AND APPLE AND DEFINED ENV{HOME})
    file(GLOB _qt_candidates "$ENV{HOME}/Qt/*/macos")
    if(_qt_candidates)
        list(SORT _qt_candidates)
        list(GET _qt_candidates -1 QT_ROOT)
        message(STATUS "Auto-detected QT_ROOT: ${QT_ROOT}")
    endif()
endif()

if(QT_ROOT)
    list(PREPEND CMAKE_PREFIX_PATH "${QT_ROOT}")
endif()

# 第三方库
if(ENABLE_TOUPCAM)
    set(ToupCam_DIR "${PROJECT_SOURCE_DIR}/3rdparty/toupcamsdk")
    set(TOUPCAM_SDK_ROOT "" CACHE PATH "Path to ToupCam SDK root")
    if(APPLE AND (NOT TOUPCAM_SDK_ROOT) AND EXISTS "/Users/dts/Qt Project/toupcamsdk/mac")
        set(TOUPCAM_SDK_ROOT "/Users/dts/Qt Project/toupcamsdk/mac" CACHE PATH "Path to ToupCam SDK root" FORCE)
    endif()
    find_package(ToupCam REQUIRED)
endif()
option(SPDLOG_FETCH "Fetch spdlog if not found" ON)
find_package(spdlog CONFIG QUIET)
if(NOT spdlog_FOUND AND SPDLOG_FETCH)
    include(FetchContent)
    FetchContent_Declare(
        spdlog
        GIT_REPOSITORY https://github.com/gabime/spdlog.git
        GIT_TAG v1.13.0
    )
    FetchContent_MakeAvailable(spdlog)
endif()
if(NOT TARGET spdlog::spdlog)
    message(FATAL_ERROR "spdlog not found. Install it or set SPDLOG_FETCH=ON.")
endif()
find_package(OpenCV REQUIRED)
if(ENABLE_NCNN)
    find_package(ncnn CONFIG REQUIRED)
endif()
# Qt 库
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS
    Widgets
    Multimedia
    SerialPort
    MultimediaWidgets
)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS
    Widgets
    Multimedia
    MultimediaWidgets
    SerialPort
)



# ##############################################################################
# Search HEADER/UI/SOURCE
# ##############################################################################
# 将当前源码目录添加到包含目录搜索路径
set(CMAKE_INCLUDE_CURRENT_DIR ON)
# 设置 Qt uic 工具搜索 UI 文件的路径为当前源码目录下的 ui 子目录
set(CMAKE_AUTOUIC_SEARCH_PATHS ${CMAKE_CURRENT_SOURCE_DIR}/ui)

# 匹配寻找头文件、源文件、UI文件、翻译文件
file(GLOB_RECURSE HEADER_FILES src/*.h)
file(GLOB_RECURSE SOURCE_FILES src/*.cpp)
file(GLOB_RECURSE UI_FILES "${PROJECT_SOURCE_DIR}/ui/*.ui")

if(NOT ENABLE_NCNN)
    list(FILTER HEADER_FILES EXCLUDE REGEX ".*/ncnn/.*")
    list(FILTER SOURCE_FILES EXCLUDE REGEX ".*/ncnn/.*")
endif()

if(NOT ENABLE_TOUPCAM)
    list(FILTER HEADER_FILES EXCLUDE REGEX ".*/CToupCamera\\.h$")
    list(FILTER SOURCE_FILES EXCLUDE REGEX ".*/CToupCamera\\.cpp$")
endif()

set(PROJECT_SOURCES
    ${SOURCE_FILES}
    ${HEADER_FILES}
    ${UI_FILES}
    resources/icon.rc
    vcpkg.json)

message(STATUS "PROJECT_SOURCE_DIR: ${PROJECT_SOURCE_DIR}")

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(${PROJECT_NAME}
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET EFeildCamera APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(${PROJECT_NAME} SHARED
            ${PROJECT_SOURCES}
        )
    # Define properties for Android with Qt 5 after find_package() calls as:
    #    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(${PROJECT_NAME}
            ${PROJECT_SOURCES}
        )
    endif()
endif()
# ##############################################################################
# TARGET
# ##############################################################################
# 将 include 目录添加到包含目录搜索路径
target_include_directories(${PROJECT_NAME}
                           PRIVATE "${PROJECT_SOURCE_DIR}/include")


# 添加子模块
# add_subdirectory(src)


# target_sources(${PROJECT_NAME} PRIVATE
#     ${PROJECT_SOURCES}
# )

# 添加查找头文件的位置
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)


# 链接依赖库

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Multimedia
    Qt${QT_VERSION_MAJOR}::MultimediaWidgets
    Qt${QT_VERSION_MAJOR}::SerialPort
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    # ncnn
    spdlog::spdlog
    ${OpenCV_LIBS}
)

if(ENABLE_NCNN)
    target_link_libraries(${PROJECT_NAME} PRIVATE ncnn)
    target_compile_definitions(${PROJECT_NAME} PRIVATE ENABLE_NCNN)
endif()

if(ENABLE_TOUPCAM)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${TOUPCAM_LIBRARIES})
    target_compile_definitions(${PROJECT_NAME} PRIVATE ENABLE_TOUPCAM)
endif()
# 添加预处理定义，防止冲突
add_compile_definitions(NOMINMAX)


# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.${PROJECT_NAME})
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
# 安装目标可执行文件和库
install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    PUBLIC_HEADER DESTINATION include
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(${PROJECT_NAME})
endif()

# ##############################################################################
# 复制文件
# ##############################################################################
# 复制models文件夹到build目录下
# file(COPY ${CMAKE_SOURCE_DIR}/models DESTINATION ${CMAKE_BINARY_DIR})
# 复制models文件夹到安装目录下
# install(DIRECTORY ${CMAKE_SOURCE_DIR}/models DESTINATION ${CMAKE_INSTALL_PREFIX})
