cmake_minimum_required(VERSION 3.28)
project(GraphicsAPI)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenGL REQUIRED)

set(WINDOW_LIB glfw CACHE INTERNAL "Window library")

function(linkGraphicsAPI tgt)
    target_link_libraries(${tgt}
        PUBLIC  GraphicsAPI
        PRIVATE ${WINDOW_LIB})
endfunction()

set(GAPI_LIBRARY_TYPE STATIC CACHE STRING "")
message(STATUS "GraphicsAPI library type: ${GAPI_LIBRARY_TYPE}")

add_library(GraphicsAPI ${GAPI_LIBRARY_TYPE}
    buffers.cpp
    renderer.cpp
    shader.cpp
    texture.cpp
    logger.cpp
    preprocessor.cpp
    graphics_api_opengl.cpp
    glfw_window.cpp
    ${LOGGER_LIBRARY}
)

target_compile_definitions(GraphicsAPI PRIVATE __VLADLIB_GLFW__)
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(GraphicsAPI PRIVATE __GLDEBUG__)
endif()

# if(TARGET Logger)
#     target_link_libraries(GraphicsAPI PRIVATE Logger)
#     target_compile_definitions(GraphicsAPI PRIVATE GL_LOGGER_EXISTS)
# elseif(LOGGER_INCLUDE_DIR AND LOGGER_LIBRARY)
#     target_include_directories(GraphicsAPI PRIVATE
#         ${LOGGER_INCLUDE_DIR})
#     target_link_libraries(GraphicsAPI PRIVATE
#         ${LOGGER_LIBRARY})
#     target_compile_definitions(GraphicsAPI PRIVATE GL_LOGGER_EXISTS)
# endif()
include(FetchContent)
FetchContent_Declare(GLEW
    URL      https://github.com/nigels-com/glew/releases/download/glew-2.1.0/glew-2.1.0.zip
    URL_HASH SHA256=2700383d4de2455f06114fbaf872684f15529d4bdc5cdea69b5fb0e9aa7763f1
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_Declare(GLFW
    URL      https://github.com/glfw/glfw/releases/download/3.5.1/glfw-3.5.1.zip
    URL_HASH SHA256=ea79bc5feffc254c87291980c2d0bce9acebb68c4983b79f961dcd2cb8a611a0
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(GLFW_LIBRARY_TYPE OBJECT CACHE STRING "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(GLEW GLFW)
target_sources(GraphicsAPI PRIVATE ${glew_SOURCE_DIR}/src/glew.c)
# add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/glfw")
# add_dependencies(GraphicsAPI glfw)

target_include_directories(GraphicsAPI PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${glew_SOURCE_DIR}/include"
    "${LOGGER_INCLUDE_DIR}"
)

# if (${Apple})
    target_compile_options(GraphicsAPI PRIVATE -w)

    target_link_libraries(GraphicsAPI PRIVATE
        "-framework Cocoa"
        "-framework IOKit"
        ${WINDOW_LIB}
        OpenGL::GL
    )
# elseif(${Linux})
#     target_compile_options(GraphicsAPI PRIVATE -w)

#     target_link_libraries(GraphicsAPI
#         "-framework Cocoa"
#         "-framework IOKit"
#         OpenGL::GL
#     )
# elseif(${Windows})
#     target_compile_options(GraphicsAPI PRIVATE /w)

#     target_link_libraries(GraphicsAPI
#         opengl32
#         user32
#         gdi32
#         shell32
#     )
# endif()
