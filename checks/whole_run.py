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
    tapes = {}
    for u, dp in dfiles.items():
        tapes[u] = read_tape(dp); os.remove(dp)
    return dict(rc=r.returncode, out=out, err=err, stats=stats, why=why, log=log, tapes=tapes)

if __name__ == "__main__":
    import sys
    exe = build(sys.argv[2:])
    r = run(exe, Path(sys.argv[1]))
    sys.stdout.write(r["out"]); sys.stderr.write(r["err"])
