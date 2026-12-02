#!/bin/sh

BINARY=./rng_info

passed=0
failed=0
trap 'exit 1' 1 2 3 15

if [ ! -x "$BINARY" ]; then
	echo "Error: Binary '$BINARY' not found or not executable. Compile it first." >&2
	exit 1
fi

pass() {
	echo "[PASS] $1"
	passed=$((passed + 1))
}

fail() {
	echo "[FAIL] $1"
	[ -n "$2" ] && echo "       $2"
	failed=$((failed + 1))
}

# run_test <name> <expected exit> <expected output substring> [args...]
run_test() {
	name=$1
	expected_exit=$2
	expected_output=$3
	shift 3

	output=$("$BINARY" "$@" 2>&1)
	status=$?

	if [ "$status" -eq "$expected_exit" ] &&
		echo "$output" | grep -F -- "$expected_output" >/dev/null 2>&1; then
		pass "$name"
	else
		fail "$name" "expected exit $expected_exit and output containing '$expected_output'; got exit $status: $output"
	fi
}

echo "Running rng_info tests..."
run_test "Help option" 0 "Usage:" -h
run_test "Default behavior" 0 "Random Number Generator Information:"
run_test "RNG info option" 0 "Random Number Generator Information:" -r
run_test "User info option" 0 "User and Permission Information:" -u
run_test "Entropy info option" 0 "System Entropy Information:" -e
run_test "All info option" 0 "System Entropy Information:" -a
run_test "Invalid option" 1 "Usage:" -x

echo "Test summary: $passed passed, $failed failed."
[ "$failed" -eq 0 ]
