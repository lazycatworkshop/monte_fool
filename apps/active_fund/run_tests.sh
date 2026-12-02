#!/bin/sh

BINARY=./active_fund_sim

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

# check_decreasing <name> [args...]
# The number of remaining funds must never grow from one year to the next.
check_decreasing() {
	name=$1
	shift

	output=$("$BINARY" "$@" 2>/dev/null)
	status=$?
	if [ "$status" -ne 0 ]; then
		fail "$name" "expected exit 0, got exit $status: $output"
		return
	fi

	prev=""
	for year in 1 2 3 4 5; do
		current=$(echo "$output" |
			awk -F, -v y="$year" '$1 == y { print $2 }')
		if [ -z "$current" ]; then
			fail "$name" "missing output for year $year"
			return
		fi
		if [ -n "$prev" ] && [ "$current" -gt "$prev" ]; then
			fail "$name" "year $year has $current funds, more than $prev in the previous year"
			return
		fi
		prev=$current
	done
	pass "$name"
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

echo "Running active_fund_sim tests..."
run_test "Default parameters" 0 "Number of Funds: 1010"
run_test "Default skill and luck" 0 "Luck Std Dev: 0.100000"
run_test "Help option" 0 "Usage:" -h
run_test "Invalid option" 1 "Usage:" -z
run_csv_test "CSV header" "year,remaining_funds"
check_csv_rows "CSV rows" '^[0-9]+,[0-9]+$'
check_decreasing "Default funds decrease"
check_decreasing "Custom funds decrease" -m 0.05 -s 0.02 -l 0.01 -L 0.15

echo "Test summary: $passed passed, $failed failed."
[ "$failed" -eq 0 ]
