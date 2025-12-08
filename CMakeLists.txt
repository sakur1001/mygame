cmake_minimum_required(VERSION 3.21)



project(mygame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image CONFIG REQUIRED)


file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(${PROJECT_NAME} ${SOURCES} "src/Scene/TileMap.cpp" "src/Scene/TileMap.h")


target_include_directories(${PROJECT_NAME} PRIVATE 
    src
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    SDL2::SDL2 SDL2::SDL2main
    SDL2_image::SDL2_image
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E rm -rf "${TARGET_FILE_DIR}/assets"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "${TARGET_FILE_DIR}/assets"
    COMMENT "Copying assets folder to output directory..."
)
file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})
