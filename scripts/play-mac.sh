#!/bin/bash
# Main program of the installed Mac app. scripts/cnc3.sh fills in the names between @. Your game files are inside the app; saves and logs are in your Library folder.
set -eu
contents="$(cd "$(dirname "$0")/.." && pwd)"; data="${contents}/Resources/GameData"; home="${HOME}/Library/Application Support/@NAME@"; logs="${HOME}/Library/Logs/@NAME@"; mkdir -p "${home}/Saves" "${logs}"
export CNC3_SAVE_DIR="${home}/Saves"
case " $* " in *" -window "*) export CNC3_SCREEN="window" ;; *) export CNC3_SCREEN="${CNC3_SCREEN:-full}" ;; esac
cd "${home}"; exec "${contents}/MacOS/CNC3" "${data}/@PROGRAM@" "${data}" "${contents}/Resources/d3dx9_29.dll" > "${logs}/log.txt" 2>&1
