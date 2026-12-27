#!/bin/sh
# Creates throwaway files for the tests of docs/BUILD_MACOS.md, in ~/antrenamer-test. Never touches an existing folder.
set -eu
T="$HOME/antrenamer-test"
if [ -e "$T" ]; then
    echo "$T already exists: move or delete it first." >&2
    exit 1
fi
mkdir -p "$T/basic" "$T/case" "$T/collision" "$T/sidecar" "$T/accents" "$T/folders/holiday_folder"
for i in 001 002 003; do echo "file $i" > "$T/basic/holiday_$i.txt"; done
for n in alpha bravo charlie; do echo "$n" > "$T/case/$n.txt"; done
echo one > "$T/collision/one.txt"
echo two > "$T/collision/two.txt"
for e in jpg CR2 xmp; do echo "$e" > "$T/sidecar/IMG_0001.$e"; done
echo accents > "$T/accents/été à Noël.txt"
echo inside > "$T/folders/holiday_folder/inside.txt"
echo "Test files created in $T"
