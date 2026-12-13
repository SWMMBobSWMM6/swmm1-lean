"""tabular_check.py : stage 22.  Conduits with a tabulated flow-area curve (ROUT138-184).
V1  census of the eight printed flow and depth tables (BLOCK DATA TRBLK)
V2  the circular tables against the geometry of a circle
V3  the solve of ROUT147-183, ported in exact rationals, on the printed circular table
V4  FINDA (FIND 33-43), ported: inverse inside the table, no answer above it
V5  the water-surface slope of ROUT 66-74 with the printed depth table and with the circle
V6  IOLD is assigned once in the whole program; type 1 is a tabular conduit
The ports are mine.  They are not the engine."""
import json, math, pathlib, random, re, sys
from fractions import Fraction as Fr
H = pathlib.Path(__file__).resolve().parent; sys.path.insert(0, str(H))
import shape_tables as S
T = S.tables(); random.seed(22)
R, ok_all = {}, True
def rec(name, ok, **kw):
    global ok_all
    R[name] = dict(ok=bool(ok), **kw); ok_all &= bool(ok); print("PASS" if ok else "FAIL", name, kw.get("note", ""))
NAMES = {1: "circular", 3: "egg-shaped", 4: "horseshoe", 5: "gothic", 6: "catenary", 7: "semi-elliptical", 8: "basket-handle", 9: "semi-circular"}
DA = Fr(1, 50)

# ---- V1
cen = {}
for nt, nm in NAMES.items():
    q, d = T["QNORM"][nt], T["DNORM"][nt]
    imax = max(range(51), key=lambda i: q[i])
    cen[nm] = dict(type=nt, klass=int(T["KLASS"][nt - 1]), points=int(T["MM"][nt - 1]), flow_max=float(q[imax]), flow_max_at=imax / 50, psimax=float(T["PSIMAX"][nt - 1]),
                   alfmax=float(T["ALFMAX"][nt - 1]), flow_falls=[i + 1 for i in range(50) if q[i + 1] < q[i]], depth_falls=[i + 1 for i in range(50) if d[i + 1] < d[i]],
                   depth_low=[float(x) for x in d[:8]], ends_ok=bool(q[0] == 0 and q[50] == 1 and d[0] == 0 and d[50] == 1))
want_depth = {"circular": [5], "egg-shaped": [2], "horseshoe": [], "gothic": [2, 3], "catenary": [3, 4], "semi-elliptical": [3, 4, 5], "basket-handle": [], "semi-circular": []}
rec("V1 the eight flow tables fall only near full; five depth tables fall below ALPHA = 0.12",
    all(v["klass"] == 2 and v["points"] == 51 and v["ends_ok"] and set(v["flow_falls"]) <= {49, 50} for v in cen.values()) and all(cen[k]["depth_falls"] == w for k, w in want_depth.items()),
    census=cen, note="depth tables that fall: " + ", ".join("%s at segment %s" % (k, v["depth_falls"]) for k, v in cen.items() if v["depth_falls"]))

# ---- V2
def circle(alpha):
    if alpha <= 0: return 0.0, 0.0
    lo, hi = 0.0, 2 * math.pi
    for _ in range(90):
        m = (lo + hi) / 2
        if (m - math.sin(m)) / (2 * math.pi) < alpha: lo = m
        else: hi = m
    th = (lo + hi) / 2
    return (1 - math.cos(th / 2)) / 2, alpha * (1 - math.sin(th) / th) ** (2 / 3)        # depth/D, Q/Qfull by Manning
qc, dc = T["QNORM"][1], T["DNORM"][1]
rows2 = [dict(alpha=i / 50, depth_table=float(dc[i]), depth_circle=circle(i / 50)[0], flow_table=float(qc[i]), flow_circle=circle(i / 50)[1]) for i in range(51)]
bad_d = [r for r in rows2 if abs(r["depth_table"] - r["depth_circle"]) > 0.02]
max_q = max(abs(r["flow_table"] - r["flow_circle"]) for r in rows2)
max_d_rest = max(abs(r["depth_table"] - r["depth_circle"]) for r in rows2 if r not in bad_d)
rec("V2 the circular depth table is the circle except at ALPHA = 0.06 and 0.08",
    [r["alpha"] for r in bad_d] == [0.06, 0.08] and max_q < 0.01 and max_d_rest < 0.0125,
    low_rows=rows2[:9], off=bad_d, max_flow_difference=max_q, max_depth_difference_elsewhere=max_d_rest,
    note="printed %.5f and %.5f where the circle gives %.5f and %.5f; flow table within %.4f everywhere" % (bad_d[0]["depth_table"], bad_d[1]["depth_table"], bad_d[0]["depth_circle"], bad_d[1]["depth_circle"], max_q))

# ---- V3 : ROUT147-183
def an(i): return Fr(i - 1, 50)
def trial(q, i, c1, c2, eps):
    """One pass through ROUT155-165 or 177-181 for segment i (1-based).  Returns (alpha, ps) or None."""
    s = (q[i] - q[i - 1]) / DA                                               # ROUT155
    if s + c1 == 0:                                                          # ROUT156
        if abs(c2 + q[i - 1] - s * an(i)) > eps: return None                 # ROUT177
        alpha = an(i) + DA / 2                                               # ROUT178
    else:
        alpha = (-q[i - 1] - c2 + s * an(i)) / (s + c1)                      # ROUT159
        if alpha > 1 or alpha < 0: return None                               # ROUT161
    L = int(alpha / DA) + 1                                                  # ROUT162 (truncation; alpha >= 0)
    qL1 = q[L] if L < 51 else Fr(0)                                          # QNORM(NT,52) is DNORM(NT,1) = 0 in COMMON
    ps = q[L - 1] + (alpha - an(L)) / DA * (qL1 - q[L - 1])                  # ROUT163-164
    if s + c1 != 0 and abs(ps + c1 * alpha + c2) > eps: return None          # ROUT165
    return alpha, ps
def solve(q, c1, c2, iold, isign, mmm=51, eps=Fr(0)):
    i, ichk, tried = iold, 1, 0                                              # ROUT149-150
    while True:
        if 0 < i < mmm:                                                      # ROUT168
            tried += 1; r = trial(q, i, c1, c2, eps)
            if r: return dict(alpha=r[0], ps=r[1], seg=i, tried=tried)
            i += isign; continue                                             # ROUT167
        if ichk == 2: return dict(alpha=None, tried=tried)                   # ROUT169 -> 50
        isign = -isign; i = iold + isign; ichk = 2                           # ROUT171-173
def table(q, alpha):
    L = min(int(alpha / DA) + 1, 50); return q[L - 1] + (alpha - an(L)) / DA * (q[L] - q[L - 1])
n3, same, lowest, exact, two, tries1, triesT = 3000, 0, 0, 0, 0, 0, 0
for _ in range(n3):
    c1 = Fr(random.randint(2, 300), 100); astar = Fr(random.randint(1, 9999), 10000); c2 = -table(qc, astar) - c1 * astar
    up, dn = solve(qc, c1, c2, 1, 1), solve(qc, c1, c2, 1, -1)
    roots = sorted(r[0] for r in (trial(qc, i, c1, c2, Fr(0)) for i in range(1, 51)) if r)
    same += up["alpha"] == dn["alpha"] and up["alpha"] is not None
    lowest += up["alpha"] == roots[0]
    exact += up["ps"] + c1 * up["alpha"] + c2 == 0 and up["ps"] == table(qc, up["alpha"])
    two += len(set(roots)) > 1
    tries1 += up["tried"]
    triesT += solve(qc, c1, c2, min(int(astar / DA) + 1, 50), 1)["tried"]
ex = solve(qc, Fr(1, 5), Fr(-5, 4), 1, 1); ex_roots = sorted(float(r[0]) for r in (trial(qc, i, Fr(1, 5), Fr(-5, 4), Fr(0)) for i in range(1, 51)) if r)
rec("V3 the solve returns an exact point of the table on the line, the lowest crossing, whatever ISIGN",
    same == n3 and lowest == n3 and exact == n3 and two > 0 and ex["seg"] == 48 and len(ex_roots) == 2,
    cases=n3, same_for_both_isign=same, lowest_crossing=lowest, exact_root_on_table=exact, cases_with_two_crossings=two,
    mean_segments_tried=tries1 / n3, mean_segments_tried_if_iold_were_kept=triesT / n3, example_roots=ex_roots, example_segment=ex["seg"],
    note="%d cases; %d have two crossings; %.1f segments tried a call, %.1f had IOLD held the last segment" % (n3, two, tries1 / n3, triesT / n3))

# ---- V4 : FINDA
def finda(q, ps, stale, mmm=51):
    """FIND 33-43.  Returns (alpha, found)."""
    alpha, found = stale, False
    for i in range(1, mmm + 1):                                              # FIND 35
        nxt = q[i] if i < 51 else Fr(0)                                      # QNORM(NT,52) is DNORM(NT,1) = 0
        if ps < nxt: alpha = an(i) + (ps - q[i - 1]) / (nxt - q[i - 1]) * DA; found = True; break     # FIND 37-38
        if ps == nxt: alpha = an(i + 1); found = True; break                 # FIND 40
    return alpha, found                                                      # FIND 43 uses alpha either way
qmax = max(qc); inv = 0
for _ in range(2000):
    ps = Fr(random.randint(1, int(qmax * 100000)), 100000); a, f = finda(qc, ps, Fr(-1))
    inv += f and table(qc, a) == ps and a <= Fr(24, 25)
stale = Fr(37, 100); above = finda(qc, Fr(11, 10), stale); atmax = finda(qc, Fr(27, 25), stale)
rec("V4 FINDA inverts the table up to its maximum and returns the old ALPHA above it",
    inv == 2000 and above == (stale, False) and atmax[1] and above[0] == stale,
    inverse_cases=inv, table_maximum=float(qmax), ps_1_10=dict(alpha_returned=float(above[0]), found=above[1], stale_alpha_given=float(stale)),
    ps_1_08=dict(alpha=float(atmax[0]), found=atmax[1]),
    note="2000 flows inverted exactly; PS = 1.10 (table maximum %.5f) returns the ALPHA left by the call before" % float(qmax))

# ---- V5 : WSLOPE
def dtab(alpha): return table(dc, alpha)
P2, SLOPE = Fr(1, 100), Fr(1, 1000)
worst, n_pos, n_pos_circle, pairs = (Fr(0), None), 0, 0, 0
for i in range(0, 11):
    for j in range(i, 11):                               # upstream area <= downstream area, both up to ALPHA = 0.20
        pairs += 1; term = P2 * (dc[i] - dc[j])
        n_pos += term > 0; n_pos_circle += circle(i / 50)[0] - circle(j / 50)[0] > 0
        if term > worst[0]: worst = (term, (i / 50, j / 50))
ws = SLOPE + worst[0]
rec("V5 with the printed depth table a pipe shallower upstream than downstream can get a steeper slope",
    n_pos > 0 and n_pos_circle == 0 and worst[1] == (0.08, 0.1) and ws == Fr(36301, 10000000),
    pairs=pairs, pairs_with_a_positive_depth_term=n_pos, the_same_with_the_circle=n_pos_circle, worst_pair=worst[1], slope_used=float(ws),
    slope_ratio=float(ws / SLOPE), qfull_ratio=math.sqrt(float(ws / SLOPE)),
    note="%d of %d pairs; worst ALPHA %.2f over %.2f: slope %.7f for %.3f, QFULL times %.2f" % (n_pos, pairs, worst[1][0], worst[1][1], float(ws), float(SLOPE), math.sqrt(float(ws / SLOPE))))

# ---- V6 : the texts
F = H.parent / "engine_all" / "fortran"
assign = []
for f in sorted(F.glob("*.f")):
    for ln in f.read_text().splitlines():
        t = ln[:72]
        if t[:1] in "Cc": continue
        if re.search(r"\bIOLD\s*\([^)]*\)\s*=[^=]", t): assign.append("%s %s" % (ln[72:80].strip(), t.strip()))
klass = [int(x) for x in T["KLASS"][:15]]
rec("V6 IOLD is assigned by one card; types 1, 3-9 and 13-15 are tabular conduits",
    len(assign) == 1 and "IOLD(K)=1" in assign[0] and [i + 1 for i, k in enumerate(klass) if k == 2] == [1, 3, 4, 5, 6, 7, 8, 9, 13, 14, 15],
    assignments=assign, klass=klass, note=assign[0])
(H / "tabular_results.json").write_text(json.dumps(R, indent=1, default=str))
print("tabular conduit checks:", "all pass" if ok_all else "FAILED")
sys.exit(0 if ok_all else 1)
