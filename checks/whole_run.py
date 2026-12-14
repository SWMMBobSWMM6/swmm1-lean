#!/usr/bin/env python3
"""whole_run.py : build the whole 1971 program from the 67 C files, unchanged, on the stand-in runtime
checks/rt/rt.c, and run a card deck through it.

build(variants)   -> path of the program. A variant is a changed copy of one C file, made in a temporary
                     folder by a text replacement and used only to measure what a card does. None is offered
                     as a repair, and no file in engine_all/c is touched.
run(exe, deck, blank="null", alarm=120, fieldlog=False) -> dict(rc, out, err, stats, log)
"""
import os, re, subprocess, tempfile, shutil, hashlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CDIR = ROOT / "engine_all" / "c"
RT = ROOT / "checks" / "rt"
DECKS = ROOT / "engine_all" / "decks"
OUT = ROOT / "out" / "whole"

# name -> (file, [(old text, new text, times it must occur)])
VARIANTS = {
    # TRCHEK with the COMMON card ten other Storage routines carry (COMMON /TBLK/DT,NDT,KDT)
    "trchek_common": ("TRCHEK.c", [("    static real dt;\n",
                                    "    extern struct { real dt; integer ndt, kdt; } tblk_;\n#define dt tblk_.dt\n", 1)]),
    # SROUTE and PLUGS without the second conversion of the time step to seconds (stage 13, findings 37 and 38)
    "sroute_dt": ("SROUTE.c", [("    tblk_1.dt *= 60.f;\n", "", 1), ("    tblk_1.dt /= 60.f;\n", "", 1)]),
    "plugs_dt": ("PLUGS.c", [("    tblk_1.dt *= 60.f;\n", "", 1), ("    tblk_1.dt /= 60.f;\n", "", 1)]),
    # SWFLOW with the tape clock started at the storm's start time, not at zero (card SWFL144; stage 30, finding 103)
    "swflow_ttp": ("SWFLOW.c", [("    ttp = 0.f;\n", "    ttp = contr_1.tzero;\n", 1)]),
    # SWFLOW with the flow in use set to zero as well when the tape has no more records (cards SWFL274-276; finding 104)
    "swflow_tape_end": ("SWFLOW.c", [("L432:\n\t\t_BLNK__1.tt[i2 - 1] = 1e6f;\n",
                                      "L432:\n\t\t_BLNK__1.tt[i2 - 1] = 1e6f;\n\t\tfor (l = 1; l <= mjsw; ++l) _BLNK__1.qt[l + i1 * 20 - 21] = 0.f;\n", 1)]),
}

# Counting copies: each adds one statement, rt_count[k]++ (and a sum where named), at the card it counts. Built together
# with build(COUNTERS). Nothing else in the file changes, so the report is the same bytes as the program as listed.
X = "extern long rt_count[64]; extern double rt_sum[64];\n"
COUNTS = {
    1: "ROUTE: the first NEWTON call (ROUT 91, for the upstream area) does not converge",
    2: "ROUTE: label 50 entered, NEWTON or the table search did not converge (ROUT106)",
    3: "ROUTE: reason undetermined, the new Q and A are those of the step before (ROUT116-118)",
    4: "ROUTE: continuity tries to force Q above QMAX, label 60 (ROUT121-124)",
    5: "ROUTE: continuity tries to force Q below zero, the flow is set to zero (ROUT128-131); sum is the cu ft the cards' continuity is out by",
    6: "FINDA: the table search runs out, ALPHA of an earlier call is used (FIND 35-43)",
    7: "QUAL: the mixing equation gives a negative concentration and QUAL142 sets it to zero",
    8: "TRANS: a conduit surcharges (TRAN408)",
    9: "TRANS: a conduit surcharges though its flow is no more than the QFULL it is then granted (finding 33)",
    10: "SROUTE: TERM is negative and is reset to zero (SROU 35-38)",
    11: "TREAT: bar racks remove more solids than arrive, SSOU negative (TREA396); sum is the pounds",
    12: "RHYDRO: a subarea finds all ten gutter places taken and is wired to the inlet (RHYD118-120)",
    13: "WSHED: a negative depth is stored (WSHE 88)",
    14: "GUTTER: the surcharge exit is taken (GUTT162-164)",
    15: "ROUTE: a step routed by NEWTON (label 40)",
    16: "ROUTE: the table search fails in both directions (ROUT166-173, then label 50)",
    17: "ROUTE: a step routed by table search (ROUT150)",
    18: "TRANS: a conduit step (TRAN406)",
    19: "QUAL: a concentration computed by the mixing equation (QUAL139-141)",
    20: "ROUTE: of the steps sent to label 60, those where the upstream flow is above QFULL and is passed on as it is (ROUT124, 134-135); sum is the cu ft the cards' continuity is out by",
    21: "ROUTE: of the steps sent to label 60, those set to QFULL and AFULL (ROUT125-127); sum is the cu ft the cards' continuity is out by",
}
VARIANTS.update({
    "count_route": ("ROUTE.c", [
        ("#include \"f2c.h\"\n", "#include \"f2c.h\"\n" + X, 1),
        ("    if (kflag != 2) {\n\tgoto L35;\n    }\n", "    if (kflag != 2) {\n\tgoto L35;\n    }\n    rt_count[1]++;\n", 1),
        ("L50:\n", "L50:\n    rt_count[2]++;\n", 1),
        ("    _BLNK__1.a[_BLNK__1.m + 479] = _BLNK__1.a[_BLNK__1.m + 159];\n", "    rt_count[3]++;\n    _BLNK__1.a[_BLNK__1.m + 479] = _BLNK__1.a[_BLNK__1.m + 159];\n", 1),
        ("L60:\n", "L60:\n    rt_count[4]++;\n", 1),
        ("    _BLNK__1.q[_BLNK__1.m + 479] = _BLNK__1.qfull[_BLNK__1.m - 1];\n    _BLNK__1.a[_BLNK__1.m + 479] = _BLNK__1.afull[_BLNK__1.m - 1];\n",
         "    rt_count[21]++; rt_sum[21] += (1.f + _BLNK__1.c1[_BLNK__1.m - 1] + c2) * _BLNK__1.qfull[_BLNK__1.m - 1] * wd * _BLNK__1.dt;\n"
         "    _BLNK__1.q[_BLNK__1.m + 479] = _BLNK__1.qfull[_BLNK__1.m - 1];\n    _BLNK__1.a[_BLNK__1.m + 479] = _BLNK__1.afull[_BLNK__1.m - 1];\n", 1),
        ("L75:\n", "L75:\n    rt_count[20]++; rt_sum[20] += (_BLNK__1.q[_BLNK__1.m + 319] / _BLNK__1.qfull[_BLNK__1.m - 1] + _BLNK__1.c1[_BLNK__1.m - 1] * "
                    "_BLNK__1.a[_BLNK__1.m + 319] / _BLNK__1.afull[_BLNK__1.m - 1] + c2) * _BLNK__1.qfull[_BLNK__1.m - 1] * wd * _BLNK__1.dt;\n", 1),
        ("L65:\n", "L65:\n    rt_count[5]++; rt_sum[5] += c2 * _BLNK__1.qfull[_BLNK__1.m - 1] * wd * _BLNK__1.dt;\n", 1),
        ("L40:\n", "L40:\n    rt_count[15]++;\n", 1),
        ("\tcase 1:  goto L127;\n\tcase 2:  goto L50;\n", "\tcase 1:  goto L127;\n\tcase 2:  rt_count[16]++; goto L50;\n", 1),
        ("    ichk = 1;\n", "    ichk = 1;\n    rt_count[17]++;\n", 1)]),
    "count_finda": ("FINDA.c", [
        ("#include \"f2c.h\"\n", "#include \"f2c.h\"\n" + X, 1),
        ("L110:\n\t;\n    }\nL111:", "L110:\n\t;\n    }\n    rt_count[6]++;\nL111:", 1)]),
    "count_qual": ("QUAL.c", [
        ("#include \"f2c.h\"\n", "#include \"f2c.h\"\n" + X, 1),
        ("\tif (_BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 << 1) + 2) * 160 - \n\t\t1121] <= 0.f) {\n",
         "\trt_count[19]++; if (_BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 << 1) + 2) * 160 - 1121] < 0.f) rt_count[7]++;\n"
         "\tif (_BLNK__1.cpoll[_BLNK__1.m + (((ip << 1) + 2 << 1) + 2) * 160 - \n\t\t1121] <= 0.f) {\n", 1)]),
    "count_trans": ("TRANS.c", [
        ("#include \"f2c.h\"\n", "#include \"f2c.h\"\n" + X, 1),
        ("L90:\n\t    qi[_BLNK__1.m - 1] = total / _BLNK__1.barrel[_BLNK__1.m - 1];\n",
         "L90:\n\t    rt_count[18]++;\n\t    qi[_BLNK__1.m - 1] = total / _BLNK__1.barrel[_BLNK__1.m - 1];\n", 1),
        ("\t    nneed = _BLNK__1.inue[_BLNK__1.m - 1];\n\t    surge2[nneed - 1] = (qi",
         "\t    rt_count[8]++; if (qi[_BLNK__1.m - 1] <= _BLNK__1.qfull[_BLNK__1.m - 1]) rt_count[9]++;\n"
         "\t    nneed = _BLNK__1.inue[_BLNK__1.m - 1];\n\t    surge2[nneed - 1] = (qi", 1)]),
    "count_sroute": ("SROUTE.c", [
        ("#include \"f2c.h\"\n", "#include \"f2c.h\"\n" + X, 1),
        ("    term = 0.f;\n", "    rt_count[10]++;\n    term = 0.f;\n", 1)]),
    "count_treat": ("TREAT.c", [
        ("#include \"f2c.h\"\n", "#include \"f2c.h\"\n" + X, 1),
        ("    _BLNK__1.ssou[0] = _BLNK__1.ssin[0] - _BLNK__1.ssrm[0];\n",
         "    _BLNK__1.ssou[0] = _BLNK__1.ssin[0] - _BLNK__1.ssrm[0];\n    if (_BLNK__1.ssou[0] < 0.f) { rt_count[11]++; rt_sum[11] -= _BLNK__1.ssou[0]; }\n", 1)]),
    "count_rhydro": ("RHYDRO.c", [
        ("#include \"f2c.h\"\n", "#include \"f2c.h\"\n" + X, 1),
        ("L240:\n\t    ;\n\t}\n/* ******** DIRECT INLET CONNECTION", "L240:\n\t    ;\n\t}\n\trt_count[12]++;\n/* ******** DIRECT INLET CONNECTION", 1)]),
    "count_wshed": ("WSHED.c", [
        ("#include \"f2c.h\"\n", "#include \"f2c.h\"\n" + X, 1),
        ("L290:\n\t    _BLNK__1.wdepth[j + k * 160 - 161] = dcorr;\n", "L290:\n\t    if (dcorr < 0.f) rt_count[13]++;\n\t    _BLNK__1.wdepth[j + k * 160 - 161] = dcorr;\n", 1)]),
    "count_gutter": ("GUTTER.c", [
        ("#include \"f2c.h\"\n", "#include \"f2c.h\"\n" + X, 1),
        ("L390:\n", "L390:\n\trt_count[14]++;\n", 1)]),
})
COUNTERS = [k for k in VARIANTS if k.startswith("count_")]
# A tracing copy of LOOPQL.c: the load MADD(14,1) used in each quality cycle's source step (LOOP 288).
VARIANTS["trace_madd14"] = ("LOOPQL.c", [
    ("#include \"f2c.h\"\n", "#include \"f2c.h\"\nextern double rt_trace[8192]; extern long rt_ntrace;\n", 1),
    ("/* L288: */\n", "/* L288: */\n\t\tif (j == 14 && kc == 1 && rt_ntrace < 8192) rt_trace[rt_ntrace++] = _BLNK__1.madd[j + kc * 100 - 101];\n", 1)])

def sha(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()

def build(variants=()):
    variants = tuple(sorted(variants))
    OUT.mkdir(parents=True, exist_ok=True)
    exe = OUT / ("swmm1" + "".join("_" + v for v in variants))
    tmp = Path(tempfile.mkdtemp(prefix="swmm1_whole_"))
    try:
        changed = {}
        for v in variants:
            f, reps = VARIANTS[v]
            s = changed.get(f) or (CDIR / f).read_text(errors="replace")
            for old, new, times in reps:
                assert s.count(old) == times, (v, old, s.count(old))
                s = s.replace(old, new)
            changed[f] = s
        srcs = []
        for p in sorted(CDIR.glob("*.c")):
            if p.name in changed:
                q = tmp / p.name; q.write_text(changed[p.name]); srcs.append(str(q))
            else:
                srcs.append(str(p))
        cmd = ["gcc", "-O0", "-w", "-I", str(RT)] + srcs + [str(RT / "rt.c"), "-lm", "-o", str(exe)]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode != 0:
            raise RuntimeError("build failed: " + r.stderr[-2000:])
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    return exe

STAT = re.compile(r"cards read (\d+) of (\d+); numeric fields (\d+); blank rules differ on (\d+); cards with unread punches (\d+); "
                  r"report lines (\d+); tape records written (\d+) read (\d+)")

def read_tape(path):
    """The records of a tape written by RT_DUMP, as a list of bytes."""
    b = Path(path).read_bytes(); out = []; i = 0
    while i + 4 <= len(b):
        n = int.from_bytes(b[i:i + 4], "little"); out.append(b[i + 4:i + 4 + n]); i += 4 + n
    return out

def run(exe, deck, blank="null", alarm=120, fieldlog=False, dump=()):
    """deck: a path, or the text of a deck. dump: tape units to return (r["tapes"][unit] = list of records)."""
    text = Path(deck).read_text() if isinstance(deck, (Path,)) or (isinstance(deck, str) and "\n" not in deck) else deck
    env = dict(os.environ, RT_BLANK=blank, RT_ALARM=str(alarm))
    logp = None
    if fieldlog:
        fd, logp = tempfile.mkstemp(prefix="swmm1_fields_"); os.close(fd); env["RT_FIELDLOG"] = logp
    dfiles = {}
    for u in dump:
        fd, dp = tempfile.mkstemp(prefix="swmm1_tape%d_" % u); os.close(fd); dfiles[u] = dp
    if dfiles: env["RT_DUMP"] = ",".join("%d:%s" % kv for kv in dfiles.items())
    r = subprocess.run([str(exe)], input=text.encode("latin-1", "replace"), capture_output=True, env=env, timeout=alarm + 60)
    out = r.stdout.decode("latin-1"); err = r.stderr.decode("latin-1")
    m = STAT.search(err)
    stats = dict(zip(("cards_read", "cards", "fields", "differ", "unread", "lines", "tape_written", "tape_read"),
                     map(int, m.groups()))) if m else {}
    why = ""
    for l in err.split("\n"):
        if l.startswith("RT: ") and "cards read" not in l: why = l[4:]
    log = ""
    if logp:
        log = Path(logp).read_text(errors="replace"); os.remove(logp)
    counts = {}
    for m_ in re.finditer(r"RT: COUNT (\d+) (\d+) (\S+)", err):
        counts[int(m_.group(1))] = (int(m_.group(2)), float(m_.group(3)))
    trace = [float(m_.group(2)) for m_ in re.finditer(r"RT: TRACE (\d+) (\S+)", err)]
    tapes = {}
    for u, dp in dfiles.items():
        tapes[u] = read_tape(dp); os.remove(dp)
    return dict(rc=r.returncode, out=out, err=err, stats=stats, why=why, log=log, tapes=tapes, counts=counts, trace=trace)

if __name__ == "__main__":
    import sys
    exe = build(sys.argv[2:])
    r = run(exe, Path(sys.argv[1]))
    sys.stdout.write(r["out"]); sys.stderr.write(r["err"])
