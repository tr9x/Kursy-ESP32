#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
python3 build.py
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
touch "$tmp/LittleFS.h" "$tmp/esp_partition.h"
g++ -std=c++17 -Wall -O2 -I"$tmp" tests/storage.cpp -o "$tmp/storage"
"$tmp/storage"
python3 tests/browser.py
python3 tests/demo.py
python3 tests/pwa.py
python3 tests/layout.py
if [[ -f Android/Zwozka-RC10.6.apk ]]; then
 TEST_APK=Android/Zwozka-RC10.6.apk python3 tests/browser.py
 python3 tests/redmi.py
fi
