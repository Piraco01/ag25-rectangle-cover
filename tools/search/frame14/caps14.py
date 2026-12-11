# Per-line excess caps and admissible shapes for K = 14 branches with largest area c (X <= 14c - 600, frame X >= 63).
import sys, struct, collections
from fractions import Fraction as Fr
def g_row(E, q): return Fr(2880 * q - 120 * E * E, 2880 + 240 * E + 576 * q - 19 * E * E)
def g_col(F, q): return Fr(12000 * q - 600 * F * F, 12000 + 1200 * F + 2880 * q - 114 * F * F)
NEED = 55
# linear slope over ALL e (q <= e^2 is the only constraint used; valid for any cell cap)
for name, g in (("row", g_row), ("col", g_col)):
    r = [g(e, e * e) / e for e in range(1, 200)]; s = max(r)
    print("%s: g(e,e^2) <= s*e for all e<200 with s = %s ~ %.4f; g(e,e^2)/e at e=10,20,40: %.3f %.3f %.3f" % (name, s, float(s), r[9], r[19], r[39]))
    for c in (48, 49, 50, 54):
        X = 14 * c - 600
        # one line with excess e > Ecap: g(e,e^2) + s*(X-e) < NEED  -> contradiction, so every line has e <= Ecap
        bad = [e for e in range(0, X + 1) if g(e, e * e) + s * (X - e) < NEED]
        ok = [e for e in range(0, X + 1) if e not in bad]
        print("   cap %d: X <= %d; linear-route total <= %.1f (need %d); line excess allowed: %s" % (c, X, float(s * X), NEED,
              ("<= %d" % max(ok)) if bad and max(ok) < min(bad) else (("none" if not ok else "all up to %d" % X) if not bad else "non-interval %s" % ok[:5])))
# shapes of maximal rectangles (points x lines) by area
B = open(sys.argv[1], 'rb').read(); n = struct.unpack_from('<i', B, 0)[0]
sh = collections.Counter()
for i in range(n):
    pm, lm = struct.unpack_from('<II', B, 4 + 8 * i); sh[(bin(pm).count('1'), bin(lm).count('1'))] += 1
print("maximal shapes (points x lines): count")
for (h, w), k in sorted(sh.items(), key=lambda x: -x[0][0] * x[0][1]): print("  %2dx%-2d area %2d: %d" % (h, w, h * w, k))
for c in (48, 49, 50):
    X = 14 * c - 600; slack = X - 63
    print("cap %d: total deficit from %d <= %d -> areas %d..%d: shapes %s" % (c, c, slack, c - slack, c,
          sorted({(h, w) for (h, w) in sh if c - slack <= h * w <= c}, key=lambda x: -x[0] * x[1])))
