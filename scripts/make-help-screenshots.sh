#!/usr/bin/env bash
#
# Ant Renamer Qt - remakes the screenshots of the help (app/help/img: *_en.png and *_fr.png).
#
# Run it after building the program: on Linux (preset "linux", folder build; no display needed, English and French are made at
# the same time) or from Git Bash or MSYS2 on Windows (MinGW build in build-mingw). Python with Pillow and numpy cuts the
# pictures; without them the raw shots are kept in the folder given by --shots, to be cut by make-help-crops.py elsewhere. Like make-screenshots.sh it works on a copy of the program with its own portable settings, so your own
# settings and history are untouched, and it drives the program with the ANTREN_* variables (see docs/BUILDING.md). The sample
# folder is C:\arshots\Paris, or ~/antrenamer-demo on Linux (the path shown in the pictures): it is recreated before each shot, delete it when done.
# The toolbar strips (tabs_*, filestoolbar_*, batchtoolbar_*, logtoolbar_*) are cut out of wide window shots (strip_*) by
# make-help-crops.py: they are exactly as wide as their buttons.
#
# Made here: files_page, actions_page, log_page, modern_tabs, modern_bands, modern_columns, options_display, options_files,
# options_processing, options_events, options_language, filter_dialog, setdates_dialog, find_dialog, adddialog, and the four strips.
# Not made here (they do not change): the 24 x 24 icons, icons_sets.png (every icon set), addfilesoptions.png.
#
# Usage: scripts/make-help-screenshots.sh [--modern] [--shots FOLDER]
#   --modern        only the modern layout, the options and the dialogs (not the classic layout, its strips and Add folders)
#   --shots FOLDER  keep the raw shots in FOLDER and do not cut them
set -euo pipefail
MODERN=""; KEEP=""
while [ $# -gt 0 ]; do
  case "$1" in
    --modern) MODERN=1 ;;
    --shots) KEEP="$2"; shift ;;
    *) echo "Unknown option: $1" >&2; exit 2 ;;
  esac
  shift
done
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
case "$(uname -s)" in
  Linux) BUILD="$ROOT/build/app"; EXE=antrenamer-qt; PY=python3; DEMO="$HOME/antrenamer-demo"; export QT_QPA_PLATFORM=offscreen ;;
  *)     BUILD="$ROOT/build-mingw/app"; EXE=antrenamer-qt.exe; PY=python; DEMO=/c/arshots ;;
esac
[ -x "$BUILD/$EXE" ] || { echo "Build first: $BUILD/$EXE not found" >&2; exit 1; }
OUT="$ROOT/app/help/img"

W="$(mktemp -d)"; trap 'rm -rf "$W"' EXIT
for l in English French; do cp -r "$BUILD" "$W/app-$l"; rm -rf "$W/app-$l"/*autogen "$W/app-$l/CMakeFiles"; done   # one copy per language: single-instance lock
mkdir -p "$W/src" "$W/shots"
for f in IMG_4012.CR2 IMG_4012.JPG IMG_4013.CR2 IMG_4013.JPG IMG_4014.JPG IMG_4015.JPG IMG_4016.JPG IMG_4017.JPG IMG_4018.JPG \
         IMG_4019.JPG "Notes voyage.txt"; do : > "$W/src/$f"; done
"$PY" "$ROOT/scripts/make-sample-dates.py" "$W/dates"   # photos with an EXIF date for the Set dates dialog
VERSION="$(head -n1 "$ROOT/VERSION" | tr -d '[:space:]')"
cat > "$W/log.arb" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<AntRenamer Version="$VERSION" Date="$(date +%F)">
 <Batch>
  <Enum Mask="Paris %num%%ext%" Start="1" Digits="3" Incr="1" Restart="False" SharePairs="False"/>
 </Batch>
</AntRenamer>
EOF

# shot NAME ui(0 classic/1 modern) layout(0 tabs/1 bands/2 columns) WxH [ENV=value ...]  (light theme, Modern icon set)
# SRC=folder (default $W/src) is copied to C:\arshots\Paris; GO=1 runs the batch; BATCH=file.arb loads it; ARGS="..." adds
# parameters.
shot() {
  local name=$1 ui=$2 lay=$3 size=$4; shift 4
  local app="$W/app-$LANG_NAME" pics="$DEMO"
  [ "$EXE" = antrenamer-qt ] && pics="$DEMO/$LANG_NAME"   # Linux: the two languages run at the same time
  # [hints] showPreview=false: in the classic layout the first preview shows a modal hint, which would hold the preview back
  printf '[General]\nlanguage=%s\n[hints]\nshowPreview=false\n[options]\nnewUi=%s\npageLayout=%s\ntheme=1\n' "$LANG_NAME" \
    "$([ "$ui" = 1 ] && echo true || echo false)" "$lay" > "$app/antrenamer-qt.ini"
  rm -f "$app/antrenamer-qt-history.json"   # the undo history is kept between runs: the buttons would be active
  rm -rf "$pics/Paris"; mkdir -p "$pics"; cp -rp "${SRC:-$W/src}" "$pics/Paris"
  rm -f "$W/shots/$name.png"
  local pattern="Paris/*"; [ -n "${SRC:-}" ] && pattern="Paris/*.JPG"   # the dates sample: the pictures, then the rest
  local more=(); [ -n "${SRC:-}" ] && more=("Paris/*.CR2" "Paris/*.xmp" "Paris/*.txt")
  ( cd "$pics" && env ANTREN_SHOT="$W/shots/$name.png" ANTREN_SIZE="$size" ANTREN_DELAY=4000 "$@" \
      "$app/$EXE" ${BATCH:+-b "$BATCH"} ${GO:+-g} ${SETDATES:+--set-dates-from-exif} -af "$pattern" "${more[@]}" ) \
      >/dev/null 2>&1 || true   # exits with a crash code
  [ -f "$W/shots/$name.png" ] || { echo "MISSING $name" >&2; exit 1; }
}

shots() {
  LANG_NAME=$1
  s=$([ "$LANG_NAME" = English ] && echo en || echo fr)
  if [ -z "$MODERN" ]; then
  shot files_page_$s   0 0 680x430 ANTREN_PREVIEW=1 ANTREN_ACTION=6
  shot actions_page_$s 0 0 800x430 ANTREN_TAB=1 ANTREN_ACTION=6
  BATCH="$W/log.arb" GO=1 shot log_page_$s 0 0 680x430 ANTREN_TAB=2
  fi
  shot modern_tabs_$s    1 0 660x430  ANTREN_PREVIEW=1 ANTREN_ACTION=6
  shot modern_bands_$s   1 1 720x600  ANTREN_PREVIEW=1 ANTREN_ACTION=6
  shot modern_columns_$s 1 2 1000x440 ANTREN_PREVIEW=1 ANTREN_ACTION=6
  if [ -z "$MODERN" ]; then
  # wide windows for the toolbar strips: in French the first row is wider than the 680 pixels of the page shots
  shot strip_files_$s   0 0 1000x300 ANTREN_PREVIEW=1 ANTREN_ACTION=6
  shot strip_actions_$s 0 0 1000x300 ANTREN_TAB=1 ANTREN_ACTION=6
  shot strip_log_$s     0 0 1000x300 ANTREN_TAB=2
  shot adddialog_$s 1 0 1000x600 ANTREN_DIALOG=adddialog
  fi
  n=0
  for tab in display files processing events language; do
    shot options_${tab}_$s 1 0 1000x600 ANTREN_DIALOG=options ANTREN_DTAB=$n; n=$((n + 1))
  done
  shot filter_dialog_$s 1 0 1000x600 ANTREN_DIALOG=filter
  shot find_dialog_$s 1 0 1000x600 ANTREN_DIALOG=find
  SRC="$W/dates" SETDATES=1 shot setdates_dialog_$s 1 0 1000x600 ANTREN_DIALOG=setdates
}
if [ "$EXE" = antrenamer-qt ]; then
  shots English & en=$!
  shots French & fr=$!
  wait $en; wait $fr
  rm -rf "$DEMO/English/Paris" "$DEMO/French/Paris"
else
  shots English; shots French
  rm -rf "$DEMO/Paris"
fi
if [ -n "$KEEP" ]; then mkdir -p "$KEEP"; cp "$W"/shots/*.png "$KEEP/"; echo "Raw shots in $KEEP"; exit 0; fi
"$PY" "$ROOT/scripts/make-help-crops.py" "$W/shots" "$OUT"
echo "Done: help screenshots of version $VERSION in app/help/img (delete $DEMO if you do not use it)."
