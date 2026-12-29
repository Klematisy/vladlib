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
    glew.c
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

set(GLFW_LIBRARY_TYPE OBJECT CACHE STRING "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/glfw")
add_dependencies(GraphicsAPI glfw)

target_include_directories(GraphicsAPI PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/GL/glew.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/glfw/include/"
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
