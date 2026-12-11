"""Check one Lean proof file the way the hub's judge will, and report everything needed to trace a failure.

  python -I check_lean.py FILE.lean [--proj D:/pnp/pequalnp-proofs/lean] [--timeout 1800]

Orchestration only (the heavy work is Lean itself, one process per file). Steps:
  1. static scan: sha16, lines, top-level theorems, `sorry`, `native_decide`, `axiom` declarations;
  2b. peak memory of the lean process (Windows PowerShell poll), FAIL above --mem-gb (default 12);
  2. compile a copy with `#print axioms` added for every top-level theorem (`lake env lean`, pinned project);
  3. report errors and warnings with line numbers, wall time, and every axiom outside the permitted three.
Exit code 0 only if: no errors, no warnings, no `sorry`, no `native_decide`, no own axioms, permitted axioms only.
"""
import argparse, hashlib, os, re, subprocess, sys, tempfile, time

PERMITTED = {'propext', 'Classical.choice', 'Quot.sound'}


def strip_comments(src):
    src = re.sub(r'/-.*?-/', lambda m: '\n' * m.group(0).count('\n'), src, flags=re.S)
    return re.sub(r'--[^\n]*', '', src)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('file')
    ap.add_argument('--proj', default='D:/pnp/pequalnp-proofs/lean')
    ap.add_argument('--timeout', type=int, default=1800)
    ap.add_argument('--mem-gb', dest='mem_gb', type=float, default=12.0)   # judge limit; peak memory above it = FAIL
    a = ap.parse_args()
    raw = open(a.file, 'rb').read()
    src = raw.decode('utf-8')
    code = strip_comments(src)
    # full names: follow nested `namespace X` / `end X` (sections do not change names)
    stack, kinds, thms, full = [], [], [], []
    for line in code.split('\n'):
        m = re.match(r'^namespace (\S+)', line)
        if m: stack.append(m.group(1)); kinds.append('ns'); continue
        m = re.match(r'^(?:noncomputable )?section(?:\s|$)', line)
        if m: kinds.append('sec'); continue
        if re.match(r'^end(?:\s|$)', line) and kinds:
            if kinds.pop() == 'ns': stack.pop()
            continue
        m = re.match(r'^theorem (\S+)', line)
        if m:
            t = m.group(1); thms.append(t); full.append('.'.join(stack + [t]) if stack else t)
    sorries = [i + 1 for i, l in enumerate(code.split('\n')) if re.search(r'\bsorry\b', l)]
    natives = [i + 1 for i, l in enumerate(code.split('\n')) if 'native_decide' in l]
    axioms = re.findall(r'^axiom (\S+)', code, re.M)
    print(f'file      {a.file}')
    print(f'sha16     {hashlib.sha256(raw).hexdigest()[:16]}   lines {src.count(chr(10))}   theorems {len(thms)}')
    print(f'sorry     {sorries or "none"}   native_decide {natives or "none"}   own axioms {axioms or "none"}')
    tmp = os.path.join(tempfile.mkdtemp(prefix='leancheck_'), 'Check.lean')
    with open(tmp, 'w', encoding='utf-8', newline='\n') as f:
        f.write(src.rstrip('\n') + '\n\n' + ''.join(f'#print axioms {t}\n' for t in full))
    # peak memory: a PowerShell loop records the largest PeakWorkingSet64 of any `lean` process while we compile
    # (Windows; other Lean runs at the same time would be counted too, so run checks one at a time)
    mdir = os.path.dirname(tmp); mout = os.path.join(mdir, 'peak.txt'); mstop = os.path.join(mdir, 'stop.txt')
    ps1 = os.path.join(mdir, 'peak.ps1')
    with open(ps1, 'w', encoding='utf-8') as f:
        f.write('param([string]$Out, [string]$Stop)' + chr(10) + '$peak = 0' + chr(10) +
                'while (-not (Test-Path $Stop)) {' + chr(10) +
                '  foreach ($l in @(Get-Process lean -ErrorAction SilentlyContinue)) { try { if ($l.PeakWorkingSet64 -gt $peak) { $peak = $l.PeakWorkingSet64 } } catch {} }' + chr(10) +
                '  Set-Content -Path $Out -Value $peak' + chr(10) + '  Start-Sleep -Milliseconds 300' + chr(10) + '}' + chr(10))
    mon = subprocess.Popen(['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', ps1, '-Out', mout, '-Stop', mstop],
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    t0 = time.time()
    try:
        r = subprocess.run(['lake', 'env', 'lean', tmp], cwd=a.proj, capture_output=True, text=True,
                           encoding='utf-8', errors='replace', timeout=a.timeout)
        out = r.stdout + r.stderr
    except subprocess.TimeoutExpired:
        out = f'TIMEOUT after {a.timeout} s'
    secs = time.time() - t0
    time.sleep(1); open(mstop, 'w').close()
    try: mon.wait(timeout=20)
    except subprocess.TimeoutExpired: mon.kill()
    try: peak = int(open(mout).read().strip() or 0)
    except Exception: peak = -1
    errors = [l for l in out.split('\n') if ': error' in l or l.startswith('TIMEOUT')]
    warns = [l for l in out.split('\n') if ': warning' in l]
    bad = {}
    for m in re.finditer(r"'(\S+)' depends on axioms: \[([^\]]*)\]", out):
        extra = [x.strip() for x in m.group(2).split(',') if x.strip() and x.strip() not in PERMITTED]
        if extra:
            bad[m.group(1)] = extra
    nodeps = len(re.findall(r'does not depend on any axioms', out))
    print(f'compile   {secs:.0f} s wall (judge limit 1800 s per file)')
    memok = 0 <= peak <= a.mem_gb * 1e9
    print(f'memory    peak {peak / 1e9:.2f} GB (judge limit 12 GB; this check fails above {a.mem_gb} GB)' if peak >= 0 else 'memory    NOT MEASURED')
    print(f'errors    {len(errors)}')
    for l in errors[:20]:
        print('   ', l.replace(tmp, os.path.basename(a.file))[:300])
    print(f'warnings  {len(warns)}')
    for l in warns[:20]:
        print('   ', l.replace(tmp, os.path.basename(a.file))[:300])
    print(f'axioms    checked {len(full)} theorems ({nodeps} use none); outside the permitted three: {bad or "none"}')
    ok = not errors and not warns and not sorries and not natives and not axioms and not bad and memok
    print('RESULT    ' + ('PASS' if ok else 'FAIL'))
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
