# chk14node v9 vs v6 on every certificate file of the bundle (tamper files must stay refused by both)
X=/d/pnp/.claude/skills/pequalnp/search/frame14; B=/d/pnp/bundle-ag25; T=/d/pnp/runs/regress_v9box; echo 10 > $T/cores
cd $B
for f in $(find results certificates -name "*.certs*" | sort); do
  case $f in *.gz) gzip -dc $f > $T/cur.certs;; *) cp $f $T/cur.certs;; esac
  opt=""; case $f in *q4*) opt="board=4";; esac
  r6=$($X/chk14node_v6.exe $T/cur.certs $T/cores $opt 2>/dev/null | tail -1); r9=$($X/chk14node_v9.exe $T/cur.certs $T/cores $opt 2>/dev/null | tail -1)
  [ "$r6" = "$r9" ] && s=SAME || s=DIFF; echo "$s $f | v6: $r6 | v9: $r9"
done
rm -f $T/cur.certs
