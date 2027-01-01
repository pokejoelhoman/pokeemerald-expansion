#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
if [[ ${1:-} == --clean ]]; then
    python3 -c "import shutil; shutil.rmtree('build/firered', ignore_errors=True)"
fi
python3 tools/kanto_data.py
python3 tools/johto_data.py
python3 tools/hoenn_data.py
rm -f pokefirered.gba
make BUILD=firered -j"${JOBS:-6}"
test -s pokefirered.gba
