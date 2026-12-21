# nxm1: NativeU runtime for Nintendo Switch (Horizon, libnx + deko3d), built with devkitA64.
#   cmake -S platform/switch -B build-nx -G Ninja -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/Switch.cmake \
#         [-DNWIIU_NX_GENERATED=<dir with registry.cpp + block_*.cpp>]
# The Mac build (top-level CMakeLists.txt) does not include this file. Without NWIIU_NX_GENERATED only the
# libraries and the platform self-test NRO are built (no game code); with it, the title NRO links the shards.
cmake_minimum_required(VERSION 3.20)
project(nwiiu_switch LANGUAGES C CXX)
if(NOT CMAKE_SYSTEM_NAME STREQUAL "NintendoSwitch")
    message(FATAL_ERROR "platform/switch needs the devkitPro Switch toolchain (Switch.cmake)")
endif()
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)   # newlib hides some POSIX bits under strict ISO mode
get_filename_component(NU "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)

find_package(ZLIB REQUIRED)
find_library(DEKO3D_LIB NAMES deko3d PATHS ${DEVKITPRO}/libnx/lib REQUIRED)

add_compile_definitions(NWIIU_PLATFORM_SWITCH=1 NWIIU_NO_SHADERC=1)
add_compile_options(-ffunction-sections -fdata-sections -Wno-psabi)

# ---- analyzer (RPX loader, hashes) ----
add_library(nwiiu_analyzer STATIC
    ${NU}/nWiiUAnalyzer/src/analysis.cpp ${NU}/nWiiUAnalyzer/src/game_config.cpp
    ${NU}/nWiiUAnalyzer/src/hash.cpp ${NU}/nWiiUAnalyzer/src/manifest.cpp ${NU}/nWiiUAnalyzer/src/rpx.cpp)
target_include_directories(nwiiu_analyzer PUBLIC ${NU}/nWiiUAnalyzer/include)
target_link_libraries(nwiiu_analyzer PUBLIC ZLIB::ZLIB)

# ---- archive VFS without .wua (folder dumps on the SD card) ----
add_library(nwiiu_wua_vfs STATIC ${NU}/nWiiURuntime/src/wua_vfs.cpp)
target_include_directories(nwiiu_wua_vfs PRIVATE ${NU}/nWiiURuntime/include)

# ---- runtime (Mac-only pieces left out or stubbed behind the platform seam) ----
set(R ${NU}/nWiiURuntime/src)
set(lzma ${NU}/nWiiURuntime/third_party/lzma920/LzmaDec.c ${NU}/nWiiURuntime/third_party/lzma920/Lzma2Dec.c)
set_source_files_properties(${lzma} PROPERTIES LANGUAGE CXX)
add_library(nwiiu_runtime STATIC ${lzma}
    ${R}/cafe_lzma.cpp ${R}/memory.cpp ${R}/execution_image.cpp ${R}/ppc_semantics.cpp ${R}/executor.cpp
    ${R}/cafe_runtime.cpp ${R}/cafe_proc_ui.cpp
    ${R}/gx2_runtime.cpp ${R}/h264_runtime.cpp ${R}/latte_surface.cpp ${R}/latte_shader.cpp
    ${R}/cafe_coreinit.cpp ${R}/cafe_coreinit_extra.cpp ${R}/cafe_coreinit_mp.cpp
    ${R}/cafe_libs.cpp ${R}/dynamic_rpl.cpp ${R}/cafe_nfp.cpp ${R}/cafe_zlib.cpp ${R}/cafe_misc.cpp
    ${R}/cafe_filesystem.cpp ${R}/save_journal.cpp ${R}/cafe_olv.cpp ${R}/cafe_padscore.cpp ${R}/cafe_swkbd.cpp
    ${R}/cafe_act.cpp ${R}/machine.cpp ${R}/machine_host_threads.cpp ${R}/native_hooks.cpp
    ${R}/patch_guard.cpp ${R}/block_chain.cpp ${R}/flightrec.cpp
    ${R}/shader_cache.cpp ${R}/pipeline_list.cpp ${R}/lz.cpp ${R}/shader_optimizer.cpp
    ${R}/pm4_shader.cpp ${R}/nw4f_bfsha.cpp ${R}/gfd.cpp ${R}/sharc.cpp
    ${R}/title_config.cpp ${R}/first_launch.cpp ${R}/cemu_entries.cpp
    ${R}/metalfx_upscale.cpp ${R}/card_text.cpp ${R}/gpu_time_metal.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/nx_platform.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/nx_present.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/nx_stubs.cpp)
target_include_directories(nwiiu_runtime PUBLIC ${NU}/nWiiURuntime/include ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(nwiiu_runtime PRIVATE ${NU}/nWiiURuntime/third_party/lzma920)
target_link_libraries(nwiiu_runtime PUBLIC nwiiu_analyzer nwiiu_wua_vfs ${DEKO3D_LIB})

add_library(nwiiu_recomp STATIC ${NU}/nWiiURecomp/src/runner_cli.cpp)
target_include_directories(nwiiu_recomp PUBLIC ${NU}/nWiiURecomp/include)
target_link_libraries(nwiiu_recomp PUBLIC nwiiu_runtime)

# ---- NROs ----
include(${CMAKE_CURRENT_SOURCE_DIR}/nx_nro.cmake)
nwiiu_nx_nro(nxm1_selftest ${CMAKE_CURRENT_SOURCE_DIR}/src/nx_selftest_main.cpp)
if(NWIIU_NX_GENERATED)
    file(GLOB nx_shards ${NWIIU_NX_GENERATED}/block_*.cpp)
    list(LENGTH nx_shards nx_shard_count)
    if(NWIIU_NX_SHARD_LIMIT)
        list(SUBLIST nx_shards 0 ${NWIIU_NX_SHARD_LIMIT} nx_shards)
    endif()
    message(STATUS "nxm1: ${nx_shard_count} shards in ${NWIIU_NX_GENERATED}")
    # The generated main.cpp carries the title profile (target + HLE hooks) between these two markers;
    # its SDL runner is not used on Switch.
    file(READ ${NWIIU_NX_GENERATED}/main.cpp nx_main_text)
    string(FIND "${nx_main_text}" "void register_recompiled_blocks" nx_from)
    string(FIND "${nx_main_text}" "int main(" nx_to)
    if(nx_from LESS 0 OR nx_to LESS nx_from)
        message(FATAL_ERROR "nxm1: no profile section in ${NWIIU_NX_GENERATED}/main.cpp")
    endif()
    math(EXPR nx_len "${nx_to} - ${nx_from}")
    string(SUBSTRING "${nx_main_text}" ${nx_from} ${nx_len} nx_profile)
    string(REPLACE "void register_recompiled_blocks(nwii::runtime::Executor& executor);" "" nx_profile "${nx_profile}")
    file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/gen/nx_profile.inc "${nx_profile}")
    add_library(nx_recompiled OBJECT ${NWIIU_NX_GENERATED}/registry.cpp ${nx_shards})
    target_link_libraries(nx_recompiled PRIVATE nwiiu_runtime)
    nwiiu_nx_nro(yoshi_nx ${CMAKE_CURRENT_SOURCE_DIR}/src/nx_main.cpp $<TARGET_OBJECTS:nx_recompiled>)
    target_include_directories(yoshi_nx PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/gen)
    nwiiu_nx_nro(yoshi_nx_interp ${CMAKE_CURRENT_SOURCE_DIR}/src/nx_main.cpp ${CMAKE_CURRENT_SOURCE_DIR}/src/nx_no_blocks.cpp)
    target_include_directories(yoshi_nx_interp PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/gen)
endif()
