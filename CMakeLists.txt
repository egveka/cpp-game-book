cmake_minimum_required(VERSION 3.16)

project(TimberEnhanced LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SFML 2 REQUIRED COMPONENTS graphics window system audio)

add_executable(Timber-Enhanced Timber/Timber-Enhanced.cpp)
target_link_libraries(Timber-Enhanced PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
)

foreach(asset_dir IN ITEMS graphics fonts sound)
    add_custom_command(TARGET Timber-Enhanced POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/Timber/${asset_dir}"
            "$<TARGET_FILE_DIR:Timber-Enhanced>/${asset_dir}"
        VERBATIM
    )
endforeach()
