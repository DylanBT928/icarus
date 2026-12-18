add_executable(kernel
    arch/x86_64/boot.nasm
    boot/multiboot2.cpp
    console/font.cpp
    console/terminal.cpp
    drivers/framebuffer.cpp
    kernel.cpp
)

# libstdc++ enables runtime assertions at -O0 but the kernel does not link its assertion handler
target_compile_definitions(kernel PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:_GLIBCXX_NO_ASSERTIONS>")

target_compile_options(kernel PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:
        -Wall;
        -Wextra;
        -ffreestanding;
        -fno-exceptions;
        -fno-rtti;
        -fno-stack-protector;
        -fno-pie;
        -mno-red-zone;
        -mno-mmx;
        -mno-sse;
        -mno-sse2;
        -mcmodel=small
    >"
    "$<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CONFIG:Debug>>:-O0;-g>"
    "$<$<AND:$<COMPILE_LANGUAGE:CXX>,$<NOT:$<CONFIG:Debug>>>:-O2>"
)

set(linker_script "${CMAKE_CURRENT_SOURCE_DIR}/arch/x86_64/linker.ld")

target_link_options(kernel PRIVATE
   -nostdlib
   -no-pie
   "LINKER:-T,${linker_script}"
   "LINKER:-z,max-page-size=0x1000"
)

target_link_libraries(kernel PRIVATE gcc)

set_property(TARGET kernel APPEND PROPERTY LINK_DEPENDS
   "${linker_script}"
)

target_include_directories(kernel PRIVATE "${PROJECT_SOURCE_DIR}/include")

set_target_properties(kernel PROPERTIES OUTPUT_NAME icarus)

install(TARGETS kernel RUNTIME DESTINATION boot)
