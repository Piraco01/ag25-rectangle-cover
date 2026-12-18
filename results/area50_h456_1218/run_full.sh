# H456 full run: the 2,512 open area-50 profiles at floor 687 (results/area50_even2122) with the 873472d9c326 row.
# nodelp v22 -> chk14node v14 on the new certificates -> chk14node v14 re-check of every older area-50 certificate.
cd /d/pnp/runs/h456; echo 10 > cores; echo "start $(date '+%F %T')"
( while [ ! -f all.done ]; do powershell -NoProfile -Command "Get-Process nodelp_v22,chk14node_v14 -ErrorAction SilentlyContinue | ForEach-Object { if (\$_.PriorityClass -ne 'BelowNormal') { \$_.PriorityClass = 'BelowNormal' } }" > /dev/null 2>&1; sleep 15; done ) &
bin/nodelp_v22.exe solve full_h.nodes cores full_h.jsonl 2000 > full_h.log 2>&1; rc=$?
echo "lp done $(date '+%T') rc $rc: $(tail -1 full_h.log)"; [ $rc -ne 0 ] && echo "ABNORMAL EXIT rc $rc"
[ -s full_h.jsonl.certs ] && { bin/chk14node_v14.exe full_h.jsonl.certs cores > full_h.chk 2>&1; echo "check rc $? $(date '+%T'): $(grep '^RESULT' full_h.chk)"; }
mkdir -p recheck; for g in /d/pnp/bundle-ag25/results/area50*/*.certs*.gz; do b=$(basename $g .gz); zcat $g > recheck/$b; bin/chk14node_v14.exe recheck/$b cores > recheck/$b.chk 2>&1; echo "recheck $b rc $? $(date '+%T'): $(grep '^RESULT' recheck/$b.chk)"; rm -f recheck/$b; done
echo 0 > cores; touch all.done; wait; echo "end $(date '+%F %T')"
