# Area-50 rerun with the even-cell row (nodelp v21 EVENMIN 20; premise: TheLarkInn 8585aff928e8, verdict pending).
# User yes 2026-12-14 ("Yes, after the pilot"). Waits for the pinned-pair pilot to end, then takes its 10 cores.
# Exact check with chk14node v12 (exe 59511d05fbbddf46). One process; BelowNormal guard.
X=/d/pnp/.claude/skills/pequalnp/search/frame14; cd /d/pnp/runs/even5126
until grep -q "^end " /d/pnp/runs/pinpair_pilot9/run2.out 2>/dev/null; do sleep 60; done
echo 10 > cores; echo "start $(date '+%F %T')"
( while [ ! -f all.done ]; do powershell -NoProfile -Command "Get-Process nodelp_v21,chk14node_v12 -ErrorAction SilentlyContinue | ForEach-Object { if (\$_.PriorityClass -ne 'BelowNormal') { \$_.PriorityClass = 'BelowNormal' } }" > /dev/null 2>&1; sleep 15; done ) &
$X/nodelp_v21.exe solve even5126.nodes cores even5126.jsonl 2000 > even5126.log 2>&1; rc=$?
echo "lp done $(date '+%T') rc $rc: $(tail -1 even5126.log)"; [ $rc -ne 0 ] && echo "ABNORMAL EXIT rc $rc"
[ -s even5126.jsonl.certs ] && { $X/chk14node_v12.exe even5126.jsonl.certs cores > even5126.chk 2>&1; echo "check $(date '+%T'): $(grep '^RESULT' even5126.chk)"; }
echo 0 > cores; touch all.done; wait; echo "end $(date '+%F %T')"
