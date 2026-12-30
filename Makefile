# BUILD_TYPE = CMAKE_BUILD_TYPE
# Basic build type
BUILD_TYPE ?= Release
LINKING_TYPE ?= STATIC
ARCH := $(shell uname -m)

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
