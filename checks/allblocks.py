#!/usr/bin/env python3
"""The 65-unit SWMM 1 archive (engine_all/fortran, the listing as printed) against this project.

1. Do the Runoff cards there say the same as the Runoff cards the Lean files transcribe
   (engine/src)? Compared card by card by card number.
2. Census of every DO loop in all 65 units. The C of that archive is f2c output, and f2c without
   its -onetrip switch tests a loop count before the first trip, where FORTRAN IV on the 360 ran
   the body once regardless. A loop whose count can be zero is therefore a place where the 1971
   program and the C can part company (Swmm1/Loops.lean, `trips_differ`).

   The census is mechanical. "guard seen" means one of the four statements before the DO tests
   the bound variable against 0 or 1; "no guard seen" means only that: a list to read by hand,
   not a list of defects.
"""
import json, pathlib, re
import cards
HERE = pathlib.Path(__file__).parent; ROOT = HERE.parent
OLD, NEW = ROOT / "engine" / "src", ROOT / "engine_all" / "fortran"

def bycard(path):
    d = {}
    for raw in path.read_text(errors="replace").split("\n"):
        if len(raw) < 73 or raw[:1] in "C*": continue
        tag = raw[72:80].replace(" ", "")
        if tag: d[tag] = re.sub(r"\s+", "", raw[:72]).upper()
    return d
pairs = [("runoff.f", "RUNOFF.f"), ("hydro.f", "HYDRO.f"), ("rhydro.f", "RHYDRO.f"), ("wshed.f", "WSHED.f"), ("gutter.f", "GUTTER.f"), ("hcurve.f", "HCURVE.f"), ("sfqual.f", "SFQUAL.f")]
cmp_rows, total, differ = [], 0, []
for a, b in pairs:
    ca, cb = bycard(OLD / a), bycard(NEW / b)
    d = [k for k in ca if k in cb and ca[k] != cb[k]]
    kinds = []
    for k in d:
        is_text = ("FORMAT(" in ca[k] or "'" in ca[k] or re.match(r"^[0-9*.]?\W", ca[k]) is not None or "H" in ca[k][:8])
        kinds.append(dict(card=k, lean_copy=ca[k][:70], archive=cb[k][:70], kind="FORMAT or continuation text" if is_text else "statement"))
    total += len(ca); differ += kinds
    cmp_rows.append(dict(routine=b, cards=len(ca), missing_either_side=len(set(ca) ^ set(cb)), differing=len(d)))
stmt_diff = [x for x in differ if x["kind"] == "statement"]

loops = []
for f in sorted(NEW.glob("*.f")):
    st = cards.fortran_statements(f)
    consts = set()
    for s in st:
        m = re.match(r"^([A-Z][A-Z0-9]*)=(\d+)$", s["text"])
        if m: consts.add(m.group(1))
    for i, s in enumerate(st):
        p = cards.parse_f(s["text"])
        if p[0] != "do": continue
        lo, hi = p[2][0], p[2][1]
        if re.match(r"^\d+$", lo) and re.match(r"^\d+$", hi): kind = "literal bounds"
        elif re.match(r"^\d+$", lo) and hi in consts: kind = "constant set in the routine"
        else:
            var = re.match(r"[A-Z][A-Z0-9]*", hi)
            prev = " ".join(x["text"] for x in st[max(0, i - 4):i])
            guarded = bool(var and re.search(r"IF\(" + re.escape(var.group(0)) + r"\.(LT\.1|LE\.0|EQ\.0|GT\.0|GE\.1|NE\.0)\)", prev))
            kind = "data dependent, guard seen" if guarded else "data dependent, no guard seen"
        loops.append(dict(unit=f.stem, card=s["cards"][0], loop="DO %s=%s" % (p[1], ",".join(p[2])), kind=kind))
summary = {}
for l in loops: summary[l["kind"]] = summary.get(l["kind"], 0) + 1
byunit = {}
for l in loops:
    if l["kind"] == "data dependent, no guard seen": byunit[l["unit"]] = byunit.get(l["unit"], 0) + 1
# the SFQU398 pattern: the count is a variable the routine computes as X-1, X-Y or X/Y, and nothing nearby tests it
computed = []
for f in sorted(NEW.glob("*.f")):
    st = cards.fortran_statements(f)
    made = {}
    for s_ in st:
        m = re.match(r"^([A-Z][A-Z0-9]*)=([A-Z][A-Z0-9()]*(?:-[A-Z0-9()]+|/[A-Z0-9()]+))$", s_["text"])
        if m: made[m.group(1)] = (s_["cards"][0], s_["text"])
    for l in loops:
        if l["unit"] != f.stem or l["kind"] != "data dependent, no guard seen": continue
        hi = l["loop"].split("=", 1)[1].split(",")[1]
        if hi in made: computed.append(dict(l, bound_set_at=made[hi][0], bound_is=made[hi][1]))
readme = (ROOT / "engine_all" / "README_archive.md").read_text() if (ROOT / "engine_all" / "README_archive.md").exists() else ""
out = dict(runoff_cards=dict(total=total, rows=cmp_rows, differing=differ, differing_statements=stmt_diff),
           do_loops=dict(units=len(list(NEW.glob("*.f"))), total=len(loops), summary=summary, no_guard_by_unit=byunit,
                         computed_upper_bound=computed, all=loops),
           f2c_onetrip_switch_used="-onetrip" in readme)
(HERE / "allblocks_results.json").write_text(json.dumps(out, indent=1))
print("Runoff cards compared:", total, "| differing:", len(differ), "| executable statements among them:", len(stmt_diff))
import sys
VERB = "-v" in sys.argv
for x in differ if VERB else []: print("   %-8s %s | %s" % (x["card"], x["lean_copy"][:52], x["archive"][:52]))
print("DO loops in %d units: %d" % (out["do_loops"]["units"], len(loops)), summary)
print("f2c -onetrip in the archive's build line:", out["f2c_onetrip_switch_used"])
print("loops whose count the routine computes as X-1, X-Y or X/Y, no guard seen:", len(computed))
for l in computed if VERB else []: print("   %-8s %-9s %-24s %s  (%s)" % (l["unit"], l["card"], l["loop"], l["bound_is"], l["bound_set_at"]))
