add_library(startup OBJECT vector_table.c)
target_include_directories(startup PUBLIC include)
target_compile_options(startup PRIVATE
    ${CPU_FLAGS} -ffreestanding -Os -g
    -ffunction-sections -fdata-sections
)