#!/bin/sh

BINARY=./get_stats

passed=0
failed=0
trap 'exit 1' 1 2 3 15

for bin in ./get_stats ./moving_total; do
	if [ ! -x "$bin" ]; then
		echo "Error: Binary '$bin' not found or not executable. Compile it first." >&2
		exit 1
	fi
done

pass() {
	echo "[PASS] $1"
	passed=$((passed + 1))
}

fail() {
	echo "[FAIL] $1"
	[ -n "$2" ] && echo "       $2"
	failed=$((failed + 1))
}

# run_test <name> <expected exit> <stdin> <expected output substring> [args...]
run_test() {
	name=$1
	expected_exit=$2
	input=$3
	expected_output=$4
	shift 4

	output=$(printf '%b' "$input" | "$BINARY" "$@" 2>&1)
	status=$?

	if [ "$status" -eq "$expected_exit" ] &&
		echo "$output" | grep -F -- "$expected_output" >/dev/null 2>&1; then
		pass "$name"
	else
		fail "$name" "expected exit $expected_exit and output containing '$expected_output'; got exit $status: $output"
	fi
}

# run_exact <name> <expected exit> <stdin> <expected stdout> [args...]
run_exact() {
	name=$1
	expected_exit=$2
	input=$3
	expected_output=$(printf '%b' "$4")
	shift 4

	output=$(printf '%b' "$input" | "$BINARY" "$@" 2>/dev/null)
	status=$?

	if [ "$status" -eq "$expected_exit" ] &&
		[ "$output" = "$expected_output" ]; then
		pass "$name"
	else
		fail "$name" "expected exit $expected_exit and output '$expected_output'; got exit $status: $output"
	fi
}

echo "Running get_stats tests..."
run_test "Sample standard deviation" 0 \
	"id,return,volume\n1,10.0,100\n2,20.0,150\n3,30.0,200" \
	"Standard Deviation: 10.000000" -c return -s sample
run_test "Population standard deviation" 0 \
	"id,return,volume\n1,10.0,10.0\n2,20.0,20.0\n3,30.0,30.0" \
	"Standard Deviation: 8.164966" -c volume -s population
run_test "Missing -c option" 1 "" "" -s sample
run_test "Nonexistent column" 1 "id,return,volume\n" "" -c profit -s sample
run_test "Empty input" 1 "" "" -c return -s sample

BINARY=./moving_total
DATA="id,return\n1,10\n2,20\n3,30\n4,40\n"

echo "Running moving_total tests..."
run_exact "Window of 2" 0 "$DATA" \
	"id,return,moving_total\n2,20,30.000000\n3,30,50.000000\n4,40,70.000000" \
	-c return -p 2
run_exact "Window of 1 echoes values" 0 "$DATA" \
	"id,return,moving_total\n1,10,10.000000\n2,20,20.000000\n3,30,30.000000\n4,40,40.000000" \
	-c return -p 1
run_exact "Window equal to row count" 0 "$DATA" \
	"id,return,moving_total\n4,40,100.000000" -c return -p 4
run_exact "Window larger than row count prints header only" 0 "$DATA" \
	"id,return,moving_total" -c return -p 5
run_exact "Custom new column name" 0 "$DATA" \
	"id,return,total2\n2,20,30.000000\n3,30,50.000000\n4,40,70.000000" \
	-c return -p 2 -n total2
run_exact "Negative values" 0 "id,return\n1,-5\n2,3\n3,-1\n" \
	"id,return,moving_total\n2,3,-2.000000\n3,-1,2.000000" -c return -p 2
run_exact "CRLF line endings" 0 "id,return\r\n1,10\r\n2,20\r\n" \
	"id,return,moving_total\n2,20,30.000000" -c return -p 2
run_test "Help option" 0 "" "Usage:" -h
run_test "Missing -c option" 1 "$DATA" "required" -p 2
run_test "Missing -p option" 1 "$DATA" "required" -c return
run_test "Zero period" 1 "$DATA" "required" -c return -p 0
run_test "Negative period" 1 "$DATA" "required" -c return -p -3
run_test "Nonexistent column" 1 "$DATA" "not found in header" -c profit -p 2
run_test "Unexpected operand" 1 "$DATA" "unexpected operand" -c return -p 2 extra
run_test "Unknown option" 1 "$DATA" "Usage:" -x
run_test "Empty input" 1 "" "No input data" -c return -p 2

echo "Test summary: $passed passed, $failed failed."
[ "$failed" -eq 0 ]
