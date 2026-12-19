#!/usr/bin/env bash
#
# Builds an unsigned Vivace IPA for iPhone and iPad (arm64).
#
# The IPA has no code signature, so iOS can't install it as it is. Each
# developer signs it with their own Apple ID or certificate before they
# install it (see the iOS section of README.md). That is why the release
# workflow can build it without any Apple secret.
#
# Needs a Mac with Xcode, the ios kit of a vivace-qt-build release, and its
# host Qt, the macos kit of the same release.
#
# Env: QT_DIR (the ios kit), QT_HOST_DIR (the macos kit).
# Output: Vivace-ios-arm64-unsigned.ipa in the repository root.
set -euo pipefail

QT_DIR="${QT_DIR:-$HOME/Qt/6.12.0/ios}"
QT_HOST_DIR="${QT_HOST_DIR:-$HOME/Qt/6.12.0/macos}"

here="$(cd "$(dirname "$0")" && pwd)"
root="$(cd "$here/../.." && pwd)"
build="$root/build-ios-device"
ipa="$root/Vivace-ios-arm64-unsigned.ipa"

echo "== Configure (Xcode) =="
# The Xcode generator: only it embeds the FFmpeg frameworks into the app
# (see the iOS block of CMakeLists.txt).
"$QT_DIR/bin/qt-cmake" -S "$root" -B "$build" -G Xcode -DQT_HOST_PATH="$QT_HOST_DIR"

echo "== Build (Release, iphoneos, arm64, unsigned) =="
cmake --build "$build" --config Release -- \
    -sdk iphoneos -arch arm64 \
    CODE_SIGNING_ALLOWED=NO CODE_SIGNING_REQUIRED=NO CODE_SIGN_IDENTITY=""

app="$build/Release-iphoneos/vivace.app"
if [ ! -d "$app" ]; then
    echo "error: $app was not built" >&2
    exit 1
fi

echo "== Package $ipa =="
# An IPA is a zip of Payload/<app>.app. ditto keeps the symbolic links and
# the permissions of the frameworks.
stage="$(mktemp -d)"
trap 'rm -rf "$stage"' EXIT
mkdir "$stage/Payload"
cp -R "$app" "$stage/Payload/"
rm -f "$ipa"
(cd "$stage" && ditto -c -k --sequesterRsrc --keepParent Payload "$ipa")
echo "IPA written to $ipa"
