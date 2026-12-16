#!/bin/bash
# run_piece.sh ID OUTDIR c1 c2 c3 c12 c13 c23 c123 ROOTTYPE [FIXHEX]
# One piece with lizthegrey's cnf7.py (orb6 cross encoding; gist 7b9a8330, read in full 2026-12-16): CNF -> CaDiCaL 2.1.2
# (text LRAT) -> lrat-check (drat-trim) -> gzip. Appends one CSV row to OUTDIR/results.csv. Own wrapper (Claude with
# Piraco01); the same verdict rule as tl3sat: UNSAT counts only with "c VERIFIED" and no "NOT VERIFIED".
set -u
ID=$1; OUT=$2; shift 2
P="$1,$2,$3,$4,$5,$6,$7"; C="$1 $2 $3 $4 $5 $6 $7"; RT=$8; FIX=${9:-}
ENC=/d/pnp/downloads/liz_gist_7b9a_20261216T16/cnf7.py
SOLVER=/d/pnp/runs/symsearch/sat/tools/cadical_stack1g.exe
CHECKER=/d/pnp/ext/drat-trim-build/lrat-check.exe
GZIP="/c/Program Files/Git/usr/bin/gzip.exe"
W=$OUT/w; mkdir -p "$W"
B=$W/$ID
FREE=$(df -BG /d | tail -1 | awk '{print $4}' | tr -d G)
if [ "$FREE" -lt 25 ]; then echo "$ID,$P,$RT,${FIX:--},SKIPPED_DISK_${FREE}G,0,-,0,-,-,-1" >> "$OUT/results.csv"; echo "$ID skipped: disk ${FREE}G"; exit 0; fi
if [ -n "$FIX" ]; then python -I $ENC $C "$B.cnf" orb6 $RT fix $FIX > "$B.gen"; else python -I $ENC $C "$B.cnf" orb6 $RT > "$B.gen"; fi
CNFSHA=$(sha256sum "$B.cnf" | cut -c1-16)
T0=$(date +%s.%N)
"$SOLVER" -q --lrat=true --binary=false "$B.cnf" "$B.lrat" > "$B.out"; RC=$?
T1=$(date +%s.%N)
SOLVE=$(python -I -c "print(f'{$T1-$T0:.2f}')")
ANS=UNKNOWN; [ $RC -eq 20 ] && ANS=UNSAT; [ $RC -eq 10 ] && ANS=SAT
CHECK=-; CHS=0; PSHA=-; PB=-1
if [ $ANS = UNSAT ]; then
  PB=$(stat -c %s "$B.lrat")
  T2=$(date +%s.%N)
  until mkdir "$OUT/.chklock" 2>/dev/null; do sleep 5; done
  "$CHECKER" "$B.cnf" "$B.lrat" > "$B.chk"; CRC=$?
  rmdir "$OUT/.chklock"
  T3=$(date +%s.%N)
  CHS=$(python -I -c "print(f'{$T3-$T2:.2f}')")
  if [ $CRC -eq 0 ] && grep -q "c VERIFIED" "$B.chk" && ! grep -q "NOT VERIFIED" "$B.chk"; then CHECK=LRAT_VERIFIED; else CHECK=LRAT_FAILED; fi
  PSHA=$(sha256sum "$B.lrat" | cut -c1-16)
  "$GZIP" -f "$B.lrat"
else
  rm -f "$B.lrat"
  if [ $ANS = SAT ]; then CHECK=$(python -I /d/pnp/runs/three_lines/lizenc/cover_check.py "$B.out" "$P" 2>&1 | tail -1 | tr -d ",\r"); fi
fi
echo "$ID,$P,$RT,${FIX:--},$ANS,$SOLVE,$CHECK,$CHS,$CNFSHA,$PSHA,$PB" >> "$OUT/results.csv"
echo "$ID $ANS $CHECK solve ${SOLVE}s check ${CHS}s proof $PB"
