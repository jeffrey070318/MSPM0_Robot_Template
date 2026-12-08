cmake_minimum_required(VERSION 3.20)

if(NOT CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/arm-none-eabi-gcc.cmake"
        CACHE FILEPATH "CMake toolchain file")
endif()

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Build type (Debug or Release)")
endif()

project(MSPM0_Robot_Template LANGUAGES C ASM)

# 三级定位外部核心库：本地路径 -> git submodule -> 远端 Git FetchContent。
set(MSPM0_LIB_DIR "" CACHE PATH "Local path to MSPM0_Robot_Lib")
set(MSPM0_LIB_GIT_URL "https://github.com/jeffrey070318/MSPM0_Robot_Lib.git"
    CACHE STRING "Remote Git URL of MSPM0_Robot_Lib")
set(MSPM0_LIB_GIT_TAG "main" CACHE STRING "Git branch/tag of MSPM0_Robot_Lib")

if(MSPM0_LIB_DIR AND EXISTS "${MSPM0_LIB_DIR}/cmake/mspm0_robot_lib.cmake")
    set(_lib_root "${MSPM0_LIB_DIR}")
elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/lib/MSPM0_Robot_Lib/cmake/mspm0_robot_lib.cmake")
    set(_lib_root "${CMAKE_CURRENT_SOURCE_DIR}/lib/MSPM0_Robot_Lib")
elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../MSPM0_Robot_Lib/cmake/mspm0_robot_lib.cmake")
    set(_lib_root "${CMAKE_CURRENT_SOURCE_DIR}/../MSPM0_Robot_Lib")
elseif(MSPM0_LIB_GIT_URL)
    include(FetchContent)
    FetchContent_Declare(
        mspm0_robot_lib
        GIT_REPOSITORY "${MSPM0_LIB_GIT_URL}"
        GIT_TAG "${MSPM0_LIB_GIT_TAG}"
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(mspm0_robot_lib)
    set(_lib_root "${mspm0_robot_lib_SOURCE_DIR}")
else()
    message(FATAL_ERROR
        "MSPM0_Robot_Lib not found. Set -DMSPM0_LIB_DIR=<path>, "
        "add submodule at lib/MSPM0_Robot_Lib, or set -DMSPM0_LIB_GIT_URL=<url>.")
endif()

include("${_lib_root}/cmake/mspm0_robot_lib.cmake")

set(MSPM0_DEVICE "MSPM0G3507" CACHE STRING "Target MCU (MSPM0G3507 or MSPM0G3519)")
if(MSPM0_DEVICE STREQUAL "MSPM0G3519")
    set(_default_board "${CMAKE_CURRENT_SOURCE_DIR}/boards/mspm0g3519.json")
    set(_fw_target "MSPM0G3519_Robot")
else()
    set(_default_board "${CMAKE_CURRENT_SOURCE_DIR}/boards/mspm0g3507.json")
    set(_fw_target "MSPM0G3507_Robot")
endif()
set(BOARD_JSON "${_default_board}" CACHE FILEPATH "Board hardware JSON config")

mspm0_add_robot_firmware(
    TARGET      ${_fw_target}
    BOARD_JSON  "${BOARD_JSON}"
    CONFIG_DIR  "${CMAKE_CURRENT_SOURCE_DIR}/app"
    APP_SOURCES
        app/app_main.c
)
