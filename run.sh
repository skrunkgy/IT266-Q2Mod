#! /usr/bin/sh

QUAKE2DIR="$HOME/Games/Quake 2"

mkdir "$QUAKE2DIR/SAW" 2>/dev/null
cp release/baseq2/game.so "$QUAKE2DIR/SAW/"
"$QUAKE2DIR/quake2" +set game SAW
