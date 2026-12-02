#!/bin/sh

BINARY=./monte_dentist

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

tab=$(printf '\t')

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

echo "Running monte_dentist tests..."
run_test "Help option" 0 "Usage:" -h
run_test "Default parameters" 0 "Annual expected return$tab: 15%"
run_test "Custom parameters" 0 "Annual expected return$tab: 12%" \
	-n 1000 -m 12.0 -v 8.0
run_test "Custom simulation count" 0 "Number of paths$tab$tab: 1000" -n 1000
run_test "PRNG fallback" 0 "Test mode enabled" -n 100 -t
run_test "User information" 0 "User and Permission Information:" -u
run_test "Zero simulations" 1 "Number of simulations must be positive" -n 0
run_test "Negative volatility" 1 "Volatility must be non-negative" -v -5.0
run_csv_test "CSV header" "scale,positive_return_pct,noise_to_signal" -n 100
check_csv_rows "CSV rows" '^1 [a-z]+,[0-9.]+,([0-9.]+|inf)$' -n 100
check_csv_rows "CSV rows with test mode" '^1 [a-z]+,[0-9.]+,([0-9.]+|inf)$' -n 100 -t

rows=$("$BINARY" -n 100 2>/dev/null | wc -l)
if [ "$rows" -eq 7 ]; then
	pass "Header plus one row per time scale"
else
	fail "Header plus one row per time scale" "expected 7 lines, got $rows"
fi

echo "Test summary: $passed passed, $failed failed."
[ "$failed" -eq 0 ]
