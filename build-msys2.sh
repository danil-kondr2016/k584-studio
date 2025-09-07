#!/bin/bash

BASE_DIR=$(pwd)

function die {
	echo $@
	cd $BASE_DIR
	exit -1
}

MINGW_PACKAGE_PREFIX=
case "$MSYSTEM" in
	MINGW64) MINGW_PACKAGE_PREFIX=mingw-w64-x86_64;;
	MINGW32) MINGW_PACKAGE_PREFIX=mingw-w64-i686;;
	CLANG64) MINGW_PACKAGE_PREFIX=mingw-w64-clang-x86_64;;
	CLANGARM64) MINGW_PACKAGE_PREFIX=mingw-w64-clang-aarch64;;
	UCRT64) MINGW_PACKAGE_PREFIX=mingw-w64-ucrt-x86_64;;
esac

pacman --needed --noconfirm -S git \
	$MINGW_PACKAGE_PREFIX-{toolchain,cmake,ninja,qt6-base,qt6-svg} \
	$MINGW_PACKAGE_PREFIX-qt6-{tools,translations} \
	$MINGW_PACKAGE_PREFIX-libcbor \
	$MINGW_PACKAGE_PREFIX-fmt \
	$MINGW_PACKAGE_PREFIX-libsigc++-3.0 \
	$MINGW_PACKAGE_PREFIX-asciidoctor \
	$MINGW_PACKAGE_PREFIX-nsis \
	|| die Failed to install dependencies

cmake -S . -B winbuild \
	-DCMAKE_BUILD_TYPE=Release \
	-GNinja \
	|| die Failed to configure

cmake --build winbuild -t package || die Failed to build
