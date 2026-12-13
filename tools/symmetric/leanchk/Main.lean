/-
leanchk v1 (2026-12-12, Piraco01 with Claude): checks that a DIMACS CNF is unsatisfiable, given an LRAT proof,
with the LRAT checker that ships with Lean (Std.Tactic.BVDecide.LRAT.check, by Henrik Böving / Lean FRO), whose
soundness is a proved theorem: `LRAT.check_sound : check proof cnf → cnf.Unsat`. This program runs that checker
compiled (the same trust as bv_decide: the Lean compiler). The DIMACS parser below is ours and small; it is
cross-checked by running lrat-check (Marijn Heule, C) on the same files.
Lean's checker numbers added clauses itself (original clauses 1..m in file order, then each added clause the next
number), so the proof must use consecutive ids: lratrenum makes them so (untrusted: a wrong renumbering only fails).
usage: leanchk FILE.cnf FILE.lrat      prints "s VERIFIED UNSAT" (exit 0) or "s NOT VERIFIED" (exit 1)
-/
import Std.Tactic.BVDecide.LRAT.Checker
import Std.Tactic.BVDecide.LRAT.Parser
open Std.Sat Std.Tactic.BVDecide

def isDigit (c : UInt8) : Bool := c >= 48 && c <= 57

/-- Parse DIMACS: returns (declared clauses, clauses read). Comment lines start with 'c', the header with 'p'. -/
def parseDimacs (b : ByteArray) : Except String (Nat × CNF Nat) := Id.run do
  let n := b.size
  let mut i := 0
  let mut clauses : Array (CNF.Clause Nat) := #[]
  let mut cur : List (Nat × Bool) := []
  let mut declared : Nat := 0
  let mut header := false
  let mut lineStart := true
  while i < n do
    let c := b[i]!
    if lineStart && c == 99 then           -- 'c': skip the line
      while i < n && b[i]! != 10 do i := i + 1
      continue
    if lineStart && c == 112 then          -- 'p': header, keep the last number
      if header then return .error "two headers"
      header := true
      let mut last : Nat := 0
      while i < n && b[i]! != 10 do
        if isDigit b[i]! then
          let mut v : Nat := 0
          while i < n && isDigit b[i]! do
            v := v * 10 + (b[i]! - 48).toNat
            i := i + 1
          last := v
        else i := i + 1
      declared := last
      continue
    if c == 10 then
      lineStart := true; i := i + 1; continue
    if c == 32 || c == 9 || c == 13 then
      lineStart := false; i := i + 1; continue
    lineStart := false
    if !header then return .error "clause before header"
    let mut neg := false
    if c == 45 then neg := true; i := i + 1
    if !(i < n && isDigit b[i]!) then return .error s!"bad byte at {i}"
    let mut v : Nat := 0
    while i < n && isDigit b[i]! do
      v := v * 10 + (b[i]! - 48).toNat
      i := i + 1
    if v == 0 then
      clauses := clauses.push (CNF.Clause.ofLiterals cur.reverse)
      cur := []
    else
      cur := (v - 1, !neg) :: cur
  if !cur.isEmpty then return .error "last clause has no 0"
  return .ok (declared, { clauses := clauses })

def main (args : List String) : IO UInt32 := do
  match args with
  | [cnfPath, lratPath] =>
    let bytes ← IO.FS.readBinFile cnfPath
    match parseDimacs bytes with
    | .error e => IO.println s!"s NOT VERIFIED (cnf parse error: {e})"; return 1
    | .ok (declared, cnf) =>
      if declared != cnf.clauses.size then
        IO.println s!"s NOT VERIFIED (header says {declared} clauses, file has {cnf.clauses.size})"; return 1
      IO.println s!"c cnf: {cnf.clauses.size} clauses"
      let proof ← LRAT.loadLRATProof lratPath
      IO.println s!"c proof: {proof.size} steps"
      if LRAT.check proof cnf then
        IO.println "s VERIFIED UNSAT"; return 0
      else
        IO.println "s NOT VERIFIED"; return 1
  | _ => IO.println "usage: leanchk FILE.cnf FILE.lrat"; return 2
