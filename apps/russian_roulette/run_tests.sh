#!/bin/sh

BINARY=./russian_roulette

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

echo "Running russian_roulette tests..."
run_test "Help option" 0 "Usage:" -h
run_test "Missing arguments" 1 "must be a positive integer"
run_test "Single trial" 0 "Total Trials: 1" -t 1
run_test "Multiple trials" 0 "Total Trials: 1000" -t 1000
run_test "Invalid trial count" 1 "must be a positive integer" -t 0
run_test "Removed pulls option" 1 "Usage:" -t 1 -p 1
run_test "Invalid option" 1 "Usage:" -x
run_csv_test "CSV header" "trial,survived" -t 1
check_csv_rows "CSV rows" '^[0-9]+,[0-9]+$' -t 50

rows=$("$BINARY" -t 50 2>/dev/null | wc -l)
if [ "$rows" -eq 51 ]; then
	pass "Header plus one row per trial"
else
	fail "Header plus one row per trial" "expected 51 lines, got $rows"
fi

# Mean survived pulls is (1-p)/p = 5 for p = 1/6.
mean=$("$BINARY" -t 100000 2>/dev/null | awk -F, 'NR > 1 { s += $2; n++ } END { printf "%.2f", s / n }')
if awk -v m="$mean" 'BEGIN { exit !(m > 4.8 && m < 5.2) }'; then
	pass "Mean pulls survived near 5"
else
	fail "Mean pulls survived near 5" "got $mean"
fi

echo "Test summary: $passed passed, $failed failed."
[ "$failed" -eq 0 ]
