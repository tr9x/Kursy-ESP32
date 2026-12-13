#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
tools=${TOOLS:-"$ANDROID_HOME/build-tools/35.0.0"}
jar=${JAR:-"$ANDROID_HOME/platforms/android-35/android.jar"}
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
mkdir "$work/classes"
"$tools/aapt2" compile --dir res -o "$work/res.zip"
"$tools/aapt2" link -I "$jar" --manifest AndroidManifest.xml -A assets -o "$work/raw.apk" "$work/res.zip"
javac --release 8 -encoding UTF-8 -cp "$jar" -d "$work/classes" Panel.java
"$tools/d8" --min-api 26 --lib "$jar" --output "$work" "$work"/classes/pl/z3r/zwozka/*.class
(cd "$work"; zip -q raw.apk classes.dex)
"$tools/zipalign" -f 4 "$work/raw.apk" "$work/aligned.apk"
key=${KEYSTORE:-"$HOME/.zwozka.p12"}
if [[ ! -f "$key" ]]; then
 keytool -genkeypair -alias zwozka -keyalg RSA -keysize 3072 -validity 10000 -dname "CN=Zwozka Android" -keystore "$key" -storepass:env STOREPASS
fi
apk=Zwozka-RC10.6.apk
"$tools/apksigner" sign --ks "$key" --ks-pass env:STOREPASS --out "$apk" "$work/aligned.apk"
"$tools/apksigner" verify --verbose --print-certs "$apk"
"$tools/aapt" dump badging "$apk" | head -10
