cmake_minimum_required(VERSION 3.24)
project(CPPRefresher LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

## GLFW
set(GLFW_BUILD_DOCS OFF CACHE INTERNAL "")
set(GLFW_BUILD_TESTS OFF CACHE INTERNAL "")
set(GLFW_BUILD_EXAMPLES OFF CACHE INTERNAL "")
set(GLFW_INSTALL OFF CACHE INTERNAL "")

FetchContent_Declare(
  glfw
  GIT_REPOSITORY https://github.com/glfw/glfw
  GIT_TAG 3.4
  SYSTEM
)

FetchContent_MakeAvailable(glfw)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.c")
file(GLOB_RECURSE SHADERS CONFIGURE_DEPENDS "src/shaders/*.glsl")

set(GEN_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated_shaders")
file(MAKE_DIRECTORY ${GEN_DIR})

set(GENERATED_HEADERS "")
set(MASTER_HEADER_CONTENT "// Automatically generated shader manifest\n#pragma once\n\n")

foreach(GLSL_PATH ${SHADERS})
    get_filename_component(SHADER_FILE_NAME ${GLSL_PATH} NAME_WE)
    
    string(TOUPPER "${SHADER_FILE_NAME}_SHADER_SRC" VAR_NAME)
    
    set(OUT_HEADER_FILE "${GEN_DIR}/${SHADER_FILE_NAME}.h")
    
    file(READ "${GLSL_PATH}" SHADER_CONTENTS)

    file(GENERATE
      OUTPUT "${OUT_HEADER_FILE}"
      CONTENT "inline const char* ${VAR_NAME} = R\"(${SHADER_CONTENTS})\";\n")

    list(APPEND GENERATED_HEADERS "${OUT_HEADER_FILE}")
    
    string(APPEND MASTER_HEADER_CONTENT "#include \"${SHADER_FILE_NAME}.h\"\n")
endforeach()

file(WRITE "${GEN_DIR}/shaders.h" "${MASTER_HEADER_CONTENT}")

message("Sources: ${SOURCES}")

message("Shaders: ${SHADERS}") # Fixed typo from SHADER_FILES to matching variable SHADERS

add_executable(${PROJECT_NAME} ${SOURCES} ${GENERATED_HEADERS})

target_include_directories(${PROJECT_NAME} PRIVATE include ${GEN_DIR})

target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
