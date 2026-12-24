#!/bin/sh
set -eu

cd "$(dirname "$0")"

for board in siemens-sx1; do
	cmake -S . -B "build/$board" -DBOARD="$board"
	cmake --build "build/$board" --parallel
	install -m 644 "build/$board/bsl.bin" "../../boot/bsl-$board.bin"
done
