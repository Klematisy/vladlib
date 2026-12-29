
# BUILD_TYPE - variable for specifying the build type {Release, Debug}
# Basic build type
BUILD_TYPE ?= Release
LINKING_TYPE ?= STATIC

THIS_MAKEFILE=$(lastword $(MAKEFILE_LIST))
THIS_DIR=$(dir $(realpath $(THIS_MAKEFILE)))

VENV_DIR=venv
VENV_PYTHON=$(VENV_DIR)/bin/python
VENV_PIP=$(VENV_DIR)/bin/pip
ARCH := $(shell uname -m)

ifeq ($(BUILD_TYPE), Debug)
	BUILD_SYMBOL=d
endif

FREETYPE_LIB=-DFREETYPE_LIBRARY=$(THIS_DIR)compiled/freetype/lib/libfreetype$(BUILD_SYMBOL).a \
			 -DFREETYPE_INCLUDE_DIRS=$(THIS_DIR)compiled/freetype/include

MSDFATLASGEN_LIB=-DMSDF_ATLAS_GEN_LIBRARY="$(THIS_DIR)compiled/msdf-atlas-gen/build/libmsdf-atlas-gen.a"	\
				 -DMSDFGEN_LIBRARIES="$(THIS_DIR)compiled/msdf-atlas-gen/build/msdfgen/libmsdfgen-core.a;$(THIS_DIR)compiled/msdf-atlas-gen/build/msdfgen/libmsdfgen-ext.a"

download:
	python3.13 -m venv $(VENV_DIR)
	$(VENV_PIP) install requests
	$(VENV_PYTHON) install_script.py

build_dependencies:
	# cmake -S downloads/freetype -B downloads/freetype/build 			       	                            \
	# 	-DCMAKE_OSX_ARCHITECTURES=$(ARCH) -DCMAKE_INSTALL_PREFIX=$(PWD)/src/vladlib/FontGenerator/freetype \
	# 	-DCMAKE_BUILD_TYPE=$(BUILD_TYPE) -DFT_DISABLE_BZIP2=ON -DFT_DISABLE_BROTLI=ON                      \
	# 	-DFT_DISABLE_HVF=ON -DFT_DISABLE_ZLIB=ON -DFT_DISABLE_BZIP2=ON                                     \
	# 	-DFT_DISABLE_PNG=ON -DFT_DISABLE_HARFBUZZ=ON -DFT_DISABLE_BROTLI=ON
	# cmake --build downloads/freetype/build --parallel
	# cmake --install downloads/freetype/build

	# cmake -S downloads/msdf-atlas-gen -B downloads/msdf-atlas-gen/build \
	# 	-DCMAKE_OSX_ARCHITECTURES=$(ARCH) $(FREETYPE_LIB)               \
	# 	-DCMAKE_BUILD_TYPE=$(BUILD_TYPE) 								\
	# 	-DMSDF_ATLAS_USE_VCPKG=OFF -DMSDF_ATLAS_USE_SKIA=OFF			\
	# 	-DMSDF_ATLAS_DYNAMIC_RUNTIME=ON -DBUILD_SHARED_LIBS=OFF			\
	# 	-DMSDF_ATLAS_BUILD_STANDALONE=OFF -DMSDF_ATLAS_INSTALL=ON       \
	# 	-DCMAKE_INSTALL_PREFIX="$(PWD)/src/vladlib/FontGenerator/msdf-atlas-gen"
	# cmake --build downloads/msdf-atlas-gen/build --parallel
	# cmake --install downloads/msdf-atlas-gen/build

	cp -R downloads/msdf-atlas-gen      src/vladlib/FontGenerator/
	cp -R downloads/freetype            src/vladlib/FontGenerator/

	cp    downloads/stb/stb_image.h     src/vladlib/GraphicsAPI/OpenGL
	cp -R downloads/glfw                src/vladlib/GraphicsAPI/OpenGL
	cp -R downloads/glew/include/GL     src/vladlib/GraphicsAPI/OpenGL
	cp    downloads/glew/src/glew.c     src/vladlib/GraphicsAPI/OpenGL
	cp -R downloads/glm                 src/vladlib/DrawUtils/


clear_dependencies:
	sudo rm -rf downloads/freetype/build
	sudo rm -rf downloads/msdf-atlas-gen/build

configure:
	cmake -S . -B build	                    \
		-DCMAKE_EXPORT_COMPILE_COMMANDS=ON	\
		-DCMAKE_BUILD_TYPE=$(BUILD_TYPE)	\
		-DCMAKE_OSX_ARCHITECTURES=$(ARCH) 	\
		-DLINKING_TYPE=$(LINKING_TYPE)      \
		-DCMAKE_INSTALL_PREFIX=$(PWD)
build:
	cmake --build build --parallel

run:
	./build/VLADLIB_TEST

clear:
	rm -rf dbuild rbuild build

clear_copies:
	rm -rf src/vladlib/FontGenerator/freetype
	rm -rf src/vladlib/FontGenerator/msdf-atlas-gen
	rm -rf src/vladlib/GraphicsAPI/OpenGL/glfw
	rm -rf src/vladlib/GraphicsAPI/OpenGL/GL
	rm -rf src/vladlib/GraphicsAPI/OpenGL/glew.c
	rm -rf src/vladlib/DrawUtils/glm
	
clear_all:
	sudo rm -rf dbuild rbuild build venv compiled downloads
	rm -rf src/vladlib/FontGenerator/freetype
	rm -rf src/vladlib/FontGenerator/msdf-atlas-gen
	rm -rf src/vladlib/GraphicsAPI/OpenGL/glfw
	rm -rf src/vladlib/GraphicsAPI/OpenGL/GL
	rm -rf src/vladlib/GraphicsAPI/OpenGL/glew.c
	rm -rf src/vladlib/DrawUtils/glm
