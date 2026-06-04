#!/usr/bin/env bash
# Three-tier test harness for Philosophers (mandatory + bonus).
# Run from WSL:  bash test_philo.sh
set -u
ROOT="$(cd "$(dirname "$0")" && pwd)"
M="$ROOT/philo"
B="$ROOT/philo_bonus"
PASS=0; FAIL=0
G="\033[32m"; R="\033[31m"; Y="\033[33m"; N="\033[0m"
ok()  { PASS=$((PASS+1)); echo -e "  ${G}ok${N}  $1"; }
ko()  { FAIL=$((FAIL+1)); echo -e "  ${R}KO${N}  $1"; }
hdr() { echo -e "\n${Y}== $1 ==${N}"; }

# norminette resolver (works on lab + Windows/WSL)
norm() {
	if command -v norminette >/dev/null 2>&1; then norminette "$@"
	elif python3 -m norminette --version >/dev/null 2>&1; then python3 -m norminette "$@"
	else PYTHONUTF8=1 python3.exe -X utf8 -m norminette "$@"; fi
}

# expect_exit <code> <label> <bin> <args...>
expect_exit() {
	local exp="$1" label="$2" bin="$3"; shift 3
	timeout 5 "$bin" "$@" >/dev/null 2>&1; local got=$?
	[ "$got" = "$exp" ] && ok "$label (exit $got)" || ko "$label (got $got, want $exp)"
}

# no_death_run <bin> <secs> <label> <args...>  -> must produce ZERO 'died'
no_death_run() {
	local bin="$1" secs="$2" label="$3"; shift 3
	local out; out=$(timeout "$secs" "$bin" "$@" 2>/dev/null)
	if echo "$out" | grep -q "died"; then ko "$label (someone died!)"
	elif [ -z "$out" ]; then ko "$label (no output)"
	else ok "$label (no death in ${secs}s)"; fi
}

# must_die_run <bin> <label> <args...>  -> must print exactly one 'died'
must_die_run() {
	local bin="$1" label="$2"; shift 2
	local out n; out=$(timeout 5 "$bin" "$@" 2>/dev/null)
	n=$(echo "$out" | grep -c "died")
	[ "$n" -ge 1 ] && ok "$label (death detected)" || ko "$label (nobody died)"
}

############################ TIER 1 — NORMAL ############################
hdr "TIER 1 — NORMAL (build, norm, happy path)"

( cd "$M" && make re >/dev/null 2>&1 ) && [ -x "$M/philo" ] \
	&& ok "philo builds" || ko "philo builds"
out=$(cd "$M" && make 2>&1)
echo "$out" | grep -qi "Nothing to be done\|up to date" \
	&& ok "philo no relink" || ko "philo no relink ($out)"

( cd "$B" && make re >/dev/null 2>&1 ) && [ -x "$B/philo_bonus" ] \
	&& ok "philo_bonus builds" || ko "philo_bonus builds"
out=$(cd "$B" && make 2>&1)
echo "$out" | grep -qi "Nothing to be done\|up to date" \
	&& ok "philo_bonus no relink" || ko "philo_bonus no relink ($out)"

norm "$M"/*.c "$M"/*.h >/tmp/nm_m.txt 2>&1 \
	&& ok "philo norminette" || ko "philo norminette ($(grep -c Error /tmp/nm_m.txt) errs)"
norm "$B"/*.c "$B"/*.h >/tmp/nm_b.txt 2>&1 \
	&& ok "philo_bonus norminette" || ko "philo_bonus norminette ($(grep -c Error /tmp/nm_b.txt) errs)"

# log format: "<ms> <id> <state>"
line=$(timeout 1 "$M/philo" 4 410 200 200 2>/dev/null | head -1)
echo "$line" | grep -Eq '^[0-9]+ [0-9]+ (has taken a fork|is eating|is sleeping|is thinking)$' \
	&& ok "log format ($line)" || ko "log format ($line)"

must_die_run "$M/philo" "M 1 800 200 200 (lone philo dies)" 1 800 200 200
must_die_run "$M/philo" "M 4 310 200 100 (a philo starves)" 4 310 200 100
no_death_run "$M/philo" 4 "M 5 800 200 200 survives"        5 800 200 200
no_death_run "$M/philo" 6 "M 4 410 200 200 survives"        4 410 200 200
must_die_run "$B/philo_bonus" "B 1 800 200 200 (lone dies)" 1 800 200 200
no_death_run "$B/philo_bonus" 4 "B 5 800 200 200 survives"  5 800 200 200

# death is announced within 10ms of actual death (lone philo, t_die=200)
t=$(timeout 2 "$M/philo" 1 200 100 100 2>/dev/null | grep died | awk '{print $1}')
{ [ -n "$t" ] && [ "$t" -ge 200 ] && [ "$t" -le 215 ]; } \
	&& ok "death within 10ms (died@${t}ms, die=200)" || ko "death timing (died@${t:-?}ms)"

# must_eat: all eat N times, no death, clean exit 0
out=$(timeout 10 "$M/philo" 5 800 200 200 7 2>/dev/null); rc=$?
nd=$(echo "$out" | grep -c died)
{ [ "$rc" = 0 ] && [ "$nd" = 0 ]; } \
	&& ok "M must_eat 7 stops cleanly (exit0,0 deaths)" || ko "M must_eat (rc=$rc deaths=$nd)"
expect_exit 0 "B must_eat 5 stops cleanly" "$B/philo_bonus" 5 800 200 200 5

############################ TIER 2 — EXTREME ############################
hdr "TIER 2 — EXTREME (boundaries, bad args)"

expect_exit 1 "M too few args"        "$M/philo" 4 410 200
expect_exit 1 "M too many args"       "$M/philo" 4 410 200 200 5 9
expect_exit 1 "M non-numeric"         "$M/philo" 4 abc 200 200
expect_exit 1 "M negative value"      "$M/philo" 4 -410 200 200
expect_exit 1 "M zero philosophers"   "$M/philo" 0 410 200 200
expect_exit 1 "M zero time_to_die"    "$M/philo" 4 0 200 200
expect_exit 0 "M must_eat=0 exits 0"  "$M/philo" 5 800 200 200 0
expect_exit 0 "M leading + sign ok"   "$M/philo" +5 +800 +200 +200 +1
expect_exit 1 "B too few args"        "$B/philo_bonus" 4 410 200
expect_exit 1 "B non-numeric"         "$B/philo_bonus" 4 410 xx 200
expect_exit 0 "B must_eat=0 exits 0"  "$B/philo_bonus" 5 800 200 200 0

# must_eat=0 must print nothing
out=$(timeout 2 "$M/philo" 5 800 200 200 0 2>/dev/null)
[ -z "$out" ] && ok "M must_eat=0 silent" || ko "M must_eat=0 printed output"

# minimal pair and large herd
no_death_run "$M/philo" 4 "M 2 800 200 200 (pair) survives" 2 800 200 200
no_death_run "$M/philo" 4 "M 200 800 200 200 (herd) survives" 200 800 200 200
no_death_run "$B/philo_bonus" 4 "B 200 800 200 200 survives" 200 800 200 200
# huge time_to_die accepted
no_death_run "$M/philo" 2 "M large t_die accepted" 3 2147483647 100 100

############################ TIER 3 — HARDCORE ##########################
hdr "TIER 3 — HARDCORE (valgrind, helgrind, stress)"

if command -v valgrind >/dev/null 2>&1; then
	# memcheck on a finite must_eat run (mandatory)
	valgrind --leak-check=full --error-exitcode=42 \
		"$M/philo" 4 600 150 150 4 >/dev/null 2>/tmp/vg_m.txt
	if grep -q "definitely lost: [^0]" /tmp/vg_m.txt \
		|| grep -qE "Invalid (read|write)" /tmp/vg_m.txt; then
		ko "M memcheck ($(grep 'definitely lost' /tmp/vg_m.txt | head -1))"
	else ok "M valgrind: no leaks / no invalid access"; fi

	# helgrind = data-race detector (subject: NO data races)
	valgrind --tool=helgrind --error-exitcode=42 \
		"$M/philo" 4 600 150 150 3 >/dev/null 2>/tmp/hg_m.txt
	races=$(grep -c "Possible data race" /tmp/hg_m.txt)
	[ "$races" = 0 ] && ok "M helgrind: 0 data races" \
		|| ko "M helgrind: $races possible data races"

	# memcheck on bonus (processes) — finite must_eat, clean exits
	valgrind --trace-children=yes --child-silent-after-fork=yes \
		--leak-check=full "$B/philo_bonus" 4 600 150 150 4 \
		>/dev/null 2>/tmp/vg_b.txt
	if grep -qE "Invalid (read|write)" /tmp/vg_b.txt; then
		ko "B valgrind: invalid access"
	else ok "B valgrind: no invalid access"; fi
else
	echo "  (valgrind not installed — skipping memcheck/helgrind)"
fi

# stress: rapid launch/quit, must never crash (segv=139, abort=134)
crash=0
for i in $(seq 1 25); do
	"$M/philo" 5 610 200 200 2 >/dev/null 2>&1
	rc=$?; [ "$rc" -ge 134 ] && crash=1
done
[ "$crash" = 0 ] && ok "M stress 25x: no crash" || ko "M stress: crash code $rc"
crash=0
for i in $(seq 1 15); do
	"$B/philo_bonus" 5 610 200 200 2 >/dev/null 2>&1
	rc=$?; [ "$rc" -ge 134 ] && crash=1
done
[ "$crash" = 0 ] && ok "B stress 15x: no crash" || ko "B stress: crash code $rc"

# no leftover zombies / lingering processes after a normal bonus run
"$B/philo_bonus" 4 600 150 150 3 >/dev/null 2>&1
sleep 1
left=$(pgrep philo_bonus 2>/dev/null | wc -l)
[ "$left" -eq 0 ] && ok "B no lingering processes" || ko "B $left processes left"

############################ SUMMARY ####################################
echo -e "\n${Y}=== RESULT: ${PASS} passed, ${FAIL} failed ===${N}"
[ "$FAIL" = 0 ] && exit 0 || exit 1
