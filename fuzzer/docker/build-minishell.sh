#!/bin/sh
set -eu
src=$1
out=$2
mkdir -p "$out"
for variant in asan cov; do
	rm -rf "/opt/build/$variant"
	mkdir -p "/opt/build/$variant"
	cp -r "$src/." "/opt/build/$variant/"
	case $variant in
	asan) flags="-Wall -Wextra -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined" ;;
	cov) flags="-Wall -Wextra -g -O0 --coverage" ;;
	esac
	make -s -C "/opt/build/$variant" CFLAGS="$flags" >/dev/null 2>"$out/warnings-$variant.txt"
	cp "/opt/build/$variant/minishell" "$out/minishell-$variant"
done
