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
	$MINGW_PACKAGE_PREFIX-asciidoctor \
	|| die Failed to install dependencies

mkdir -p winbuild/package

cmake -S . -B winbuild \
	-DCMAKE_INSTALL_PREFIX="$(pwd)/winbuild/package" \
	-DCMAKE_BUILD_TYPE=Release \
	-GNinja \
	|| die Failed to configure

cmake --build winbuild || die Failed to build
cmake --build winbuild -t docs || die Failed to build

cmake --install winbuild || die Failed to deploy

MINGW_BIN_REGEXP="/$(echo "$MSYSTEM_PREFIX/bin" | sed 's_/_\\/_g')/"

find winbuild/package -name '*.dll' -or -name '*.exe' \
	| xargs ldd \
	| awk "(\$3 ~ $MINGW_BIN_REGEXP) { print \$3 }" \
	| sort -u \
	| xargs -I"{}" cp -uv "{}" winbuild/package/bin

QT6_TRANSLATIONS=`qmake6 -query | grep QT_INSTALL_TRANSLATIONS | cut -d':' -f2-`

cp -uv $QT6_TRANSLATIONS/qtbase_ru.qm winbuild/package/translations

