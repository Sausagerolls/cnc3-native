#!/bin/sh
# Starts the native game. usage: scripts/run-mac.sh <work folder> <your cnc3ep1.dat or cnc3game.dat> <your game folder> <your d3dx9_29.dll>
set -eu
[ $# -eq 4 ] || { sed -n '2p' "$0"; exit 2; }
exec "$1/cnc3-native" "$2" "$3" "$4"
