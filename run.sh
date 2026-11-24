#! /usr/bin/sh

QUAKE2DIR="$HOME/Games/Quake 2"

mkdir "$QUAKE2DIR/SAW" 2>/dev/null
cp release/baseq2/game.so "$QUAKE2DIR/SAW/"
cp release/quake2 release/q2ded "$QUAKE2DIR/" # altering some changes exec
"$QUAKE2DIR/quake2" +set game SAW $@
