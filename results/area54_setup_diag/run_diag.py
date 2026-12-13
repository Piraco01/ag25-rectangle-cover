"""Timed setup diagnostic: nodelp_v18t (test copy) on area-54 a=2, SETUPONLY, 2 cores, BelowNormal.
Stops the process (its own child, by PID) at 900 s or 18 GB private memory. Samples memory every 5 s."""
import subprocess, time, os, ctypes, sys
from ctypes import wintypes
exe = r'D:\pnp\.claude\skills\pequalnp\search\frame14\nodelp_v18t.exe'
env = dict(os.environ, NODELP_SETUPONLY='1')
err = open('diag.err', 'w'); log = open('mem.log', 'w')
t0 = time.time()
p = subprocess.Popen([exe, 'solve', 'a2.nodes', 'cores', 'a2.jsonl'], stderr=err, stdout=subprocess.DEVNULL, env=env, creationflags=0x4000 | 0x08000000)
class PMC(ctypes.Structure):
    _fields_ = [('cb', wintypes.DWORD), ('PageFaultCount', wintypes.DWORD)] + [(n, ctypes.c_size_t) for n in
               ('PeakWorkingSetSize', 'WorkingSetSize', 'QuotaPeakPagedPoolUsage', 'QuotaPagedPoolUsage', 'QuotaPeakNonPagedPoolUsage',
                'QuotaNonPagedPoolUsage', 'PagefileUsage', 'PeakPagefileUsage', 'PrivateUsage')]
k32 = ctypes.WinDLL('kernel32'); psapi = ctypes.WinDLL('psapi')
k32.OpenProcess.restype = ctypes.c_void_p
h = k32.OpenProcess(0x0410 | 0x0001, False, p.pid)
reason = 'exit'
while p.poll() is None:
    time.sleep(5)
    m = PMC(); m.cb = ctypes.sizeof(m)
    psapi.GetProcessMemoryInfo(ctypes.c_void_p(h), ctypes.byref(m), m.cb)
    gb = m.PrivateUsage / 2**30
    log.write('%6.0f s  private %.2f GB  ws %.2f GB\n' % (time.time() - t0, gb, m.WorkingSetSize / 2**30)); log.flush()
    if time.time() - t0 > 900: reason = 'cap 900 s'; p.kill(); break
    if gb > 18: reason = 'cap 18 GB'; p.kill(); break
p.wait()
print('pid', p.pid, 'end:', reason, 'rc', p.returncode, 'wall %.0f s' % (time.time() - t0))
