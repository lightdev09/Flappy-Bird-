cmake_minimum_required(VERSION 3.20)

project(FlappyBird LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(TINYGL_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)

set(SDL_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/SDL")
set(TINYGL_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/TinyGL")
if(NOT EXISTS "${SDL_SOURCE_DIR}/CMakeLists.txt" OR
   NOT EXISTS "${TINYGL_SOURCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "Dependencies are missing. Run: git submodule update --init --recursive")
endif()

function(apply_tinygl_compatibility_patch source_file marker original replacement)
    file(READ "${source_file}" source_contents)
    string(FIND "${source_contents}" "${marker}" marker_position)
    if(NOT marker_position EQUAL -1)
        return()
    endif()

    string(FIND "${source_contents}" "${original}" original_position)
    if(original_position EQUAL -1)
        message(FATAL_ERROR "TinyGL compatibility patch context not found in ${source_file}")
    endif()

    string(REPLACE "${original}" "${replacement}" source_contents "${source_contents}")
    file(WRITE "${source_file}" "${source_contents}")
endfunction()

set(TINYGL_TEXTURE_SOURCE "${TINYGL_SOURCE_DIR}/src/texture.cpp")
apply_tinygl_compatibility_patch(
    "${TINYGL_TEXTURE_SOURCE}"
    "if (!std::filesystem::exists(imagePath))"
    "if (std::filesystem::exists(imagePath))"
    "if (!std::filesystem::exists(imagePath))"
)

set(TINYGL_SHAPES_SOURCE "${TINYGL_SOURCE_DIR}/include/tinygl/shapes.hpp")
file(READ "${TINYGL_SHAPES_SOURCE}" TINYGL_SHAPES_CONTENTS)
set(TINYGL_NEWLINE "\n")
string(FIND "${TINYGL_SHAPES_CONTENTS}" "\r\n" TINYGL_CRLF_POSITION)
if(NOT TINYGL_CRLF_POSITION EQUAL -1)
    set(TINYGL_NEWLINE "\r\n")
endif()
apply_tinygl_compatibility_patch(
    "${TINYGL_SHAPES_SOURCE}"
    "void setPosition(glm::vec2 pos)"
    "  Texture* getTexture()const;"
    "  Texture* getTexture()const;${TINYGL_NEWLINE}  void setPosition(glm::vec2 pos){position =pos;};${TINYGL_NEWLINE}  glm::vec2 getPosition(){return position;}"
)

add_subdirectory("${SDL_SOURCE_DIR}" EXCLUDE_FROM_ALL)
add_subdirectory("${TINYGL_SOURCE_DIR}" EXCLUDE_FROM_ALL)

add_executable(FlappyBird
    src/main.cpp
    src/bird/bird.cpp
    src/window/window.cpp
    src/piller/piller.cpp
    src/random/random.cpp
)
target_compile_features(FlappyBird PRIVATE cxx_std_20)
target_link_libraries(FlappyBird PRIVATE TinyGL::TinyGL)

if(TARGET SDL2::SDL2main)
    target_link_libraries(FlappyBird PRIVATE SDL2::SDL2main)
endif()

target_link_libraries(FlappyBird PRIVATE SDL2::SDL2)

if(TARGET SDL2)
    add_custom_command(TARGET FlappyBird POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL2>
            $<TARGET_FILE_DIR:FlappyBird>
    )
endif()

add_custom_command(TARGET FlappyBird POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:FlappyBird>/assets
)
