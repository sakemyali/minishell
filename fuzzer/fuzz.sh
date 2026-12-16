#!/bin/sh
set -eu

here=$(cd "$(dirname "$0")" && pwd)
cpus=${FUZZ_CPUS:-0,1,2,3}
jobs=$(echo "$cpus" | tr , "\n" | wc -l | tr -d " ")

usage() {
	echo "usage: $0 build|campaign|report|attribute|regress|replay|explain|corpus|recheck|coverage|test|probe <minishell-src> [args]" >&2
	echo "       $0 trees <minishell-repo> <base-commit> <out-dir>" >&2
	exit 2
}

build_image() {
	src=$(cd "$1" && pwd)
	ctx="$here/.build/$(basename "$src")"
	mkdir -p "$ctx"
	rsync -a --delete --exclude .git --exclude /fuzzer --exclude '*.o' --exclude '*.a' --exclude minishell "$src/" "$ctx/src/"
	rsync -a --delete "$here/docker" "$here/fuzz" "$here/tests" "$ctx/"
	rsync -a --delete "$here/../tests/fuzz/" "$ctx/corpus/"
	tag="shell-fuzz:$(cd "$ctx" && find src fuzz docker corpus tests -type f -print0 | sort -z | xargs -0 cat | sha1sum | cut -c1-12)"
	DOCKER_BUILDKIT=0 docker build -q --cpuset-cpus "$cpus" --memory 4g --memory-swap 4g -f "$ctx/docker/Dockerfile" -t "$tag" "$ctx" >/dev/null
	echo "$tag"
}

run_box() {
	cpu=$1
	tag=$2
	shift 2
	docker run --rm -i --network none --user 10001:10001 \
		--cap-drop ALL --security-opt no-new-privileges \
		--pids-limit 256 --memory 4g --memory-swap 4g \
		--cpuset-cpus "$cpu" --cpus 1 \
		--read-only \
		--tmpfs /work:rw,exec,size=256m,mode=1777 \
		--tmpfs /tmp:rw,exec,size=256m,mode=1777 \
		--tmpfs /scratch:rw,exec,size=512m,mode=1777 \
		"$tag" "$@"
}

trees() {
	mkdir -p "$3"
	i=0
	for c in $(git -C "$1" rev-list --reverse "$2"..HEAD -- "*.c" "*.h" Makefile); do
		i=$((i + 1))
		rm -rf "$3/f$i"
		mkdir -p "$3/f$i"
		git -C "$1" archive "$c" | tar -x -C "$3/f$i"
	done
	rm -rf "$3/f0"
	mkdir -p "$3/f0"
	git -C "$1" archive "$2" | tar -x -C "$3/f0"
	echo "$3/f0 to $3/f$i"
}

[ $# -ge 1 ] && [ "$1" = trees ] && { [ $# -eq 4 ] || usage; trees "$2" "$3" "$4"; exit 0; }
[ $# -ge 2 ] || usage
cmd=$1
src=$2
shift 2
tag=$(build_image "$src")
first_cpu=${cpus%%,*}

campaign() {
	out="$here/results/$1"
	shift
	mkdir -p "$out"
	w=0
	for cpu in $(echo "$cpus" | tr , ' '); do
		run_box "$cpu" "$tag" python3 -m fuzz.cli campaign --worker $w --workers "$jobs" "$@" >"$out/worker$w.jsonl" &
		w=$((w + 1))
	done
	wait
	cat "$out"/worker*.jsonl | run_box "$first_cpu" "$tag" python3 -m fuzz.cli report | tee "$out/report.txt"
}

attribute() {
	out="$here/results/$1"
	shift
	names=""
	for dir in "$src" "$@"; do
		name=$(basename "$dir")
		names="$names,$name"
		t=$(build_image "$dir")
		w=0
		for cpu in $(echo "$cpus" | tr , ' '); do
			run_box "$cpu" "$t" python3 -m fuzz.cli recheck --label "$name" <"$out/worker$w.jsonl" >"$out/recheck-$name-$w.jsonl" &
			w=$((w + 1))
		done
		wait
	done
	cat "$out"/worker*.jsonl "$out"/recheck-*.jsonl | run_box "$first_cpu" "$tag" python3 -m fuzz.cli attribute --builds "${names#,}" | tee "$out/attribution.txt"
}

regress() {
	label=$1
	base=$2
	shift 2
	campaign "$label" "$@" >/dev/null
	t=$(build_image "$base")
	w=0
	for cpu in $(echo "$cpus" | tr , ' '); do
		run_box "$cpu" "$t" python3 -m fuzz.cli recheck --label base <"$out/worker$w.jsonl" >"$out/regress-$w.jsonl" &
		w=$((w + 1))
	done
	wait
	cat "$out"/worker*.jsonl "$out"/regress-*.jsonl | run_box "$first_cpu" "$tag" python3 -m fuzz.cli regress | tee "$out/regress.txt"
}

case $cmd in
regress) regress "$@" ;;
build) echo "$tag" ;;
attribute) attribute "$@" ;;
campaign) campaign "$@" ;;
report) cat "$here/results/$1"/worker*.jsonl | run_box "$first_cpu" "$tag" python3 -m fuzz.cli report ;;
replay | explain | corpus | coverage | recheck) run_box "$first_cpu" "$tag" python3 -m fuzz.cli "$cmd" "$@" ;;
test) run_box "$first_cpu" "$tag" python3 -m unittest discover -s /opt/tests -t /opt "$@" ;;
probe) run_box "$first_cpu" "$tag" "$@" ;;
*) usage ;;
esac
