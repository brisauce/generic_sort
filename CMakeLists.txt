cmake_minimum_required(VERSION 3.22.1)

project(
generic_sort 
VERSION 0.1.0
LANGUAGES C
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Debug)
add_executable(${PROJECT_NAME} main.c CLI.c quicksort.c swap.c compare.c generate_array.c free_arena.c)
configure_file(${PROJECT_NAME}Config.h.in ${PROJECT_NAME}Config.h)

list(APPEND MY_INCLUDE_DIRECTORIES ${PROJECT_SOURCE_DIR})
list(APPEND MY_INCLUDE_DIRECTORIES ${PROJECT_BUILD_DIR})

target_link_libraries(${PROJECT_NAME} PRIVATE quadmath)
target_link_libraries(${PROJECT_NAME} PRIVATE m)
# target_compile_options(${PROJECT_NAME} PRIVATE -Werror)

# target_compile_options(${PROJECT_NAME} PRIVATE -fsanitize=address)
# target_link_options(${PROJECT_NAME} PRIVATE -fsanitize=address)
# target_compile_options(${PROJECT_NAME} PRIVATE -fsanitize=undefined)
# target_link_options(${PROJECT_NAME} PRIVATE -fsanitize=undefined)


target_include_directories(${PROJECT_NAME}
        PRIVATE ${MY_INCLUDE_DIRECTORIES}
)
