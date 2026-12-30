cmake_minimum_required(VERSION 3.28)
project(FontGenerator)

function(linkFontGenerator tgt)
    target_link_libraries(${tgt}
        PUBLIC  FontGenerator
        PRIVATE freetype msdf-atlas-gen)
endfunction()

add_library(FontGenerator OBJECT
    font.cpp
    font_tile.cpp
    language_tile_set.cpp
    logger.cpp

    font_generator.h
    logger.h
)

set(FT_DISABLE_BZIP2 ON)
set(FT_DISABLE_BROTLI ON)
set(FT_DISABLE_HVF ON)
set(FT_DISABLE_ZLIB ON)
set(FT_DISABLE_BZIP2 ON)
set(FT_DISABLE_PNG ON)
set(FT_DISABLE_HARFBUZZ ON)
set(FT_DISABLE_BROTLI ON)

set(MSDF_ATLAS_USE_VCPKG OFF)
set(MSDF_ATLAS_USE_SKIA OFF)
set(MSDF_ATLAS_BUILD_STANDALONE OFF)
set(MSDFGEN_DISABLE_PNG ON)
set(MSDFGEN_DISABLE_SVG ON)

include(FetchContent)
FetchContent_Declare(Freetype
    URL      https://download.savannah.gnu.org/releases/freetype/freetype-2.14.1.tar.gz
    URL_HASH SHA256=174d9e53402e1bf9ec7277e22ec199ba3e55a6be2c0740cb18c0ee9850fc8c34
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(Freetype)

add_library(Freetype::Freetype ALIAS freetype)

FetchContent_Declare(MSDF-ATLAS-GEN
    GIT_REPOSITORY https://github.com/Chlumsky/msdf-atlas-gen.git
    GIT_TAG        v1.3)
FetchContent_MakeAvailable(MSDF-ATLAS-GEN)

# add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/freetype)
# add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen)

# add_dependencies(freetype)
# add_dependencies(msdf-atlas-gen)

target_include_directories(FontGenerator PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen/msdfgen"
    "${CMAKE_CURRENT_SOURCE_DIR}/msdf-atlas-gen"
)

target_link_libraries(FontGenerator PRIVATE
    freetype
    msdf-atlas-gen
)
