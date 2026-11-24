add_executable(main c/main.c ${CMAKE_SOURCE_DIR}/boot/boot2.S)
target_link_libraries(main PRIVATE startup)

set_target_properties(main PROPERTIES SUFFIX ".elf" OUTPUT_NAME "blink")

target_compile_options(main PRIVATE
    ${CPU_FLAGS} -ffreestanding -Wall -Wextra -Os -g
    -ffunction-sections -fdata-sections
)
target_link_options(main PRIVATE
    ${CPU_FLAGS} -nostdlib -ffreestanding
    -T${CMAKE_SOURCE_DIR}/linker/linker.ld
    -Wl,--gc-sections
    -Wl,-Map=${CMAKE_BINARY_DIR}/blink.map
    -Wl,--no-warn-rwx-segments
)
set_target_properties(main PROPERTIES LINK_DEPENDS ${CMAKE_SOURCE_DIR}/linker/linker.ld)

add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:main> ${CMAKE_BINARY_DIR}/blink.bin
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/../../tools/bin2uf2.py
            ${CMAKE_BINARY_DIR}/blink.bin ${CMAKE_BINARY_DIR}/blink.uf2
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:main>
    VERBATIM
)

# Rust build, separate from the C firmware target above.
set(RUST_TARGET_DIR ${CMAKE_BINARY_DIR}/cargo)
set(RUST_STATIC_LIBRARY
    ${RUST_TARGET_DIR}/thumbv6m-none-eabi/release/librust_blink.a
)

add_custom_command(
    OUTPUT ${RUST_STATIC_LIBRARY}
    COMMAND ${CARGO_EXECUTABLE} build
            --manifest-path ${CMAKE_SOURCE_DIR}/Cargo.toml
            --release
            --target thumbv6m-none-eabi
            --target-dir ${RUST_TARGET_DIR}
    DEPENDS
        ${CMAKE_SOURCE_DIR}/Cargo.toml
        ${CMAKE_SOURCE_DIR}/src/rust/lib.rs
        ${CMAKE_SOURCE_DIR}/src/rust/startup.rs
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Building Rust firmware library"
    VERBATIM
)

add_custom_target(rust_firmware DEPENDS ${RUST_STATIC_LIBRARY})

add_executable(main_rust ${CMAKE_SOURCE_DIR}/boot/boot2.S)
add_dependencies(main_rust rust_firmware)
target_link_libraries(main_rust PRIVATE ${RUST_STATIC_LIBRARY})

set_target_properties(main_rust PROPERTIES SUFFIX ".elf" OUTPUT_NAME "blink_rust")

target_compile_options(main_rust PRIVATE
    ${CPU_FLAGS} -ffreestanding -Wall -Wextra -Os -g
    -ffunction-sections -fdata-sections
)
target_link_options(main_rust PRIVATE
    ${CPU_FLAGS} -nostdlib -ffreestanding
    -T${CMAKE_SOURCE_DIR}/linker/linker.ld
    -Wl,--gc-sections
    -Wl,-u,RUST_VECTOR_TABLE
    -Wl,-Map=${CMAKE_BINARY_DIR}/blink_rust.map
    -Wl,--no-warn-rwx-segments
)
set_target_properties(main_rust PROPERTIES
    LINK_DEPENDS ${CMAKE_SOURCE_DIR}/linker/linker.ld
)

add_custom_command(TARGET main_rust POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:main_rust>
            ${CMAKE_BINARY_DIR}/blink_rust.bin
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/../../tools/bin2uf2.py
            ${CMAKE_BINARY_DIR}/blink_rust.bin
            ${CMAKE_BINARY_DIR}/blink_rust.uf2
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:main_rust>
    VERBATIM
)