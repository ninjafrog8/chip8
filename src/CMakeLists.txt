# add_library(chip8 STATIC)

# target_include_directories(chip8 PUBLIC src)

# target_link_libraries(chip8 PUBLIC SDL2::SDL2)

add_executable(application
    "main.c"
)

target_link_libraries(application PRIVATE SDL2::SDL2main SDL2::SDL2)
