cmake_minimum_required(VERSION 3.28)
project(vladlib)

set(CMAKE_CXX_STANDARD 20)

set(LINKING_TYPE STATIC CACHE STRING "Linking Type")
set(BUILD_TEST "ON" CACHE STRING "Build test" FORCE)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
endif()

set(Apple   "${CMAKE_SYSTEM_NAME}" STREQUAL "Darwin")
set(Linux   "${CMAKE_SYSTEM_NAME}" STREQUAL "Linux")
set(Windows "${CMAKE_SYSTEM_NAME}" STREQUAL "Windows")

set(GraphicsAPI_DIR   "${CMAKE_SOURCE_DIR}/src/vladlib/GraphicsAPI")
set(FontGeneratorDIR  "${CMAKE_SOURCE_DIR}/src/vladlib/FontGenerator")
set(DrawDIR           "${CMAKE_SOURCE_DIR}/src/vladlib/DrawUtils")

set(MSDFGEN_ATLAS_LIB  "${CMAKE_SOURCE_DIR}/extdeps/msdf-atlas-gen")

set(RENDERER_BACKEND "OPENGL")

add_library(vladlib ${LINKING_TYPE})

include_directories("${CMAKE_SOURCE_DIR}/src")

set(GAPI_LIBRARY_TYPE OBJECT)
add_subdirectory(${GraphicsAPI_DIR})
add_subdirectory(${FontGeneratorDIR})
add_subdirectory(${DrawDIR})

add_dependencies(vladlib GraphicsAPI)
add_dependencies(vladlib FontGenerator)
add_dependencies(vladlib DrawUtils)

message(STATUS ${CMAKE_BUILD_TYPE})
if (CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(vladlib PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang>:-w>
        $<$<CXX_COMPILER_ID:MSVC>:/W0>
    )

   # TODO: обмыслить момент с vla
   # target_compile_options(my_target PRIVATE
   #     -Wvla-extension
   #     -Werror=vla-extension
   # )

    message(STATUS "Warnings turned off")
    target_compile_definitions(vladlib PUBLIC "__VLADLIB_RELEASE__")
elseif(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(vladlib PUBLIC "__VLADLIB_DEBUG__")
endif()

linkGraphicsAPI(vladlib)
# linkFontGenerator(vladlib)
set(LINK_LIBRARIES
    DrawUtils
    GraphicsAPI
    FontGenerator
)


if (${Apple})
    message(STATUS "OS: MacOS")
    message(STATUS "ARCH: ${CMAKE_OSX_ARCHITECTURES}")
    add_compile_definitions("MACOS")

    target_link_libraries(vladlib PUBLIC
        "-framework Cocoa"
        "-framework IOKit"
        "${LINK_LIBRARIES}"
    )
elseif(${Linux})
    message("OS: Linux")
    message(STATUS "ARCH: ${CMAKE_SYSTEM_PROCESSOR}")
    add_compile_definitions("LINUX")

elseif(${Windows})
    message(STATUS "OS: Windows")
    message(STATUS "ARCH: ${CMAKE_SYSTEM_PROCESSOR}")
    add_compile_definitions("WIN32")

    target_link_libraries(vladlib
        "${CMAKE_SOURCE_DIR}/extdeps/glfw/lib-vc2022/glfw3.lib"
        "${LINK_LIBRARIES}"
    )
endif()


if (${BUILD_TEST})
    project(VLADLIB_TEST)

    add_subdirectory("${CMAKE_SOURCE_DIR}/src/Test/vladoom/")

    add_executable(VLADLIB_TEST src/Test/main.cpp)
    # add_dependencies(VLADLIB_TEST vladoom)

    target_link_libraries(VLADLIB_TEST vladoom vladlib)
endif ()
