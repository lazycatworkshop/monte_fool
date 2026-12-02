#!/bin/sh

BINARY=./sp500_processor
INPUT=./sp_500_daily.csv

passed=0
failed=0
tmpdir=$(mktemp -d "${TMPDIR:-/tmp}/sp500.XXXXXX") || exit 1
trap 'rm -rf "$tmpdir"' 0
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

# check_returns <return type>
# The CSV must have the expected header and at least one data row.
check_returns() {
	type=$1
	output="$tmpdir/$type.csv"

	if ! "$BINARY" -t "$type" <"$INPUT" >"$output" 2>/dev/null; then
		fail "Generate $type returns" "processor returned a failure status"
		return
	fi

	header=$(head -n 1 "$output")
	lines=$(wc -l <"$output")
	if [ "$header" != "period,return,start_price,end_price,trading_days" ]; then
		fail "Generate $type returns" "unexpected header: $header"
	elif [ "$lines" -lt 2 ]; then
		fail "Generate $type returns" "no data rows generated"
	else
		pass "Generate $type returns"
	fi
}

# check_failure <name> <input file> [args...]
check_failure() {
	name=$1
	input=$2
	shift 2
	if "$BINARY" "$@" <"$input" >/dev/null 2>&1; then
		fail "$name" "expected a non-zero exit status"
	else
		pass "$name"
	fi
}

echo "Running sp500_processor tests..."
check_returns daily
check_returns monthly
check_returns yearly
check_returns decade
: >"$tmpdir/empty.csv"
check_failure "Invalid return type" "$INPUT" -t bogus
check_failure "Missing return type" "$INPUT"
check_failure "Empty input" "$tmpdir/empty.csv" -t daily

# Usage errors must not leak into the CSV stream on stdout.
stdout=$("$BINARY" -t bogus <"$INPUT" 2>/dev/null)
if [ -z "$stdout" ]; then
	pass "No stdout on usage error"
else
	fail "No stdout on usage error" "got: $stdout"
fi

echo "Test summary: $passed passed, $failed failed."
[ "$failed" -eq 0 ]
