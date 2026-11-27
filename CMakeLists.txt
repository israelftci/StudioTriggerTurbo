# Creado por Israel Torres
# El día 26/11/2026 19:42
# alientostd@gmail.com

cmake_minimum_required(VERSION 3.25.0)

project(StudioTriggerTurbo VERSION 1.0.0 LANGUAGES CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Studio Trigger Turbo solo se compila para procesadores de 64 bits.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(SMTG_ENABLE_VST3_PLUGIN_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VST3_HOSTING_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VSTGUI_SUPPORT OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_WAYLAND_SUPPORT OFF CACHE BOOL "" FORCE)
set(SMTG_CREATE_PLUGIN_LINK OFF CACHE BOOL "" FORCE)
set(SMTG_RUN_VST_VALIDATOR OFF CACHE BOOL "" FORCE)

set(VST3_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Dependencias/vst3sdk")
set(CLAP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Dependencias/clap")

if(MSVC)
    set(PLUGIN_COMPILE_FLAGS /EHs-c- /GR- /Gy /Gw)
    set(PLUGIN_LINK_FLAGS)
else()
    set(PLUGIN_COMPILE_FLAGS
        -fno-exceptions
        -fno-rtti
        -fvisibility=hidden
        -ffunction-sections
        -fdata-sections
        -ffp-contract=off)
    set(PLUGIN_LINK_FLAGS -Wl,--gc-sections)
endif()

add_subdirectory("${VST3_SDK_DIR}" "${CMAKE_BINARY_DIR}/vst3sdk")

if(WIN32)
    set(VST3_ENTRY_SOURCE "${VST3_SDK_DIR}/public.sdk/source/main/dllmain.cpp")
elseif(APPLE)
    set(VST3_ENTRY_SOURCE "${VST3_SDK_DIR}/public.sdk/source/main/macmain.cpp")
else()
    set(VST3_ENTRY_SOURCE "${VST3_SDK_DIR}/public.sdk/source/main/linuxmain.cpp")
endif()

set(VST3_SOURCES
    StudioTriggerTurbo.h
    StudioTriggerTurboProc.cpp
    StudioTriggerTurboVST3.cpp
    "${VST3_SDK_DIR}/public.sdk/source/vst/vstsinglecomponenteffect.cpp"
    "${VST3_ENTRY_SOURCE}")

smtg_add_vst3plugin(StudioTriggerTurbo
    PACKAGE_NAME "Studio Trigger Turbo"
    SOURCES_LIST ${VST3_SOURCES})

target_include_directories(StudioTriggerTurbo PRIVATE "${VST3_SDK_DIR}")
target_compile_features(StudioTriggerTurbo PRIVATE cxx_std_17)
target_compile_options(StudioTriggerTurbo PRIVATE ${PLUGIN_COMPILE_FLAGS})
target_link_options(StudioTriggerTurbo PRIVATE
    ${PLUGIN_LINK_FLAGS}
    $<$<CONFIG:Release>:-s>)
target_link_libraries(StudioTriggerTurbo PRIVATE sdk)

add_library(StudioTriggerTurboCLAP MODULE
    StudioTriggerTurbo.h
    StudioTriggerTurboProc.cpp
    StudioTriggerTurboCLAP.cpp)

set_target_properties(StudioTriggerTurboCLAP PROPERTIES
    PREFIX ""
    SUFFIX ".clap"
    OUTPUT_NAME "Studio Trigger Turbo"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/CLAP")

target_include_directories(StudioTriggerTurboCLAP PRIVATE "${CLAP_DIR}/include")
target_compile_features(StudioTriggerTurboCLAP PRIVATE cxx_std_17)
target_compile_options(StudioTriggerTurboCLAP PRIVATE ${PLUGIN_COMPILE_FLAGS})
target_link_options(StudioTriggerTurboCLAP PRIVATE
    ${PLUGIN_LINK_FLAGS}
    $<$<CONFIG:Release>:-s>)
