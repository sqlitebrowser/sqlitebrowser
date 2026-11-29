#!/usr/bin/env bash

set -euo pipefail

if [ "$#" -ne 2 ]; then
    echo "Usage: $0 <Qt version> <install prefix>" >&2
    exit 1
fi

QT_VERSION=$1
PREFIX=$2

MODULES=(qtbase qtsvg qtimageformats qt5compat qttools qttranslations)
BASE_URL="https://download.qt.io/official_releases/qt/${QT_VERSION%.*}/$QT_VERSION/submodules"

WORK_DIR=$(mktemp -d)
trap 'rm -rf "$WORK_DIR"' EXIT
cd "$WORK_DIR"

for MODULE in "${MODULES[@]}"; do
    ARCHIVE="$MODULE-everywhere-src-$QT_VERSION.tar.xz"
    curl -fLsS --retry 3 -o "$ARCHIVE" "$BASE_URL/$ARCHIVE"
    SHA256=$(curl -fsS --retry 3 "$BASE_URL/$ARCHIVE.sha256" | awk '{print $1}')
    if [ -z "$SHA256" ]; then
        echo "::error::Could not get the SHA-256 of $ARCHIVE."
        exit 1
    fi
    echo "$SHA256  $ARCHIVE" | sha256sum --check --strict
    tar -xf "$ARCHIVE"
    rm "$ARCHIVE"
done

mkdir build-qtbase && cd build-qtbase
"../qtbase-everywhere-src-$QT_VERSION/configure" \
    -prefix "$PREFIX" \
    -release \
    -opensource -confirm-license \
    -nomake examples -nomake tests \
    -xcb -bundled-xcb-xinput \
    -openssl-runtime \
    -cups -fontconfig -glib -icu \
    -qt-harfbuzz -qt-libjpeg -qt-libpng -qt-pcre \
    -no-gtk
cmake --build . --parallel
cmake --install .
cd ..

QTTOOLS_OPTIONS=(
    -no-feature-assistant
    -no-feature-clang
    -no-feature-designer
    -no-feature-distancefieldgenerator
    -no-feature-kmap2qmap
    -no-feature-pixeltool
    -no-feature-qdbus
    -no-feature-qdoc
    -no-feature-qev
    -no-feature-qtattributionsscanner
    -no-feature-qtdiag
    -no-feature-qtplugininfo
)

for MODULE in "${MODULES[@]:1}"; do
    OPTIONS=()
    if [ "$MODULE" = "qttools" ]; then
        OPTIONS=("${QTTOOLS_OPTIONS[@]}")
    fi
    mkdir "build-$MODULE" && cd "build-$MODULE"
    "$PREFIX/bin/qt-configure-module" "../$MODULE-everywhere-src-$QT_VERSION" "${OPTIONS[@]}"
    cmake --build . --parallel
    cmake --install .
    cd ..
done
