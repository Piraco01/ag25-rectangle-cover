# pe_stack v1 (2026-12-12, Piraco01 with Claude): copy a 64-bit Windows exe and set its main-thread stack reserve.
# Why: cadical.exe (Lean's 2.1.2 build) has a 1 MiB stack; its LRAT chain code recurses deeply on our long clauses
# and overflows the stack (exit 127 in Git Bash, the same code a plain stack-overflow test gives). Only the
# SizeOfStackReserve field of the PE optional header changes; the input file is never modified.
# usage: python -I pe_stack.py IN.exe OUT.exe MiB
import struct, sys, hashlib
sys.stdout.reconfigure(encoding='utf-8')
src, dst, mib = sys.argv[1], sys.argv[2], int(sys.argv[3])
b = bytearray(open(src, 'rb').read())
pe = struct.unpack_from('<I', b, 0x3C)[0]
assert b[pe:pe + 4] == b'PE\0\0', 'not a PE file'
opt = pe + 24
assert struct.unpack_from('<H', b, opt)[0] == 0x20B, 'not PE32+ (64-bit)'
old = struct.unpack_from('<Q', b, opt + 72)[0]
struct.pack_into('<Q', b, opt + 72, mib << 20)
open(dst, 'wb').write(b)
print('stack reserve %d -> %d bytes; in sha256 %s; out sha256 %s' % (old, mib << 20, hashlib.sha256(open(src, 'rb').read()).hexdigest()[:16], hashlib.sha256(b).hexdigest()[:16]))
