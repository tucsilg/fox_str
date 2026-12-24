#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
bin=$(mktemp)
trap 'rm -f "$bin"' EXIT
"${CXX:-g++}" -std=c++11 -Wall -Wextra -pedantic -I tests/host -I . tests/host/main.cpp -o "$bin"
"$bin"
