#!/usr/bin/env bash
#
# Ant Renamer Qt - remakes the screenshots of docs/screenshots/English and docs/screenshots/French (26 each).
#
# Run it after building the program: on Linux (preset "linux", folder build; no display needed, English and French are made
# at the same time) or from Git Bash or MSYS2 on Windows (MinGW build in build-mingw).
# It copies the program to a temporary folder (so your own settings are untouched: portable mode with its own ini
# and history), creates sample photos in C:\Photos\Brittany, or ~/antrenamer-demo on Linux (the path shown in the screenshots;
# the folder is recreated before each shot, delete it when done), and drives the program with the ANTREN_* variables
# (see docs/BUILDING.md). On Windows the Qt DLLs are taken from the build folder.
#
# Usage: scripts/make-screenshots.sh [--only about|dialogs|modern]
#   --only about    remakes only the four "About" screenshots (the only ones that show the version)
#   --only dialogs  remakes only the four screenshots of the Filter files and Set dates from EXIF dialogs
#   --only modern   everything except the classic layout
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ONLY=""; [ "${1:-}" = "--only" ] && ONLY="${2:-}"
case "$(uname -s)" in
  Linux) BUILD="$ROOT/build/app"; EXE=antrenamer-qt; PY=python3; DEMO="$HOME/antrenamer-demo"; export QT_QPA_PLATFORM=offscreen ;;
  *)     BUILD="$ROOT/build-mingw/app"; EXE=antrenamer-qt.exe; PY=python; DEMO=/c/Photos ;;
esac
[ -x "$BUILD/$EXE" ] || { echo "Build first: $BUILD/$EXE not found" >&2; exit 1; }
VERSION="$(head -n1 "$ROOT/VERSION" | tr -d '[:space:]')"

W="$(mktemp -d)"; trap 'rm -rf "$W"' EXIT
for l in English French; do cp -r "$BUILD" "$W/app-$l"; rm -rf "$W/app-$l"/*autogen "$W/app-$l/CMakeFiles"; done   # one copy per language: single-instance lock
mkdir -p "$W/src/Day1" "$W/src/Day2"
for n in 0412 0413 0414 0415 0416 0417; do
  : > "$W/src/Day1/IMG_$n.CR2"; : > "$W/src/Day1/IMG_$n.JPG"; : > "$W/src/Day1/IMG_$n.CR2.xmp"
done
for n in 0501 0502 0503 0504; do : > "$W/src/Day2/IMG_$n.CR2"; : > "$W/src/Day2/IMG_$n.JPG"; done
: > "$W/src/Day2/notes.txt"
"$PY" "$ROOT/scripts/make-sample-dates.py" "$W/dates"   # photos with an EXIF date for the Set dates dialog
cat > "$W/batch.arb" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<AntRenamer Version="$VERSION" Date="$(date +%F)">
 <Batch>
  <StrRepl Search="IMG_" Repl="2026_" AllOccurences="True" CaseSensitive="True" IncludeExt="False" OnlyExt="False" Wildcards="False"/>
  <StrIns Str="Brittany-" Pos="0" FromBegin="True" Ext="False"/>
 </Batch>
</AntRenamer>
EOF

# shot FILE ui(0 classic/1 modern) layout(0 tabs/1 bands/2 columns) theme(1 light/2 dark) WxH [ENV=value ...]
shot() {
  local name=$1 ui=$2 lay=$3 th=$4 size=$5; shift 5
  local app="$W/app-$LANG_NAME" pics="$DEMO"
  [ "$EXE" = antrenamer-qt ] && pics="$DEMO/$LANG_NAME"   # Linux: the two languages run at the same time
  # [hints] showPreview=false: in the classic layout the first preview shows a modal hint, which would hold the preview back
  printf '[General]\nlanguage=%s\n[hints]\nshowPreview=false\n[options]\nnewUi=%s\npageLayout=%s\ntheme=%s\n' "$LANG_NAME" \
    "$([ "$ui" = 1 ] && echo true || echo false)" "$lay" "$th" > "$app/antrenamer-qt.ini"
  rm -f "$app/antrenamer-qt-history.json"   # the undo history is kept between runs: the buttons would be active
  rm -rf "$pics/Brittany"; mkdir -p "$pics"; cp -rp "${SRC:-$W/src}" "$pics/Brittany"
  rm -f "$OUTDIR/$name.png"
  local files=("Brittany/Day1/*.CR2" "Brittany/Day1/*.JPG" "Brittany/Day2/*.CR2" "Brittany/Day2/*.JPG" "Brittany/Day2/*.txt")
  [ -n "${SRC:-}" ] && files=("Brittany/*.JPG" "Brittany/*.CR2" "Brittany/*.xmp" "Brittany/*.txt")
  ( cd "$pics" && env ANTREN_SHOT="$OUTDIR/$name.png" ANTREN_SIZE="$size" ANTREN_DELAY=4000 "$@" \
      "$app/$EXE" -b "$W/batch.arb" ${GO:+-g} ${SETDATES:+--set-dates-from-exif} -af "${files[@]}" ) >/dev/null 2>&1 || true   # exits with a crash code
  [ -f "$OUTDIR/$name.png" ] || { echo "MISSING $name" >&2; exit 1; }
}

shots() {
  LANG_NAME=$1
  OUTDIR="$ROOT/docs/screenshots/$LANG_NAME"; mkdir -p "$OUTDIR"
  for th in 1 2; do
    t=$([ $th = 1 ] && echo light || echo dark)
    if [ -z "$ONLY" ] || [ "$ONLY" = dialogs ] || [ "$ONLY" = modern ]; then
      shot filter-dialog-$t 1 0 $th 1000x600 ANTREN_DIALOG=filter
      SRC="$W/dates" SETDATES=1 shot set-dates-$t 1 0 $th 1000x600 ANTREN_DIALOG=setdates
    fi
    if [ -z "$ONLY" ] || [ "$ONLY" = modern ]; then
      shot help-$t    1 0 $th 1000x600 ANTREN_DIALOG=help ANTREN_HELPTOPIC=actions
      shot options-$t 1 0 $th 1000x600 ANTREN_DIALOG=options ANTREN_DTAB=0
    fi
    if [ -z "$ONLY" ]; then
      shot classic-ui-$t-files   0 0 $th 1000x600 ANTREN_PREVIEW=1
      shot classic-ui-$t-actions 0 0 $th 1000x720 ANTREN_TAB=1 ANTREN_ACTION=1
      GO=1 shot classic-ui-$t-log 0 0 $th 1000x600 ANTREN_TAB=2
    fi
    if [ -z "$ONLY" ] || [ "$ONLY" = modern ]; then
      shot modern-ui-$t-tabs-files   1 0 $th 1000x600 ANTREN_PREVIEW=1
      shot modern-ui-$t-tabs-actions 1 0 $th 1000x720 ANTREN_TAB=1 ANTREN_ACTION=1
      GO=1 shot modern-ui-$t-tabs-log 1 0 $th 1000x600 ANTREN_TAB=2
      shot modern-ui-$t-single-screen-bands   1 1 $th 1100x920 ANTREN_PREVIEW=1 ANTREN_ACTION=1
      shot modern-ui-$t-single-screen-columns 1 2 $th 1700x760 ANTREN_PREVIEW=1 ANTREN_ACTION=1
    fi
    if [ "$ONLY" != dialogs ]; then shot about-$t 1 0 $th 1000x600 ANTREN_DIALOG=about; fi
  done
}
if [ "$EXE" = antrenamer-qt ]; then
  shots English & en=$!
  shots French & fr=$!
  wait $en; wait $fr
  rm -rf "$DEMO/English/Brittany" "$DEMO/French/Brittany"
else
  shots English; shots French
  rm -rf "$DEMO/Brittany"
fi
echo "Done: screenshots of version $VERSION in docs/screenshots (delete $DEMO if you do not use it)."
