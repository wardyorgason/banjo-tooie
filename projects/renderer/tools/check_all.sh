#!/bin/bash
# Every renderer check in one run (DEC-131), one summary line each:
#
#   ctest                 the unit tests                     gate: all pass
#   oracle                tools/model_oracle.sh (34 models)  gate: ok = models
#   oracle ward           tools/model_oracle.sh --set ward   tracker, no gate
#   gate                  bt_view <rom> all                  gate: failed=0
#   a6 cull/matching      tools/a6/a6_run.sh                 gate: Bcrop median <= 15.99
#   a6 play               CAPSET=play                        gate: Bcrop median <= 6.54
#   a6 ward               CAPSET=ward (Ward's F9 captures)   tracker, no gate
#
# Run from WSL in a worktree that has a native build (scripts/build.sh native):
#   bash tools/check_all.sh
# The exit status is the number of gated checks that failed.
#
# Each check's full output and a copy of its table go to $OUT (default
# tmp/render/t7/a3/check-<worktree folder>). The A6 tables and the default
# model oracle root are shared with other worktrees, so the copies in $OUT are
# the ones to keep. Environment:
#   BT_REPLAY     side B for A6 (default: this worktree's build/native/bt_replay)
#   ROM           the gate ROM
#   ORACLE_ROOT   root for the default oracle (default: model_oracle.sh's own)
#   A6_MATCHING_MAX, A6_PLAY_MAX   the A6 limits above
#   SKIP          checks to skip, e.g. SKIP="oracle-ward a6-ward"
#                 (names: ctest oracle oracle-ward gate a6-matching a6-play a6-ward)
set -u
SP="$(cd "$(dirname "$0")/.." && pwd)"
OUT="${OUT:-/home/ward/source/bt-bench/tmp/render/t7/a3/check-$(basename "$SP")}"
ROM="${ROM:-/home/ward/source/bt-bench/workers/gate/decompressed.us.z64}"
export BT_REPLAY="${BT_REPLAY:-$SP/build/native/bt_replay}"
A6_MATCHING_MAX="${A6_MATCHING_MAX:-15.99}"
A6_PLAY_MAX="${A6_PLAY_MAX:-6.54}"
SKIP="${SKIP:-}"
R=/home/ward/source/bt-bench/tmp/render/t7/a3
FAILS=0
SUMMARY=()

mkdir -p "$OUT"
cd "$SP" || exit 99

skip() { case " $SKIP " in *" $1 "*) return 0 ;; esac; return 1; }
# result <name> <pass|fail|info> <text>
result() {
    local tag="$2"
    [ "$tag" = fail ] && FAILS=$((FAILS + 1))
    SUMMARY+=("$(printf '%-17s %-4s %s' "$1" "$(echo "$tag" | tr a-z A-Z)" "$3")")
    echo "${SUMMARY[-1]}"
}
# le <a> <b>: a <= b as decimals
le() { awk -v a="$1" -v b="$2" 'BEGIN { exit !(a <= b) }'; }

if [ ! -x "$BT_REPLAY" ] || [ ! -x "$SP/build/native/bt_view" ]; then
    echo "no native build in $SP/build/native (run scripts/build.sh native)" >&2
    exit 99
fi

if ! skip ctest; then
    ctest --test-dir build/native --output-on-failure > "$OUT/ctest.log" 2>&1
    line=$(grep -E 'tests passed, [0-9]+ tests failed out of' "$OUT/ctest.log" | tail -n 1)
    failed=$(echo "$line" | sed -nE 's/.* ([0-9]+) tests failed.*/\1/p')
    if [ -n "$failed" ] && [ "$failed" -eq 0 ]; then
        result ctest pass "$line"
    else
        result ctest fail "${line:-no ctest summary (see $OUT/ctest.log)}"
    fi
fi

oracle_line() {  # <name> <log> <table> <gated: 1|0>
    local line models ok
    line=$(grep -E '^models=[0-9]+ ok=' "$2" | tail -n 1)
    models=$(echo "$line" | sed -nE 's/^models=([0-9]+).*/\1/p')
    ok=$(echo "$line" | sed -nE 's/.* ok=([0-9]+).*/\1/p')
    [ -f "$3" ] && cp "$3" "$OUT/$1-table.txt"
    if [ -z "$line" ]; then
        result "$1" "$([ "$4" = 1 ] && echo fail || echo info)" "no summary (see $2)"
    elif [ "$4" = 0 ]; then
        result "$1" info "$line"
    elif [ "$models" -gt 0 ] && [ "$ok" -eq "$models" ]; then
        result "$1" pass "$line"
    else
        result "$1" fail "$line"
    fi
}

if ! skip oracle; then
    ORACLE_ROOT="${ORACLE_ROOT:-$R/model-oracle}"
    ROOT="$ORACLE_ROOT" bash tools/model_oracle.sh > "$OUT/oracle.log" 2>&1
    oracle_line oracle "$OUT/oracle.log" "$ORACLE_ROOT/table.txt" 1
fi

if ! skip oracle-ward; then
    bash tools/model_oracle.sh --set ward > "$OUT/oracle-ward.log" 2>&1
    oracle_line "oracle ward" "$OUT/oracle-ward.log" "$R/model-oracle-ward/table.txt" 0
fi

if ! skip gate; then
    nice -n 19 build/native/bt_view "$ROM" all "$OUT/gate" > "$OUT/gate.log" 2>&1
    line=$(grep -E '^bt_view: models=' "$OUT/gate.log" | tail -n 1)
    if echo "$line" | grep -q ' failed=0 '; then
        result gate pass "${line#bt_view: }"
    else
        result gate fail "${line:-no summary (see $OUT/gate.log)}"
    fi
fi

a6() {  # <skip name> <CAPSET> <table dir> <max or empty>
    local name="a6 $2" med src reg
    skip "$1" && return
    CAPSET="$2" bash tools/a6/a6_run.sh > "$OUT/$1.log" 2>&1
    cp "$R/$3/table.txt" "$OUT/$1-table.txt" 2>/dev/null
    med=$(sed -nE 's/^median mean-abs-diff \(channel mean\): Bcrop=([0-9.]+).*/\1/p' "$OUT/$1-table.txt" 2>/dev/null)
    src=$(sed -nE 's/^median mean-abs-diff \(channel mean\): Bsrc=([0-9.]+).*/\1/p' "$OUT/$1-table.txt" 2>/dev/null)
    reg=$(sed -nE 's/^median Bsrc (worst32=.*)/\1/p' "$OUT/$1-table.txt" 2>/dev/null)
    local text="Bcrop median ${med:-?} Bsrc ${src:-?}; Bsrc ${reg:-region ?}"
    if [ -z "$med" ]; then
        result "$name" "$([ -n "$4" ] && echo fail || echo info)" "no table (see $OUT/$1.log)"
    elif [ -z "$4" ]; then
        result "$name" info "$text"
    elif le "$med" "$4"; then
        result "$name" pass "$text (limit $4)"
    else
        result "$name" fail "$text (limit $4)"
    fi
}
a6 a6-matching cull/matching a6 "$A6_MATCHING_MAX"
a6 a6-play play a6-play "$A6_PLAY_MAX"
a6 a6-ward ward a6-ward ""

echo
echo "== check_all summary ($SP, outputs in $OUT)"
printf '%s\n' "${SUMMARY[@]}"
echo "gated checks failed: $FAILS"
exit "$FAILS"
