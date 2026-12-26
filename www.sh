#!/bin/sh
# etar125's site uploader - etar125.ru
#    DO WHAT THE FUCK YOU WANT TO BUT IT'S NOT MY FAULT PUBLIC LICENSE
#                    Version 1, October 2013
#
# Copyright (C) 2026 etar125 Admanse <tutrak2@gmail.com>
#
# Everyone is permitted to copy and distribute verbatim or modified
# copies of this license document, and changing it is allowed as long
# as the name is changed.
#
#   DO WHAT THE FUCK YOU WANT TO BUT IT'S NOT MY FAULT PUBLIC LICENSE
#   TERMS AND CONDITIONS FOR COPYING, DISTRIBUTION AND MODIFICATION
#
#  0. You just DO WHAT THE FUCK YOU WANT TO.
#
#  1. Do not hold the author(s), creator(s), developer(s) or
#     distributor(s) liable for anything that happens or goes wrong
#     with your use of the work.

VERSION="0.1.0"

clean () {
    rm -r dst
}

build () {
    [ -e "dst" ] && echo "dst exists, aborting" && exit 1
    ssgc src dst || { echo "build failed"; exit 1; }
}

rebuild () {
    rm -rf dst
    build || exit 1
}

upload () {
    [ -e "dst" ] && [ -e ".env" ] && [ -e "ftpauto.sh" ] ||
    { echo "upload failed"; exit 1; }
    if [ -e ".ftpauto" ]; then
        cp -r .ftpauto dst/ || { echo "upload failed"; exit 1; }
    fi
    cp ftpauto.sh dst/
    cp .env dst/
    cd dst
    ./ftpauto.sh || { echo "upload failed"; exit 1; }
    cd ..
    [ -e ".ftpauto.bak" ] && rm -r ".ftpauto.bak"
    [ -e ".ftpauto" ] && mv ".ftpauto" ".ftpauto.bak"
    mv dst/.ftpauto ./
    rm -r dst
}

full () {
    build && upload || exit 1
}

if [ "$1" = "clean" ] || [ "$1" = "c" ]; then
    clean
elif [ "$1" = "build" ] || [ "$1" = "b" ]; then
    build
elif [ "$1" = "rebuild" ] || [ "$1" = "r" ]; then
    rebuild
elif [ "$1" = "upload" ] || [ "$1" = "u" ]; then
    upload
elif [ "$1" = "full" ] || [ "$1" = "f" ]; then
    full
else
    echo "www.sh v${VERSION} by etar125"
    echo "Usage: $0 command"
    echo "  build   b"
    echo "  rebuild r"
    echo "  clean   c"
    echo "  upload  u"
    echo "  full    f"
    exit 1
fi
