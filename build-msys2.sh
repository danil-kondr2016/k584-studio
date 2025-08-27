#!/bin/bash

BASE_DIR=$(pwd)

function die {
	echo $@
	cd $BASE_DIR
	exit -1
}

function get_version {
	cpp -E - << EOF | grep '^@' | sed 's/\" \"//g; s/^@ \"//; s/\"$//'
#include "src/version.h"
@ K584_STUDIO_VERSION_STRING
EOF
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
	$MINGW_PACKAGE_PREFIX-asciidoctor \
	$MINGW_PACKAGE_PREFIX-7zip \
	|| die Failed to install dependencies

mkdir -p winbuild/K584Studio

cmake -S . -B winbuild \
	-DCMAKE_INSTALL_PREFIX="$(pwd)/winbuild/K584Studio" \
	-DCMAKE_BUILD_TYPE=Release \
	-GNinja \
	|| die Failed to configure

cmake --build winbuild || die Failed to build
cmake --build winbuild -t docs || die Failed to build

cmake --install winbuild || die Failed to deploy

MINGW_BIN_REGEXP="/$(echo "$MSYSTEM_PREFIX/bin" | sed 's_/_\\/_g')/"

find winbuild/K584Studio -name '*.dll' -or -name '*.exe' \
	| xargs ldd \
	| awk "(\$3 ~ $MINGW_BIN_REGEXP) { print \$3 }" \
	| sort -u \
	| xargs -I"{}" cp -uv "{}" winbuild/K584Studio/bin

QT6_TRANSLATIONS=`qmake6 -query | grep QT_INSTALL_TRANSLATIONS | cut -d':' -f2-`

cp -uv $QT6_TRANSLATIONS/qtbase_ru.qm winbuild/K584Studio/translations

DISTR_NAME="K584Studio-v$(get_version).7z"
pushd winbuild
7z -y a "../$DISTR_NAME" K584Studio
popd
