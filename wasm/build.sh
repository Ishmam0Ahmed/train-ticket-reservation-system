#!/usr/bin/env bash
# Rebuilds web/train.wasm from the unmodified main.cpp.
#
# Needs the WASI SDK (https://github.com/WebAssembly/wasi-sdk/releases, tested with 25.0)
# and Binaryen's wasm-opt (https://github.com/WebAssembly/binaryen/releases, version 123).
#   WASI_SDK=/path/to/wasi-sdk-25.0 ./wasm/build.sh
set -euo pipefail
cd "$(dirname "$0")/.."
: "${WASI_SDK:?Set WASI_SDK to the folder where the WASI SDK is unpacked}"
WASM_OPT="${WASM_OPT:-wasm-opt}"

"$WASI_SDK/bin/clang++" -Os -fno-exceptions -Wl,--strip-all \
  -o /tmp/train-raw.wasm main.cpp -x c wasm/asyncify_buf.c

# Asyncify lets the browser pause the program at every `cin` read and resume it
# once the user has typed a line.
"$WASM_OPT" /tmp/train-raw.wasm --all-features --asyncify \
  --pass-arg=asyncify-imports@wasi_snapshot_preview1.fd_read -Oz -o web/train.wasm

echo "Built web/train.wasm ($(wc -c < web/train.wasm) bytes)"
