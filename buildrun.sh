#! /usr/bin/sh

QUAKE2DIR="$HOME/Games/Quake 2"

make
mkdir "$QUAKE2DIR/mod" 2>/dev/null
cp release/baseq2/game.so "$QUAKE2DIR/mod/"
"$QUAKE2DIR/quake2" +set game mod
