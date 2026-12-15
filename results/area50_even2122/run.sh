# Area-50 rerun with even-cell rows 21 (odd W) / 22 (even W): premise TheLarkInn 873472d9c326 (hub-proved 2026-12-15).
# The 2,574 profiles at floor 687 left open by even5126 (EVENMIN 20). User yes 2026-12-15 ("Yes, start the rerun").
# nodelp v21 (unchanged) -> exact check with chk14node v13 (exe 124b38504a22a459). BelowNormal guard; cores file live.
X=/d/pnp/.claude/skills/pequalnp/search/frame14; cd /d/pnp/runs/even2122
echo 10 > cores; echo "start $(date '+%F %T')"
( while [ ! -f all.done ]; do powershell -NoProfile -Command "Get-Process nodelp_v21,chk14node_v13 -ErrorAction SilentlyContinue | ForEach-Object { if (\$_.PriorityClass -ne 'BelowNormal') { \$_.PriorityClass = 'BelowNormal' } }" > /dev/null 2>&1; sleep 15; done ) &
$X/nodelp_v21.exe solve even2122.nodes cores even2122.jsonl 2000 > even2122.log 2>&1; rc=$?
echo "lp done $(date '+%T') rc $rc: $(tail -1 even2122.log)"; [ $rc -ne 0 ] && echo "ABNORMAL EXIT rc $rc"
[ -s even2122.jsonl.certs ] && { $X/chk14node_v13.exe even2122.jsonl.certs cores > even2122.chk 2>&1; echo "check rc $? $(date '+%T'): $(grep '^RESULT' even2122.chk)"; }
echo 0 > cores; touch all.done; wait; echo "end $(date '+%F %T')"
