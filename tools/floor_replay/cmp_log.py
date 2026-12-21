"""Main session: compare our 686 replay stdout (runs 1-3) with coolman-377's Mission Control log, stage by stage."""
import re,sys,collections
L=open(sys.argv[1],encoding='utf-8').read().splitlines()
theirs=collections.defaultdict(list); cur=None
for ln in L:
    m=re.match(r'PASS (\d+)-',ln)
    if m: cur=int(m.group(1)); continue
    if cur is not None and ln.strip(): theirs[cur].append(ln.rstrip())
ours=collections.defaultdict(list)
def load(f,lo,hi):
    cur=None
    for ln in open(f,encoding='utf-8',errors='replace').read().splitlines():
        m=re.match(r'Stage (\d+) of 57',ln)
        if m: cur=int(m.group(1)); continue
        if cur and lo<=cur<=hi and ln.strip() and not ln.startswith('Passed 57'): ours[cur].append(ln.rstrip())
load('replay_run1.out',1,5); load('replay2.out',6,16); load('replay3.out',17,57)
tot_ok=0
for s in range(1,58):
    t,o=theirs[s],ours[s]
    ct,co=collections.Counter(t),collections.Counter(o)
    miss=ct-co; extra=co-ct
    if not miss and not extra: tot_ok+=1; print(f'{s:2d} identical ({len(o)} lines)'); continue
    print(f'{s:2d} ours {len(o)} theirs {len(t)} lines; only-theirs {sum(miss.values())}, only-ours {sum(extra.values())}')
    for k in list(miss)[:4]: print('     T-only:',k[:150])
    for k in list(extra)[:4]: print('     O-only:',k[:150])
print('identical stages:',tot_ok,'of 57')
