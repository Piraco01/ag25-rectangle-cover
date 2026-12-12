# Full area-50 run at floor 679 (item 2). nodelp v12 + chk14node v6, 10 threads (live cores file), below-normal priority
# (set by nodelp). Easy cases first. A case whose .jsonl already has every node is skipped (restartable).
X=/d/pnp/.claude/skills/pequalnp/search/frame14; cd /d/pnp/runs/area50_679
echo "start $(date '+%F %T')"
for a in 14 13 12 11 10 1 2 3 4 9 8 7 6 5; do
  f=c50_a$a; n=$(grep -c '^NODE' $f.nodes)
  if [ -s $f.jsonl ] && [ $(wc -l < $f.jsonl) -ge $n ]; then echo "a=$a already done"; continue; fi
  rm -f $f.jsonl $f.jsonl.certs
  $X/nodelp_v12.exe solve $f.nodes cores $f.jsonl 2000 > $f.log 2>&1; rc=$?
  echo "a=$a done $(date '+%T') rc $rc: $(tail -1 $f.log)"
  [ -s $f.jsonl.certs ] && echo "a=$a check: $($X/chk14node_v6.exe $f.jsonl.certs cores 2>/dev/null | tail -1)"
done
echo "end $(date '+%F %T')"
