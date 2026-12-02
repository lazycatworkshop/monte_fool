#!/bin/sh

BINARY=./check_dice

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

# run_csv_test <name> <expected stdout line> [args...]
# Only stdout is examined, as a pipeline would see it.
run_csv_test() {
	name=$1
	expected=$2
	shift 2

	output=$("$BINARY" "$@" 2>/dev/null)
	status=$?
	if [ "$status" -eq 0 ] && echo "$output" | grep -Fx -- "$expected" >/dev/null 2>&1; then
		pass "$name"
	else
		fail "$name" "expected stdout line '$expected'; got exit $status: $output"
	fi
}

# check_csv_rows <name> <row regex> [args...]
# Stdout must hold a header plus at least one row, all matching the regex.
check_csv_rows() {
	name=$1
	regex=$2
	shift 2

	output=$("$BINARY" "$@" 2>/dev/null)
	status=$?
	rows=$(echo "$output" | tail -n +2)
	if [ "$status" -ne 0 ]; then
		fail "$name" "expected exit 0, got exit $status"
	elif [ -z "$rows" ]; then
		fail "$name" "no data rows on stdout"
	elif echo "$rows" | grep -qvE "$regex"; then
		fail "$name" "row not matching '$regex': $rows"
	else
		pass "$name"
	fi
}

echo "Running check_dice tests..."
run_test "Help option" 0 "Usage:" -h
run_test "Basic roll" 0 "Dice Roll Results for 100 rolls" -r 100
run_test "Verbose roll" 0 "Starting simulation of 50 dice rolls" -r 50 -v
run_test "Large roll" 0 "Dice Roll Results for 10000 rolls" -r 10000
run_test "Invalid option" 1 "Usage:" -x
run_test "Zero rolls" 1 "must be a positive integer" -r 0
run_csv_test "CSV header" "side,count,percentage" -r 100
check_csv_rows "CSV rows" '^[1-6],[0-9]+,[0-9.]+$' -r 100
check_csv_rows "CSV rows with verbose" '^[1-6],[0-9]+,[0-9.]+$' -r 100 -vv

total=$("$BINARY" -r 100 2>/dev/null | awk -F, 'NR > 1 { s += $2 } END { print s }')
if [ "$total" = "100" ]; then
	pass "Counts add up to the number of rolls"
else
	fail "Counts add up to the number of rolls" "expected 100, got $total"
fi

echo "Test summary: $passed passed, $failed failed."
[ "$failed" -eq 0 ]
