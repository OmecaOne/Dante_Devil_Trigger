cmake_minimum_required(VERSION 3.21)

# CommonLibSSE-NG: the COMMONLIB_SSE_FOLDER environment variable if set, else the lib/CommonLibSSE-NG submodule.
if(DEFINED ENV{COMMONLIB_SSE_FOLDER})
    set(COMMONLIB_FOLDER "$ENV{COMMONLIB_SSE_FOLDER}")
else()
    set(COMMONLIB_FOLDER "${CMAKE_CURRENT_SOURCE_DIR}/lib/CommonLibSSE-NG")
endif()
if(NOT EXISTS "${COMMONLIB_FOLDER}/CMakeLists.txt")
    message(FATAL_ERROR "CommonLibSSE-NG not found in ${COMMONLIB_FOLDER}: clone with --recurse-submodules or set COMMONLIB_SSE_FOLDER")
endif()

# PLUGIN_NAME is also the DLL name.
set(PLUGIN_NAME "DanteDevilTrigger")
set(PLUGIN_AUTHOR "OmecaOne")
project(${PLUGIN_NAME} VERSION 2.1.0.0 LANGUAGES CXX RC)

# Target runtime: ALL (default) = one DLL for SE 1.5.97 and AE 1.6.640+/1.7.x, addresses and struct layouts are chosen
# at launch. SE or AE alone are for debugging. In an ALL build, upcast an Actor with AsMagicTarget(), AsActorState() or
# AsActorValueOwner(): a plain cast uses the SE offset.
set(DANTE_RUNTIME "ALL" CACHE STRING "Target runtime: ALL (SE + AE), SE (1.5.97) or AE (1.6.x/1.7.x)")
string(TOUPPER "${DANTE_RUNTIME}" DANTE_RUNTIME)
if(DANTE_RUNTIME STREQUAL "ALL")
    set(ENABLE_SKYRIM_SE ON CACHE BOOL "" FORCE)
    set(ENABLE_SKYRIM_AE ON CACHE BOOL "" FORCE)
    set(DANTE_RUNTIME_LABEL "SE+AE")
elseif(DANTE_RUNTIME STREQUAL "SE")
    set(ENABLE_SKYRIM_SE ON CACHE BOOL "" FORCE)
    set(ENABLE_SKYRIM_AE OFF CACHE BOOL "" FORCE)
    set(DANTE_RUNTIME_LABEL "SE")
elseif(DANTE_RUNTIME STREQUAL "AE")
    set(ENABLE_SKYRIM_SE OFF CACHE BOOL "" FORCE)
    set(ENABLE_SKYRIM_AE ON CACHE BOOL "" FORCE)
    set(DANTE_RUNTIME_LABEL "AE")
else()
    message(FATAL_ERROR "DANTE_RUNTIME must be ALL, SE or AE, not '${DANTE_RUNTIME}'")
endif()
set(ENABLE_SKYRIM_VR OFF CACHE BOOL "" FORCE)
set(BUILD_TESTS OFF CACHE BOOL "" FORCE)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELWITHDEBINFO ON)

# If the environment variable SKYRIM_MODS_FOLDER points to a mod manager's mods folder, each build is copied into MO2_MOD_NAME there.
option(DEPLOY_TO_MO2 "Copy the build into the mod folder MO2_MOD_NAME" ON)
set(MO2_MOD_NAME "Dante's Devil Trigger" CACHE STRING "Mod folder (under SKYRIM_MODS_FOLDER) the build is copied into")

add_subdirectory("${COMMONLIB_FOLDER}" "${CMAKE_CURRENT_BINARY_DIR}/_deps/clib-build")
get_target_property(COMMONLIB_SRC_DIR CommonLibSSE SOURCE_DIR)
include("${COMMONLIB_SRC_DIR}/cmake/CommonLibSSE.cmake")

file(GLOB_RECURSE sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE headers CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h" "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp")
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${headers} ${sources})

configure_file(cmake/version.rc.in "${CMAKE_CURRENT_BINARY_DIR}/version.rc" @ONLY)

add_commonlibsse_plugin(
    ${PROJECT_NAME}
    AUTHOR "${PLUGIN_AUTHOR}"
    SOURCES ${headers} ${sources} "${CMAKE_CURRENT_BINARY_DIR}/version.rc"
)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
target_compile_definitions(
    ${PROJECT_NAME}
    PRIVATE
    DANTE_RUNTIME_NAME="${DANTE_RUNTIME_LABEL}"
    _SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING  # SKSEMenuFramework.hpp's UTF-8 helper uses <codecvt>
)
target_precompile_headers(${PROJECT_NAME} PRIVATE src/pch.h)
target_include_directories(
    ${PROJECT_NAME}
    PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"  # SKSEMCP/SKSEMenuFramework.hpp (SKSE-MCP, MIT)
)

# The PDB ships with the mod (crash logs then show symbol names).
if(DEPLOY_TO_MO2 AND DEFINED ENV{SKYRIM_MODS_FOLDER} AND IS_DIRECTORY "$ENV{SKYRIM_MODS_FOLDER}")
    set(DLL_FOLDER "$ENV{SKYRIM_MODS_FOLDER}/${MO2_MOD_NAME}/SKSE/Plugins")
    message(STATUS "SKSE plugin output folder: ${DLL_FOLDER}")
    add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${DLL_FOLDER}"
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_FILE:${PROJECT_NAME}>" "${DLL_FOLDER}"
        VERBATIM
    )
    if(CMAKE_BUILD_TYPE MATCHES "^(Debug|RelWithDebInfo)$")
        add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different "$<TARGET_PDB_FILE:${PROJECT_NAME}>" "${DLL_FOLDER}"
            VERBATIM
        )
    endif()
endif()
