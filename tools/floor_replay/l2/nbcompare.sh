#!/bin/bash
# GF(3) coset-bound cross-check: with/without the bound (env NOBOUND) the sorted matrix lists must be identical.
: > nbcompare.out
while read d c m; do for dr in 1 2; do RK=$((c+dr)); for T in $d $((d+1)); do
  echo $m > nbm.txt
  RK=$RK CAP=300000000 timeout 300 ./complete3.exe $T 1 < nbm.txt 2>/dev/null > nbA.raw; ea=$?
  RK=$RK NOBOUND=1 CAP=300000000 timeout 300 ./complete3.exe $T 1 < nbm.txt 2>/dev/null > nbB.raw; eb=$?
  grep '^M' nbA.raw | LC_ALL=C sort | sha256sum | cut -c1-16 > nbA.h; grep '^M' nbB.raw | LC_ALL=C sort | sha256sum | cut -c1-16 > nbB.h
  na=$(grep -c '^M' nbA.raw); nb=$(grep -c '^M' nbB.raw)
  oa=$(awk '$1=="L"{print $9}' nbA.raw); ob=$(awk '$1=="L"{print $9}' nbB.raw)
  same=$(cmp -s nbA.h nbB.h && echo yes || echo NO)
  echo "d=$d clean=$c RK=$RK T=$T: bound $na (ov $oa, exit $ea), no bound $nb (ov $ob, exit $eb), identical $same" >> nbcompare.out
done; done; done < nbcases.txt
echo DONE >> nbcompare.out
