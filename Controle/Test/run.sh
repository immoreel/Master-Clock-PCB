#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for t in test app;do
 c++ -std=c++17 -Wall -O2 -I. "$t.cpp" -o "$tmp/$t"
 (cd "$tmp" && "./$t")
done
