# nwiiu_nx_nro(name sources...): an executable linked against the runtime, libnx and deko3d, plus <name>.nro.
function(nwiiu_nx_nro name)
    # nxgate: nx_malloc_wrap.cpp (NWIIU_NX_LOCK_CENSUS malloc-lock census) wraps newlib's __malloc_lock.
    add_executable(${name} ${ARGN} ${CMAKE_CURRENT_SOURCE_DIR}/src/nx_malloc_wrap.cpp)
    target_link_libraries(${name} PRIVATE nwiiu_recomp ${DEKO3D_LIB})
    target_link_options(${name} PRIVATE -Wl,--gc-sections -Wl,-Map,${name}.map
        -Wl,--wrap=__malloc_lock -Wl,--wrap=__malloc_unlock)
    # NACP name: "NativeU - <Game>" (set NWIIU_NX_GAME_NAME; else the target name).
    if(NWIIU_NX_GAME_NAME)
        set(_nx_title "NativeU - ${NWIIU_NX_GAME_NAME}")
    else()
        set(_nx_title "NativeU - ${name}")
    endif()
    nx_generate_nacp(${name}.nacp NAME "${_nx_title}" AUTHOR "NativeU" VERSION "0.1-nxm1")
    nx_create_nro(${name} NACP ${name}.nacp)
    # Application-mode ExeFS (main + main.npdm in a PFS0): 39-bit address space and a 128 MiB system resource,
    # so svcMapPhysicalMemory backs the guest window. Ryujinx loads it as "NSP" without keys.
    nx_create_exefs(${name}_nsp TARGET ${name} CONFIG ${CMAKE_CURRENT_SOURCE_DIR}/nxm1_app.json)
endfunction()
