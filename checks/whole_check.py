#!/usr/bin/env python3
"""whole_check.py : stage 32. The whole 1971 program, built from the 67 C files unchanged on the stand-in
runtime checks/rt/rt.c (no libf2c), run on the decks of the swmm1-c archive.

K1  the 67 files are the archive's, byte for byte, and the program links with rt.c alone
K2  Baker Street (Volume II Tables 2-7, 2-8, 2-10, 2-11): flows and costs, scored by the archive's script
K3  Wingohocking, July 1967: the dry-weather table of FILTH against Table 5-1
K4  Cincinnati and Kingman Lake: the figures the archive's own build recorded
K5  Receiving Water example: the stages of Table 6-4, whole block
K6  the two blank rules: every numeric field of ten decks reads the same; the reports are the same bytes
K7  a number one column to the left: the same under the skip rule, ten times as much under the zero rule
K8  punches no FORMAT field reads: titles, block names, and two cards
K9  TRCHEK: the time step is not in its COMMON; a plant with high-rate filters is refused
K10 TRCHEK with the COMMON card: the Kingman design table of Volume II, Table 4-3
K11 a refused Storage run leaves its cards for MAIN, which stops at the first
K12 finding 107 in a whole run: a level code off its list is priced, with the label of another level
"""
import json, re, sys, hashlib
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT / "engine_all" / "tools"))
import whole_run as W
import score_baker, score_wingo, score_v2b

D = W.DECKS
OUT = ROOT / "out" / "whole"
RES = {}
ok_all = True

def check(name, cond, note):
    global ok_all
    ok_all = ok_all and bool(cond)
    RES[name] = dict(ok=bool(cond), note=note)
    print(("PASS " if cond else "FAIL ") + name + ": " + note)

def save(name, text):
    OUT.mkdir(parents=True, exist_ok=True)
    p = OUT / name; p.write_text(text, errors="replace"); return p

# ------------------------------------------------------------------ K1
sums = {}
for l in (W.CDIR / "SHA256SUMS").read_text().split("\n"):
    if l.strip():
        h, f = l.split(); sums[f] = h
files = sorted(p.name for p in W.CDIR.glob("*.c"))
same = sum(1 for f in files if sums.get(f) == W.sha(W.CDIR / f))
lines = sum(len((W.CDIR / f).read_text(errors="replace").split("\n")) - 1 for f in files)
exe = W.build()
calls = {}
for f in files:
    s = (W.CDIR / f).read_text(errors="replace")
    for name in ("do_fio", "s_wsfe", "s_rsfe", "do_uio", "s_rsue", "s_wsue", "f_rew", "f_end", "s_stop", "pow_dd", "pow_ri", "r_lg10", "r_sign"):
        calls[name] = calls.get(name, 0) + len(re.findall(r"\b" + name + r"\(", s))
check("K1", len(files) == 67 and same == 67 and len(sums) == 67 and exe.exists(),
      f"{same} of {len(files)} C files match the archive's checksums ({lines} lines); the whole program links with checks/rt/rt.c and the C library alone")
RES["K1"]["calls"] = calls

# ------------------------------------------------------------------ the runs
DECKS = [("baker_street_rect", "Baker Street, San Francisco, 19-20 Dec 1969 (rectangular trunk)", "Executive, Runoff, Transport, Graph, Storage twice"),
         ("baker_street_egg", "Baker Street, the trunk as an egg", "the same blocks"),
         ("baker_street_rect_3options", "Baker Street, three treatment options as printed", "the same, Storage three times"),
         ("wingohocking_jul", "Wingohocking, Philadelphia, 3 July 1967", "Executive, Runoff, Transport, Graph"),
         ("wingohocking_aug", "Wingohocking, 3-4 Aug 1967, with the basin", "Executive, Runoff, Transport, Graph, Storage"),
         ("kingman", "Kingman Lake, Washington, 22 July 1969", "Executive, Runoff, Transport, Graph, Transport, Graph"),
         ("kingman_storage", "Kingman Lake, basin and plant", "Executive, Runoff, Transport, Storage"),
         ("kingman_receiving", "Kingman Lake, Potomac-Anacostia", "Executive, Receiving Water"),
         ("cincinnati", "Bloody Run, Cincinnati, 12 May 1970", "Executive, Runoff, Transport, Graph"),
         ("receiving_table_6-3", "User's Manual Table 6-3, demonstration estuary", "Executive, Receiving Water")]
R = {}
rows = []
for name, what, blocks in DECKS:
    r = W.run(exe, D / (name + ".dat"), fieldlog=True)
    R[name] = r; r["path"] = save(name + ".out", r["out"])
    st = r["stats"]
    rows.append(dict(deck=name, what=what, blocks=blocks, cards=st["cards"], cards_read=st["cards_read"], fields=st["fields"],
                     differ=st["differ"], unread=st["unread"], lines=st["lines"], tape_written=st["tape_written"], tape_read=st["tape_read"],
                     end=r["why"], rc=r["rc"]))
    print(f"     {name}: {st['cards_read']} of {st['cards']} cards, {st['fields']} numeric fields, {st['lines']} report lines, ends {r['why']} (status {r['rc']})")
RES["runs"] = rows

# ------------------------------------------------------------------ K2 Baker Street
def baker(name):
    runs = score_baker.parse(str(R[name]["path"]))
    return score_baker.score(runs), score_baker.score(runs[:1], ['q_tot', 'bod_arr', 'ss_arr', 'bod_red', 'ss_red', 'pct_all_q', 'pct_treated_q']), runs
br, bq, bruns = baker("baker_street_rect")
be, _, _ = baker("baker_street_egg")
eng = score_baker.engine(bruns[0])
check("K2", br["n"] == 95 and br["within1pct"] == 95 and br["same_as_printed"] == 88 and be["within1pct"] == 93
      and be["worst"][2] == 6.48 and abs(be["worst"][3] - 6.39) < 0.005 and bq["n"] == 53 and bq["within1pct"] == 10,
      f"Baker Street, rectangular trunk: {br['within1pct']} of {br['n']} flow and cost figures of the 1971 tables within 1 per cent, {br['same_as_printed']} to the printed digit "
      f"(the archive's build recorded 95 and 88); egg trunk {be['within1pct']} of 95, the 6.48 cfs printing as {be['worst'][3]:.2f}; "
      f"quality figures {bq['within1pct']} of {bq['n']} within 1 per cent (suspended solids arriving {eng['ss_arr'][2]:.2f} mg/l where the 1971 table prints 53,170.29)")
RES["K2"].update(rect=br, egg=be, quality=bq, sample=dict(avflow=eng["avflow"], cost_tot=eng.get("cost_tot"), ss_arr=eng["ss_arr"][:4]))

# ------------------------------------------------------------------ K3 Wingohocking
ws = score_wingo.score(str(R["wingohocking_jul"]["path"]))
check("K3", ws["rows"] == 51 and ws["n"] == 153 and ws["same"] == 150,
      f"Wingohocking: {ws['same']} of {ws['n']} dry-weather flow, BOD and SS figures of 51 subareas print as Table 5-1 of Volume II does; the three that differ: {ws['bad']}")
RES["K3"].update(bad=ws["bad"], sub_same=ws["sub_same"], sub_n=ws["sub_n"])

# ------------------------------------------------------------------ K4 Cincinnati, Kingman
ci = score_v2b.cinci(str(R["cincinnati"]["path"])); kg = score_v2b.king(str(R["kingman"]["path"]))
c_ok = abs(ci["dwf107"] - 13.94) < 0.005 and abs(ci["peak"] - 1821.2) < 0.5 and ci["peak_step"] == 14 and abs(ci["continuity_pct"] - 17.76) < 0.01
k_ok = ([round(x) for x in kg["bod"]] == [4, 226, 49] and [round(x) for x in kg["ss"]] == [31, 873, 260]
        and round(kg["pk_without"]) == 5091 and round(kg["pk_with"]) == 4136 and round(kg["pk_relief"]) == 2007
        and round(kg["tot_ss"]) == 403815 and round(kg["tot_bod"]) == 38507)
check("K4", c_ok and k_ok,
      f"Cincinnati: dry-weather flow at element 107 {ci['dwf107']:.2f} cfs, peak {ci['peak']:.1f} cfs at step {ci['peak_step']}, continuity error {ci['continuity_pct']:.2f} per cent; "
      f"Kingman Lake: peak {kg['pk_without']:.0f} cfs without relief, {kg['pk_with']:.0f} with, {kg['pk_relief']:.0f} in the relief sewer, BOD {kg['tot_bod']:.0f} lb, SS {kg['tot_ss']:.0f} lb: "
      f"each the figure the archive's own build recorded")
RES["K4"].update(cinci={k: v for k, v in ci.items() if k != "q107"}, king={k: v for k, v in kg.items() if not k.startswith("q_") and k not in ("bod30", "ss30")})

# ------------------------------------------------------------------ K5 Receiving Water, Table 6-4
M = json.loads((ROOT / "engine_all" / "reference" / "manual_recv.json").read_text())
L = R["receiving_table_6-3"]["out"].split("\n")
starts = [i for i, l in enumerate(L) if "JUNCTION    1     JUNCTION    2" in l]
def stage_table(start):
    rows_ = []
    for l in L[start + 2:start + 40]:
        w = l.split()
        if len(w) == 7:
            try: rows_.append([float(x) for x in w])
            except ValueError: pass
    return rows_
t2 = stage_table(starts[1]) if len(starts) > 1 else []
d2 = max(abs(a - b) for a, b in zip([r[2] for r in t2], M["j2"])) if t2 else 9
d8 = max(abs(a - b) for a, b in zip([r[5] for r in t2], M["j8"])) if t2 else 9
check("K5", len(starts) == 2 and len(t2) == 26 and len(M["j2"]) == 26 and d2 < 0.005 and d8 < 0.005,
      f"Receiving Water example, whole block (INDATA, TIDCF, SWFLOW, PRTOUT and the rest as compiled): the 26 hourly stages of day 2 at junctions 2 and 8 "
      f"are within {max(d2, d8):.4f} ft of Table 6-4 of the User's Manual (junction 2 {d2:.4f}, junction 8 {d8:.4f})")
RES["K5"].update(d2=d2, d8=d8)

# ------------------------------------------------------------------ K6 the two blank rules
nf = sum(r["fields"] for r in rows); nd = sum(r["differ"] for r in rows); same_bytes = 0
for name, _, _ in DECKS:
    z = W.run(exe, D / (name + ".dat"), blank="zero")
    if z["out"] == R[name]["out"] and z["rc"] == R[name]["rc"]: same_bytes += 1
check("K6", nd == 0 and same_bytes == len(DECKS) and nf > 20000,
      f"{nf} numeric fields read from {sum(r['cards_read'] for r in rows)} cards of ten decks: the two blank rules differ on {nd}; "
      f"run under the zero rule, {same_bytes} of {len(DECKS)} reports are the same bytes")
RES["K6"].update(fields=nf, differ=nd)

# ------------------------------------------------------------------ K7 one column to the left
deck = (D / "baker_street_rect.dat").read_text()
card = "       7.0        25      1970    1.1452"
moved = "       7.0       25       1970    1.1452"
assert deck.count(card) == 2
d7 = deck.replace(card, moved)
a = W.run(exe, d7, fieldlog=True); z = W.run(exe, d7, blank="zero")
def cost_line(out, key):
    for l in out.split("\n"):
        if key in l: return " ".join(l.split())
    return ""
def totals(out):
    r_ = []
    for l in out.split("\n"):
        t = l.strip()
        if t.startswith("0") and "TOTAL  " in t and "$" in t and "SUB" not in t and "PER" not in t: r_.append(score_baker.nums(t[1:]))
    return r_
ta, tz, tb = totals(a["out"]), totals(z["out"]), totals(R["baker_street_rect"]["out"])
crf_a, crf_z = cost_line(a["out"], "CAP. RECOVERY FACTOR"), cost_line(z["out"], "CAP. RECOVERY FACTOR")
per_a, per_z = cost_line(a["out"], "AMORTIZATION PERIOD"), cost_line(z["out"], "AMORTIZATION PERIOD")
check("K7", a["out"] == R["baker_street_rect"]["out"] and a["stats"]["differ"] == 2 and "= 25 YEARS" in per_a and "= 250 YEARS" in per_z
      and ta == tb and tz[0][0] == tb[0][0] and tz[0][1] < tb[0][1],
      f"the amortisation period of Baker Street punched one column to the left (columns 18-19 for 19-20): under the skip rule the report is the same bytes; "
      f"under the zero rule the card reads 250 years ({crf_z}; as punched {crf_a}) and the annual cost falls from {tb[0][1]:.0f} to {tz[0][1]:.0f} dollars")
RES["K7"].update(annual=[tb[0][1], tz[0][1]], crf=[crf_a, crf_z], log=[l for l in a["log"].split("\n") if l.startswith("DIFFER")])

# ------------------------------------------------------------------ K8 punches no field reads
kinds = {}
examples = []
for name, _, _ in DECKS:
    blk = R[name]["log"].split("UNREAD card ")[1:]
    for b in blk:
        head, cardl, readl = b.split("\n")[:3]
        fmt = head.split("format ")[1].strip()
        cardt = cardl.split("|")[1]
        kind = {"(10a4)": "title beyond column 40", "(20a4)": "block name beyond column 8", "(2a4)": "block name beyond column 8",
                "(4a4,4a4)": "storm card beyond column 32"}.get(fmt, "other")
        kinds[kind] = kinds.get(kind, 0) + 1
        if kind == "other" and (name, cardt) not in [(e[0], e[1]) for e in examples]: examples.append((name, cardt, fmt, readl.split("|")[1]))
other = sorted(set((c, f) for _, c, f, _ in examples))
dx = deck.replace("WATERSHED", "WATERSHEX").replace("ENDPROGRAM", "ENDPROGRZZ")
x = W.run(exe, dx)
def strip_names(s): return s.replace("WATERSHEX", "WATERSHED")
check("K8", len(other) == 2 and x["out"] == R["baker_street_rect"]["out"] and sum(kinds.values()) == sum(r["unread"] for r in rows),
      f"{sum(kinds.values())} cards carry punches no field reads: {kinds}; the two others are an Executive card typed one column long and a Kingman card with three numbers where two are read. "
      f"Baker Street with WATERSHEX and ENDPROGRZZ for the block names gives the same report: MAIN compares eight columns")
RES["K8"].update(kinds=kinds, other=[dict(deck=e[0], card=e[1], fmt=e[2], read=e[3]) for e in examples])

# ------------------------------------------------------------------ K9 TRCHEK and the time step
trf = (ROOT / "engine_all" / "fortran" / "TRCHEK.f").read_text()
blocks_with = sorted(p.stem for p in (ROOT / "engine_all" / "fortran").glob("*.f") if "/TBLK/" in p.read_text() and "BLOCK DATA" not in p.read_text())
ks = R["kingman_storage"]
msg = [l for l in ks["out"].split("\n") if "IS AN UNACCEPTABLE VALUE WITH HIGH RATE FILTERS" in l]
lv = [l for l in ks["out"].split("\n") if re.match(r"\s+4\s+43\s", l)]
check("K9", "/TBLK/" not in trf and "HRFD  = 10.0/DT" in trf and len(blocks_with) == 10 and len(msg) == 1 and "DT =      0.00 MIN." in msg[0] and len(lv) == 1
      and ks["why"] == "STOP 1000" and ks["stats"]["cards"] - ks["stats"]["cards_read"] == 16,
      f"TRCHEK has no COMMON /TBLK/ ({len(blocks_with)} Storage routines have it: {', '.join(blocks_with)}); the Kingman plant, high-rate filters at level 4, "
      f"is refused with '{' '.join(msg[0].split())[1:] if msg else ''}' and the run ends at {ks['why']} with {ks['stats']['cards'] - ks['stats']['cards_read']} cards unread")

# ------------------------------------------------------------------ K10 TRCHEK with the COMMON card
exe_c = W.build(["trchek_common"])
kc = W.run(exe_c, D / "kingman_storage.dat"); pc = save("kingman_storage_trchek_common.out", kc["out"])
dsg = score_v2b.score_design(score_v2b.design(str(pc)))
exe_all = W.build(["trchek_common", "sroute_dt", "plugs_dt"])
ka = W.run(exe_all, D / "kingman_storage.dat")
last = [l for l in kc["out"].split("\n") if "TERMINATE" in l]
nomsg = "UNACCEPTABLE VALUE WITH HIGH RATE" not in kc["out"]
bb = W.run(exe_c, D / "baker_street_rect.dat")
check("K10", nomsg and dsg["n"] == 55 and dsg["got"] == 55 and dsg["same"] == 53 and dsg["within1pct"] == 55 and ka["out"] == kc["out"]
      and bb["out"] == R["baker_street_rect"]["out"] and kc["why"] == "STOP 902",
      f"a changed copy of TRCHEK.c with the COMMON card: the check passes and the design summary prints {dsg['same']} of {dsg['n']} figures of Volume II Table 4-3 to the digit, "
      f"all {dsg['within1pct']} within 1 per cent (the archive's repaired build recorded 53 and 55); the two that differ {dsg.get('diff')}; "
      f"the run then ends at {kc['why']}, the basin over its curve, on a storm the 1971 run did not use; Baker Street, with no filters, is the same bytes")
RES["K10"].update(design=dsg, end=kc["why"], last=[" ".join(l.split()) for l in last][:2])

# ------------------------------------------------------------------ K11 a refused Storage run leaves its cards
b3 = R["baker_street_rect_3options"]
m3 = [l for l in b3["out"].split("\n") if "REQUIRES THAT ITREAT(3) BE SET TO 35" in l]
cn = [l for l in b3["out"].split("\n") if "CORRECT CNAME NOT FOUND" in l]
cards3 = (D / "baker_street_rect_3options.dat").read_text().split("\n")
nextcard = cards3[b3["stats"]["cards_read"] - 1]
runs3 = score_baker.parse(str(b3["path"]))
check("K11", len(m3) == 1 and len(cn) == 1 and b3["why"] == "STOP 1000" and b3["stats"]["cards"] - b3["stats"]["cards_read"] == 16 and len(runs3) == 2
      and score_baker.score(runs3)["same_as_printed"] == 88,
      f"Baker Street with the third option: options 1 and 2 print as before, TRCHEK refuses the third (TRCH 58), and MAIN reads the next card, '{nextcard.strip()}', "
      f"as a block name: {' '.join(cn[0].split())[1:] if cn else ''}, {b3['why']}, {b3['stats']['cards'] - b3['stats']['cards_read']} cards unread")

# ------------------------------------------------------------------ K12 finding 107 in a whole run
lcard = "    1   12   21   32   41   51   61   71"
assert deck.count(lcard) == 2
def level_run(new):
    r_ = W.run(exe, deck.replace(lcard, new, 1)); o = r_["out"].split("\n")
    i = [k for k, l in enumerate(o) if "CAPITAL   COSTS" in l][0]
    table = o[i:i + 12]
    eff_i = [k for k, l in enumerate(o) if "SUMMARY OF TREATMENT EFFECTIVENESS" in l][0]
    cost_i = [k for k, l in enumerate(o) if "SUMMARY OF TREATMENT COSTS" in l][0]
    return r_, table, totals(r_["out"]), o[eff_i:cost_i]
r0, t0, tot0, eff0 = level_run(lcard)
r53, t53, tot53, eff53 = level_run("    1   12   21   32   41   53   61   71")
rbl, tbl_, totbl, effbl = level_run("    1   12   21   32   41        61   71")
r29, t29, tot29, eff29 = level_run("    1   12   29   32   41   51   61   71")
r19, t19, tot19, eff19 = level_run("    1   19   21   32   41   51   61   71")
row5 = lambda t: [l for l in t if re.search(r"\s5\s+[\d*]", l[20:45])][0]
l5_0, l5_53 = row5(t0), row5(t53)
n53 = score_baker.nums(l5_53.split("  5  ")[1]) if "  5  " in l5_53 else score_baker.nums(l5_53)[1:]
stars19 = sum(l.count("*") for l in t19)
diff_lines = [(x_, y_) for x_, y_ in zip(eff0, eff53) if x_ != y_]
eff_same = len(eff0) == len(eff53) and len(diff_lines) == 1 and "NO EFFL. SCREENS" in diff_lines[0][0] and "NO OUTLET PUMPS" in diff_lines[0][1] \
    and diff_lines[0][0].split("=")[0] == diff_lines[0][1].split("=")[0]
NAMES21 = ["NO SEP. STORAGE", "STORAGE ROUTED", "NO BAR RACKS", "BAR RACKS", "NO INLET PUMPING", "INLET PUMPING", "BYPASS LEVEL 3", "DISS AIR FLOAT'N",
           "FINE SCR + D.A.F", "FINE SCREENS", "SEDIMENTATION", "BYPASS LEVEL 4", "MICROSTRAINERS", "HIGHRATE FILTERS", "NO EFFL. SCREENS",
           "EFFLUENT SCREENS", "NO OUTLET PUMPS", "OUTLET PUMPING", "NO CONTACT TANK", "CONTACT TANK", "STORAGE"]
blank5 = row5(tbl_)
blank_label = blank5[8:25].strip()
blank_off_table = not any(blank_label == n_ for n_ in NAMES21)
l1_19 = [l for l in t19 if re.search(r"\s1\s*\*", l[20:45])]
check("K12", r53["why"] == "STOP" and r53["stats"]["cards_read"] == 173 and "NO EFFL. SCREENS" in l5_0 and "NO OUTLET PUMPS" in l5_53 and n53[0] == 91206.0
      and tot53[0][0] == 1790633.0 and tot0[0][0] == 1698134.0 and totbl == tot53 and tot29[0][0] == 1890358.0 and stars19 > 20 and eff_same
      and blank_off_table and len(l1_19) == 1 and "SEDIMENTATION" in l1_19[0],
      f"Baker Street with 53 for the level 5 code (its list is 51 and 52): the run goes to the end with no message; the effectiveness summary is the one with 51 but for one label; "
      f"the cost table prices level 5 at {n53[0]:.0f} dollars under the label NO OUTLET PUMPS, the first label of level 6; capital {tot0[0][0]:.0f} becomes {tot53[0][0]:.0f} dollars. "
      f"A blank code gives the same total under a label from outside the table of 21; 29 at level 2 gives {tot29[0][0]:.0f}; 19 at level 1 is labelled SEDIMENTATION, a level 3 process, and its capital cost prints as asterisks")
RES["K12"].update(level5=[" ".join(l5_0.split()), " ".join(l5_53.split())], totals=dict(base=tot0[0], c53=tot53[0], blank=totbl[0], c29=tot29[0]),
                  level1_19=[" ".join(l.split()) for l in l1_19][:1], blank_label_printable="".join(ch if 32 <= ord(ch) < 127 else "?" for ch in blank_label),
                  level5_53_row=n53)

(HERE / "whole_check_results.json").write_text(json.dumps(RES, indent=1, default=str))
print("whole_check: " + ("all pass" if ok_all else "FAILURES"))
sys.exit(0 if ok_all else 1)
