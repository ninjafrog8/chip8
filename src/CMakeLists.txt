# add_library(src STATIC)

# target_include_directories(src PUBLIC)

# target_link_libraries(engine PUBLIC SDL3::SDL3)

add_executable(application
    "main.cpp"
)

# target_link_libraries(application PRIVATE src)
