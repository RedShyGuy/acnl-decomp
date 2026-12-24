# Helper functions of the ACNL decompilation build.

# Every target sees every public header: the game, the libraries and the CRO modules
# include each other freely, just like the original source tree did.
function(decomp_global_includes)
    set(dirs "${CMAKE_SOURCE_DIR}/include")
    file(GLOB lib_includes LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/lib/*/include")
    file(GLOB mod_includes LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/modules/*/include")
    list(APPEND dirs ${lib_includes} ${mod_includes})
    include_directories(${dirs})
endfunction()

# decomp_add_unit(<target> <source dir> <kind>)
# One object library per unit (a library, the game or a CRO module). Object libraries keep
# one .o per source file, which is what tools/decomp/match.py compares with the original.
function(decomp_add_unit target src_dir kind)
    # *.s: hand-written assembly of the original (armasm)
    file(GLOB_RECURSE sources CONFIGURE_DEPENDS "${src_dir}/*.cpp" "${src_dir}/*.c" "${src_dir}/*.s")
    if(NOT sources)
        return()
    endif()
    # <name>_Blob.cpp includes other source files, which are not compiled on their own then
    set(blobs ${sources})
    list(FILTER blobs INCLUDE REGEX "_Blob\\.cpp$")
    foreach(blob ${blobs})
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${blob}")
        get_filename_component(blob_dir "${blob}" DIRECTORY)
        file(STRINGS "${blob}" lines REGEX "^#include \".*\\.cpp\"")
        foreach(line ${lines})
            string(REGEX REPLACE "^#include \"(.*)\".*$" "${blob_dir}/\\1" included "${line}")
            list(REMOVE_ITEM sources "${included}")
        endforeach()
    endforeach()
    # PICA200 shaders (<name>.v.pica, optionally with <name>.g.pica): assembled with picasso into a C++ array
    file(GLOB_RECURSE shaders CONFIGURE_DEPENDS "${src_dir}/*.v.pica")
    foreach(vsh ${shaders})
        if(NOT DECOMP_PICASSO)
            message(FATAL_ERROR "picasso (devkitPro's PICA200 shader assembler) is needed for ${vsh}")
        endif()
        string(REGEX REPLACE "\\.v\\.pica$" "" base "${vsh}")
        set(inputs "${vsh}")
        if(EXISTS "${base}.g.pica")
            list(APPEND inputs "${base}.g.pica")
        endif()
        get_filename_component(name "${base}" NAME)
        set(out "${CMAKE_BINARY_DIR}/shaders/${target}/${name}.shbin.cpp")
        add_custom_command(OUTPUT "${out}"
            COMMAND Python3::Interpreter "${CMAKE_SOURCE_DIR}/tools/build/pica_build.py"
                    --picasso "${DECOMP_PICASSO}" -o "${out}" ${inputs}
            DEPENDS ${inputs} "${CMAKE_SOURCE_DIR}/tools/build/pica_build.py"
            COMMENT "Assembling the shader ${name}")
        list(APPEND sources "${out}")
    endforeach()
    # groups the original compiled together with --multifile (cmake/multifile_groups.txt): the last file of a group
    # is compiled with the others in front of it, so the command line has the order of the list
    set(groups_file "${CMAKE_SOURCE_DIR}/cmake/multifile_groups.txt")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${groups_file}")
    file(STRINGS "${groups_file}" groups REGEX "^[^#]")
    foreach(group ${groups})
        string(REGEX REPLACE "[ \t]+" ";" files "${group}")
        list(TRANSFORM files PREPEND "${CMAKE_SOURCE_DIR}/")
        list(GET files -1 last)
        if(NOT last IN_LIST sources)
            continue()
        endif()
        set(others ${files})
        list(REMOVE_AT others -1)
        foreach(file ${others})
            if(NOT file IN_LIST sources)
                message(FATAL_ERROR "multifile group of ${last}: ${file} is not a source of ${target}")
            endif()
        endforeach()
        list(REMOVE_ITEM sources ${others})
        set_property(SOURCE "${last}" APPEND PROPERTY COMPILE_OPTIONS --multifile ${others})
        set_property(SOURCE "${last}" APPEND PROPERTY OBJECT_DEPENDS ${others})
    endforeach()
    add_library(${target} OBJECT ${sources})
    set_target_properties(${target} PROPERTIES DECOMP_KIND ${kind})
    target_compile_definitions(${target} PRIVATE DECOMP_UNIT_${kind}=1)
    set_property(GLOBAL APPEND PROPERTY DECOMP_UNITS ${target})
endfunction()

# decomp_add_module(<name>)
# A CRO module (modules/<name>). The objects are built like any other unit. Packing them
# into <name>.cro needs CRO tools (a linker with the module's symbol table and a CRO
# packer), which are not part of this project; set DECOMP_MAKECRO to such a tool/script
# to enable the <name>_cro target.
function(decomp_add_module name)
    decomp_add_unit(module_${name} "${CMAKE_SOURCE_DIR}/modules/${name}/src" MODULE)
    if(NOT TARGET module_${name})
        return()
    endif()
    if(DECOMP_MAKECRO)
        add_custom_target(${name}_cro
            COMMAND ${DECOMP_MAKECRO}
                --module ${name}
                --objects "$<TARGET_OBJECTS:module_${name}>"
                --symbols "${DECOMP_CONFIG}/modules/${name}.json"
                --original "${DECOMP_ORIG}/cro/${name}.cro"
                --output "${CMAKE_BINARY_DIR}/cro/${name}.cro"
            COMMAND_EXPAND_LISTS
            DEPENDS module_${name}
            COMMENT "Building ${name}.cro")
        set_property(GLOBAL APPEND PROPERTY DECOMP_CRO_TARGETS ${name}_cro)
    endif()
endfunction()
