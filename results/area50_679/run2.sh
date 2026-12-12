# Area-50 run, v2 of the driver (2026-12-12 23:5x): same tools (nodelp v12, chk14node v6), same per-case commands, but
# each case's exact check runs in the background, split into P certificate parts (one chk14node process per part,
# 1 thread each, cores_chk), while the next case's LP starts. Every certificate is checked exactly once, by the same
# unchanged checker; the part results are summed. A balancer keeps LP threads + check processes <= cores_total
# (user-editable). The done line and the check line are written together, so publish.py reads them as before.
# Cases whose .jsonl already has every node are skipped (restartable), as in run.sh (kept as run_v1.sh).
X=/d/pnp/.claude/skills/pequalnp/search/frame14; cd /d/pnp/runs/area50_679; P=4
echo "start2 $(date '+%F %T') (split checks P=$P, budget cores_total)"
balance() { while [ ! -f run2.stop ]; do t=$(cat cores_total 2>/dev/null || echo 8); n=$(ps -W | grep -c chk14node_v6); l=$((t - n)); [ $l -lt 1 ] && l=1
  [ "$(cat cores 2>/dev/null)" != "$l" ] && echo $l > cores; sleep 10; done; }
check() { a=$1; doneline=$2; f=c50_a$a; d=chk_a$a; rm -rf $d; mkdir $d
  awk -v P=$P -v D=$d '/^NODECERT/{k=(n++)%P} {print > (D "/part" k)}' $f.jsonl.certs
  for k in $(seq 0 $((P-1))); do [ -s $d/part$k ] && $X/chk14node_v6.exe $d/part$k cores_chk > $d/out$k 2>/dev/null & done; wait
  c=0; b=0; for o in $d/out*; do r=$(grep '^RESULT' $o); [ -z "$r" ] && b=$((b+999999)); c=$((c + $(echo "$r" | sed 's/.*closed \([0-9]*\).*/\1/'))); b=$((b + $(echo "$r" | sed 's/.*not verified \([0-9]*\).*/\1/'))); done
  grep -h '^NOT_VERIFIED' $d/out* > $f.chk_fail.txt
  printf '%s\na=%s check: RESULT closed %d, not verified %d (split P=%d)\n' "$doneline" "$a" "$c" "$b" "$P"; }
balance & BAL=$!
for a in 14 13 12 11 10 1 2 3 4 9 8 7 6 5; do
  f=c50_a$a; n=$(grep -c '^NODE' $f.nodes)
  if [ -s $f.jsonl ] && [ $(wc -l < $f.jsonl) -ge $n ]; then echo "a=$a already done"; continue; fi
  rm -f $f.jsonl $f.jsonl.certs
  $X/nodelp_v12.exe solve $f.nodes cores $f.jsonl 2000 > $f.log 2>&1; rc=$?
  dl="a=$a done $(date '+%T') rc $rc: $(tail -1 $f.log)"
  if [ -s $f.jsonl.certs ]; then check $a "$dl" & else echo "$dl"; fi
done
wait $(jobs -p | grep -v "^$BAL$") 2>/dev/null; touch run2.stop; wait
echo "end $(date '+%F %T')"
