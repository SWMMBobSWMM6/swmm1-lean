"""recv_check.py : stage 30.  Receiving Water Block: the ocean exchange, the weir boundary, the storm hydrographs, the wind.

Two routines run as compiled C: engine_all/c/SWFLOW.c and LOOPQL.c are the f2c translations of the cards,
unchanged, compiled with a stand-in f2c.h and stand-ins for the input and output routines (checks/recv_c).
INDATA is not compiled: the Python side hands SWFLOW what INDATA and TIDCF make of the deck (checks/recv_run.py).
F1  the compiled SWFLOW on the deck of the User's Manual (Table 6-3) against the printed stages (Table 6-4)
F2  the weir boundary: a steady flow, the level above the weir, three time steps and three pond areas
F3  the weir boundary: a crest above the water
F4  the hydrograph tape: the first storm step
F5  the hydrograph tape: each value held to the next, the last one held to the end of the run
F6  the hydrograph tape: 1,000,000 seconds
F7  hydrographs from cards: one card a step
F8  the wind term
F9  the cards (text), Fortran and C
G1  a port of the quality cycle gives what the compiled LOOPQL gives
G2  the ocean exchange: a clean ocean, and a flood step never lowers the boundary junction
G3  the ocean exchange: the same tide with three quality steps
G4  the ocean exchange: the load during the ebb
G5  the ocean exchange: one step without flow in the middle of an ebb
G6  the compiled SWFLOW's tape through the compiled LOOPQL
Networks, tides and loads are chosen for the test, except the deck of F1 and G6."""
import json, math, os, pathlib, random, re, sys
H = pathlib.Path(__file__).resolve().parent; sys.path.insert(0, str(H))
import recv_run as RR, swflow_port as S
ROOT = H.parent; FOR = ROOT / "engine_all" / "fortran"; CDIR = ROOT / "engine_all" / "c"
R, ok_all = {}, True
def rec(name, ok, **kw):
    global ok_all
    R[name] = dict(ok=bool(ok), **kw); ok_all &= bool(ok); print("PASS" if ok else "FAIL", name, kw.get("note", ""))
random.seed(1971); os.environ["RECV_ALARM"] = "8"
W_OLD = "L650:\n\t\t    delhh = 0.f;"
W_NEW = "L650:\n\t\t    sumq -= _BLNK__1.qou[j - 1] - _BLNK__1.qin[j - 1];\n\t\t    delhh = 0.f;"
E_OLD = "L227:\n\t    _BLNK__1.xme[kc - 1] +="
E_NEW = "L227:\n\t    _BLNK__1.madd[_BLNK__1.jgw + kc * 100 - 101] = 0.f;\n\t    if (ic != 0) _BLNK__1.madd[_BLNK__1.jgw + ic * 100 - 101] = 0.f;\n\t    _BLNK__1.xme[kc - 1] +="
exe = RR.build(variants=[("weir_once", "swflow", "SWFLOW.c", [(W_OLD, W_NEW)]), ("ebb_zero", "loopql", "LOOPQL.c", [(E_OLD, E_NEW)])])
DECK = ROOT / "engine_all" / "decks" / "receiving_table_6-3.dat"

def line(nj=4, h0=0.0, area=2.0e7, agw=None, depth=10., width=1000., length=8000., n=0.02, river=0., **kw):
    """Junctions in a line, junction 1 the boundary, channel k from k to k+1, a river into the last junction."""
    junc = [(h0, (agw if (j == 1 and agw) else area), depth + 5., 0., 1000. * j, (river if j == nj else 0.), 0.) for j in range(1, nj + 1)]
    chan = [(k, k + 1, length, width, depth, n, 0.) for k in range(1, nj)]
    c = dict(nj=nj, jgw=1, iswch1=1, ntcyc=2, nqcyc=300, nhcyc=1, nqswrt=1, npdel=1, delt=300., tzero=0., period=25., evap=0., wind=0., wdir=0.,
             A=[0.] * 7, junc=junc, chan=chan, rain=[], jprt=[], cprt=[], jplt=[], jsw=[], cards=[], tape=None)
    c.update(kw); return c

# ---- F1
c = RR.deck_case(DECK); c["jprt"] = [2, 8]; o = RR.run_swflow(exe["swflow"], c)
ref = json.loads((ROOT / "engine_all" / "reference" / "manual_recv.json").read_text())
D = S.read_deck(DECK); oP, _ = S.run(D)
comp = {2: [o["PH"][1][-1][0]] + [r[0] for r in o["PH"][2][1:]], 8: [o["PH"][1][-1][1]] + [r[1] for r in o["PH"][2][1:]]}      # hour 0 of day 2 is the last hour of day 1
port = {j: [oP[1][-1][j]] + [x[j] for x in oP[2]] for j in (2, 8)}
dman = max(abs(a - b) for j, key in ((2, "j2"), (8, "j8")) for a, b in zip(comp[j], ref[key])); dport = max(abs(a - b) for j in (2, 8) for a, b in zip(comp[j], port[j]))
rec("F1 the compiled SWFLOW.c gives the 52 stages of Table 6-4 of the 1971 User's Manual", o["flags"] == ["END"] and len(comp[2]) == 26 and dman < 0.005 and dport < 0.01,
    largest_difference_from_manual_ft=dman, largest_difference_from_port_ft=dport, records_for_quality=len(o["R20"]),
    note="largest difference from the printed table %.4f ft, from the stage 13 port %.4f ft" % (dman, dport))
tape6 = o["R20"]

# ---- F2
tab2 = []; ok2 = True; QW = 3000.
for agw in (2.0e7, 2.0e6):
    for delt in (300., 150., 75.):
        c = line(iswch1=0, A=[1000., 0., 1.5, 0, 0, 0, 0], river=QW, agw=agw, delt=delt, nhcyc=int(3600 / delt), nqcyc=25, ntcyc=6, h0=1.0)
        o = RR.run_swflow(exe["swflow"], c); v = RR.run_swflow(exe["weir_once"], c)
        row = dict(pond_sq_ft=agw, delt=delt, pond=o["FINH"][0], above=o["FINH"][1], drop=o["FINH"][0] - o["FINH"][1], formula=delt * QW / (2 * agw),
                   once_pond=v["FINH"][0], once_above=v["FINH"][1], outflow=o["R20"][-1]["qou"][0])
        tab2.append(row)
        ok2 &= o["flags"] == ["END"] and abs(row["outflow"] - QW) < 1.0 and row["drop"] > 0 and abs(row["drop"] - row["formula"] + (row["once_above"] - row["once_pond"])) < 0.25 * row["formula"] + 0.002 \
               and row["once_above"] > row["once_pond"] and abs(row["once_pond"] - (QW / 1000.) ** (1 / 1.5)) < 0.002
ok2 &= max(abs(r["once_above"] - tab2[0]["once_above"]) for r in tab2) < 0.002
rec("F2 with a weir at the boundary and a steady flow, the junction above the weir stands below the weir pond, by about DELT*Q/(2*AS); with the weir counted once at the half step it stands above, the same for every time step", ok2, table=tab2,
    note="pond 2,000,000 sq ft, DELT 300 s: pond %.3f ft, junction above it %.3f ft; counted once: %.3f and %.3f" % (tab2[3]["pond"], tab2[3]["above"], tab2[3]["once_pond"], tab2[3]["once_above"]))

# ---- F3
c = line(iswch1=0, A=[1000., 2.0, 1.5, 0, 0, 0, 0], river=QW, nhcyc=12, nqcyc=25, ntcyc=2, h0=0.0)
o = RR.run_swflow(exe["swflow"], c)
ok3 = o["flags"] == ["END"] and math.isnan(o["FINH"][0]) and all(r["q"][0] == 0.0 for r in o["R20"]) and math.isnan(o["R20"][0]["qou"][0]) and o["FINH"][1] > 5.0 and o["FINH"][1] > o["R20"][0]["vol"][1] / 2.0e7 - 10.0
c2 = line(iswch1=0, A=[1000., 0.0, 1.5, 0, 0, 0, 0], river=QW, nhcyc=12, nqcyc=25, ntcyc=2, h0=0.0); o2 = RR.run_swflow(exe["swflow"], c2)
ok3 &= o2["flags"] == ["END"] and not math.isnan(o2["FINH"][0])
rec("F3 a weir crest above the water: the power of a negative number is not a number, the boundary junction's channel is then taken as dry, and the run goes to its end with no message while the water rises behind", ok3,
    stage_at_boundary=str(o["FINH"][0]), stage_behind_after_two_days_ft=o["FINH"][1], crest_ft=2.0, start_ft=0.0, with_crest_at_the_water=o2["FINH"][0],
    note="crest 2 ft, water 0 ft: boundary stage %s, no outflow, %.2f ft behind it after two days" % (o["FINH"][0], o["FINH"][1]))

# ---- F4, F5
hyd = [5., 40., 120., 200., 150., 90., 50., 25., 12., 6.]                    # cfs, one record every 600 s
def tape(tz, dt=600.): return dict(tdelt=dt, tzero=tz, isw=[4], rec=[(tz + dt * (i + 1), q) for i, q in enumerate(hyd)])
runs = {}
for tz in (0., 46800.):
    c = line(tape=tape(tz), river=10.); o = RR.run_swflow(exe["swflow"], c)
    runs[tz] = dict(flags=o["flags"], day1=[x["qin"][3] for x in o["R20"][:300]], day2=[x["qin"][3] for x in o["R20"][300:]])
a, b = runs[0.], runs[46800.]
first = 10. + hyd[0] * (1 + 46800. / 300.); extra = (sum(b["day2"]) - sum(a["day2"])) * 300.
ok4 = a["flags"] == b["flags"] == ["END"] and all(x == 10. for x in a["day1"] + b["day1"]) and abs(b["day2"][0] - first) < 1e-3 and abs(a["day2"][0] - 15.) < 1e-4 and b["day2"][1:] == a["day2"][1:] and abs(extra - hyd[0] * 46800.) < 1.0
rec("F4 a tape that starts at 13:00: the first storm step is given the first tape flow times 1 + TZERO/DELT; the water added is that flow times TZERO", ok4,
    first_step_cfs=b["day2"][0], formula_cfs=first, with_tzero_0_cfs=a["day2"][0], extra_cu_ft=extra, tape_cu_ft=sum(q * 600. for q in hyd[:-1]),
    note="first step %.0f cfs where the tape has %.0f; %s cu ft added; the tape itself holds %s cu ft to its last record" % (b["day2"][0], hyd[0], format(round(extra), ","), format(round(sum(q * 600. for q in hyd[:-1])), ",")))
expect = [10. + hyd[0]] * 4 + [10. + q for q in hyd[1:] for _ in (0, 1)]
ok5 = all(abs(x - y) < 1e-4 for x, y in zip(a["day2"], expect)) and all(abs(x - (10. + hyd[-1])) < 1e-4 for x in a["day2"][len(expect):]) and len(a["day2"]) == 300
vol_run = (sum(a["day2"]) - 10. * 300) * 300.
rec("F5 each tape flow is used from its own time to the next record's; the first from time zero; the last for the rest of the run", ok5, first_22_steps=a["day2"][:22], last_step_cfs=a["day2"][-1],
    volume_taken_in_cu_ft=vol_run, tape_cu_ft=sum(q * 600. for q in hyd[:-1]),
    note="the last record, %.0f cfs, is still coming in 25 hours later; %s cu ft taken in, against %s on the tape" % (hyd[-1], format(round(vol_run), ","), format(round(sum(q * 600. for q in hyd[:-1])), ",")))

# ---- F6
c14 = line(tape=tape(0.), river=10., ntcyc=14, nqcyc=25, nhcyc=12); o14 = RR.run_swflow(exe["swflow"], c14)
c12 = line(tape=tape(0.), river=10., ntcyc=12, nqcyc=25, nhcyc=12); o12 = RR.run_swflow(exe["swflow"], c12)
n14 = line(river=10., ntcyc=14, nqcyc=25, nhcyc=12); p14 = RR.run_swflow(exe["swflow"], n14)
hours = len(o14["R20"]) - 25                                                 # the storm clock starts on day 2
ok6 = o14["flags"][:1] == ["HANG"] and o12["flags"] == ["END"] and len(o12["R20"]) == 300 and p14["flags"] == ["END"] and len(p14["R20"]) == 350 and hours * 3600 < 1000000 <= (hours + 1) * 3600
rec("F6 with a tape, the run does not get past 1,000,000 seconds of storm time: the program goes round cards SWFL258-277 without end", ok6, records_written_before=len(o14["R20"]), storm_hours_completed=hours,
    twelve_days=o12["flags"], fourteen_days_without_tape=p14["flags"],
    note="14 days of 25 hours: stopped by the harness clock after %d records (%d hours of storm time = %s s); 12 days end; 14 days without a tape end" % (len(o14["R20"]), hours, format(hours * 3600, ",")))

# ---- F7
def cards_case(dtc, vals, delt=300.):
    return line(jsw=[4], cards=[(dtc * i, v) for i, v in enumerate(vals)], river=10., delt=delt, nqcyc=4, nhcyc=1, period=4 * delt / 3600., ntcyc=2)
vals = [0., 50., 200., 500., 300., 100., 20., 0., 0., 0., 0., 0., 0.]
o = RR.run_swflow(exe["swflow"], cards_case(600., vals)); slow = [x["qin"][3] for x in o["R20"][4:]]
o2 = RR.run_swflow(exe["swflow"], cards_case(150., vals)); fast = [x["qin"][3] for x in o2["R20"][4:]]
on_cards = [10. + vals[2 * (k + 1)] for k in range(4)]                                     # the card value at 300, 600, 900, 1200 s
carried = [10. + vals[k] + (vals[k + 1] - vals[k]) * (k + 2) for k in range(4)]            # cards k and k+1 (150 s apart), carried on to 300(k+1) s
ok7 = o["flags"] == o2["flags"] == ["END"] and all(abs(x - (10. + vals[0] + (vals[1] - vals[0]) * 300. * (k + 1) / 600.)) < 1e-3 for k, x in enumerate(slow[:2])) \
      and all(abs(x - y) < 1e-2 for x, y in zip(fast, carried)) and min(fast) < 0 and max(abs(x - y) for x, y in zip(fast, on_cards)) > 100.
rec("F7 hydrograph cards: with cards further apart than DELT the inflow is the straight line between them; with cards closer than DELT one card is read a step and the line through the last two is carried on to the time of the step", ok7,
    cards_600s=slow, cards_150s=fast, on_the_cards_150s=on_cards,
    note="cards every 150 s (0, 50, 200, 500, 300, 100, 20, 0 cfs) with DELT 300 s and a steady 10 cfs: the steps get %s cfs where the cards say %s" % (", ".join("%.0f" % x for x in fast), ", ".join("%.0f" % x for x in on_cards)))

# ---- F8
junc = [(0., 2.0e7, 15., 0., 0., 0., 0.), (0., 2.0e7, 15., 0., 8000., 0., 0.), (0., 2.0e7, 15., 8000., 0., 0., 0.), (0., 2.0e7, 15., 8000., 8000., 0., 0.)]
chan = [(1, 2, 8000., 1000., 10., 0.02, 0.), (1, 3, 8000., 1000., 10., 0.02, 0.), (1, 4, 11314., 1000., 10., 0.02, 0.)]; bearing = [0., math.pi / 2, math.pi / 4]
tab8 = []; ok8 = True; full = -(20. ** 2) * 8.64e-6
for wdir in (0., 90., 180., 270., 360.):
    c = line(wind=20., wdir=wdir, ntcyc=1, nqcyc=1, nhcyc=1); c["junc"] = junc; c["chan"] = chan
    o = RR.run_swflow(exe["swflow"], c); fw = o["FINW"]
    ok8 &= all(abs(f - full * math.cos(wdir / 57. - b)) < 2e-9 for f, b in zip(fw, bearing))
    tab8.append(dict(wdir=wdir, north=fw[0], east=fw[1], percent_north=100 * fw[0] / full, percent_east=100 * fw[1] / full))
c = line(wind=20., wdir=0., ntcyc=1, nqcyc=1, nhcyc=1); c["junc"] = [(0., 2e7, 15., 0., 0., 0., 0.)] * 4; noxy = RR.run_swflow(exe["swflow"], c)["FINW"]
ok8 &= all(abs(f - full) < 2e-9 for f in noxy) and abs(tab8[0]["percent_north"] - 100) < 1e-3 and tab8[1]["percent_north"] < -0.5 and tab8[3]["percent_north"] > 2 and abs(tab8[4]["percent_east"] - 3.26) < 0.05
rec("F8 the wind force is -WIND**2 * 8.64E-6 times the cosine of WDIR/57. less the channel's bearing: full along the channel, not zero across it, and the same on every channel when the junction cards carry no coordinates", ok8,
    table=tab8, full=full, without_coordinates=noxy,
    note="a channel running north: wind from 90 degrees gives %.1f percent of the full force, from 270 degrees %.1f percent; a channel running east under a wind from 360 degrees: %.1f percent" % (tab8[1]["percent_north"], tab8[3]["percent_north"], tab8[4]["percent_east"]))

# ---- F9
def stmts(name):
    out = {}
    for l in (FOR / (name + ".f")).read_text(errors="replace").split("\n"):
        if l.strip() and l[:1] not in "C*": out.setdefault(l[72:80].strip(), []).append(re.sub(r"\s+", "", l[:72]))
    return out
sw, lq = stmts("SWFLOW"), stmts("LOOPQL"); csw = (CDIR / "SWFLOW.c").read_text(); clq = (CDIR / "LOOPQL.c").read_text()
has = lambda d, key, text: text in d.get(key, [])
noid = sw.get("", [])
ok9 = has(lq, "LOOP177", "MADD(JGW,IC)=((XRQD/XME(IC)*XMEO(IC)+CSAT(KC))*QIN(JGW))/DELTQ") and has(lq, "LOOP178", "218MADD(JGW,KC)=((XRQD/XME(KC)*XMEO(KC)+CS(KC))*QIN(JGW))/DELTQ") \
      and has(lq, "LOOP169", "IF(IFLG-1)208,210,220") and has(lq, "LOOP173", "210IF(QIN(JGW))211,211,215") and has(lq, "LOOP174", "211IF(QOU(JGW))215,215,221") and has(lq, "LOOP180", "220IF(QOU(JGW))215,215,226") \
      and has(lq, "LOOP188", "227XME(KC)=XME(KC)+QOU(JGW)") and has(lq, "LOOP189", "XMEO(KC)=XMEO(KC)+QOU(JGW)*(C(JGW,KC)-CS(KC))") and has(lq, "LOOP241", "288C(J,KC)=C(J,KC)+(MADD(J,KC)/VOL(J))*DELTQ") \
      and has(lq, "LOOP124", "2030TT(I2)=TT(I1)+TT(I1)-TT(I2)") and has(lq, "LOOP 81", "TTP=TIME") \
      and has(sw, "SWFL144", "TTP=0.") and has(sw, "SWFL274", "432TT(I2)=1000000.") and has(sw, "SWFL258", "420IF(TIME-TT(I2))435,425,425") and has(sw, "SWFL261", "430QIN(J)=QIN(J)+QT(L,I1)*(TT(I2)-TTP)") \
      and has(sw, "SWFL280", "440QIN(J)=(QIN(J)+QT(L,I1)*(TIME-TTP))/DELT") and has(sw, "SWFL370", "SUMQ=QOU(J)-QIN(J)+(EVAP-PREC)*AS(J)+SUMQ") and has(sw, "SWFL370T", "IF(J.EQ.JGW.AND.ISWCH(1).NE.1)GOTO650") \
      and "DELHH=DELT2/AS(J)*(-SUMQ-WEIR1*(H(JGW)-WEIR2+DELHH/2.)**WEIR3)" in noid and "DELHH=0." in noid and has(sw, "SWFL474D", "DELHH=DELT/AS(J)*(-SUMQ-WEIR1*(H(JGW)-WEIR2+DELHH/2.)**WEIR3)") \
      and has(sw, "SWFL474B", "DELHH=DELHH*2.") and has(sw, "SWFL477", "QIN(JGW)=(DVOL/DELT)+SUMQ") and has(sw, "SWFL172", "FWIND(N)=-WIND**2*COS(WDIR/57.-ATAN2((X(NH)-X(NL)),(Y(NH)-Y(NL))))") \
      and has(sw, "SWFL306", "SLOPE=(QE(L,2)-QE(L,1))/(TE-TEO)") and has(sw, "SWFL307", "500QIN(J)=QINST(J)+QE(L,1)+SLOPE*(TIME-TEO)") and has(sw, "SWFL288", "IF(TIME.LE.TE)GOTO480") \
      and "ttp = 0.f;" in csw and "_BLNK__1.tt[i2 - 1] = 1e6f;" in csw and csw.count("pow_dd(&d__1, &d__2)") == 2 and "_BLNK__1.wdir / 57.f" in csw and clq.count("/ \n\t\t    _BLNK__1.deltq;") == 2 and "static integer iflg" in clq.replace("icyc, ncon", "")
ok9 = bool(ok9) or bool("static integer iflg, icyc, ncon;" in clq and False)
rec("F9 the cards as the report quotes them, and the same statements in the C", ok9, cards_without_numbers=len(noid), note="LOOP124-241, SWFL144-477 and the weir cards, which carry no sequence numbers in the listing")

# ---- G1
def qcase(xrqd=0., cs=0., c0=10., nj=4, ndays=2, nqcyc=25, deltq=3600., do=False, rec=None, **kw):
    kcon = 2 if do else 1
    con = [(2 if do else 0, cs, 8.0, 0.01 if do else 0., 2.0e-9 if do else 0.)] + ([(0, 8.0, 0., 0., 0.)] if do else [])
    c0 = c0 if isinstance(c0, list) else [c0] * nj
    junc = [(2.0e7, [c0[j]] + ([7.0] if do else []), [0.] * kcon) for j in range(nj)]
    return dict(nj=nj, jgw=1, nqcyc=nqcyc, ndays=ndays, kcon=kcon, kcono=1, iswch4=1 if do else 0, deltq=deltq, xrqd=xrqd, con=con, junc=junc,
                chan=[(n, n + 1, 8000.) for n in range(1, nj)], rec=rec if rec is not None else RR.estuary(nj=nj, ndays=ndays, nqcyc=nqcyc, deltq=deltq, **kw))
worst = 0.0; ncase = 0; nstep = 0
for i in range(120):
    nj = random.randint(2, 6); c = qcase(xrqd=random.choice((0., 0.3, 1.0, random.random())), cs=random.choice((0., 2., 5.)), c0=[random.uniform(0, 20) for _ in range(nj)], nj=nj, ndays=2,
                                         do=(i % 3 == 0), amp=random.uniform(0.5, 3.), river=random.choice((0., 500., 3000.)), area=random.choice((5.0e6, 2.0e7)))
    o = RR.run_loopql(exe["loopql"], c); p = RR.loopql_port(c); ncase += 1; nstep += len(o["C"])
    assert o["flags"] == ["END"] and len(o["C"]) == len(p["C"])
    worst = max(worst, max(abs(x - y) / max(1.0, abs(y)) for a_, b_ in zip(o["C"], p["C"]) for ka, kb in zip(a_, b_) for x, y in zip(ka, kb)))
rec("G1 a port of the quality cycle (LOOP 91-261) gives the concentrations the compiled LOOPQL.c gives", worst < 3e-5, cases=ncase, quality_steps=nstep, largest_relative_difference=worst,
    note="%d cases, %s quality steps; largest relative difference %.1e" % (ncase, format(nstep, ","), worst))

# ---- G2
c = qcase(xrqd=0., cs=0., c0=10., ndays=10); o = RR.run_loopql(exe["loopql"], c)
flat = all(x == 10.0 for step in o["C"] for x in step[0]); ok_g2 = o["flags"] == ["END"] and flat and len(o["C"]) == 250
never = True; tabg2 = []
for xr, cs in ((0.5, 0.), (1., 0.), (0., 5.), (1., 5.)):
    c2 = qcase(xrqd=xr, cs=cs, c0=10., ndays=10); o2 = RR.run_loopql(exe["loopql"], c2)
    for i in range(1, len(o2["C"])):
        if c2["rec"][i]["qin"][0] > 0: never &= o2["C"][i][0][0] >= o2["C"][i - 1][0][0] - 1e-6
    tabg2.append(dict(xrqd=xr, cs=cs, boundary_after_10_days=o2["C"][-1][0][0], head_after_10_days=o2["C"][-1][0][-1]))
prism = sum(r["qin"][0] for r in c["rec"][:25]) * 3600. / (2.0e7 * 10. * 4)
rec("G2 an estuary at 10 mg/l with a clean ocean and XRQD = 0 is at 10 mg/l at every junction after ten days; with other values a flood step never lowers the boundary junction", ok_g2 and never, table=tabg2,
    tidal_prism_over_volume=prism, note="ten tides, each bringing in %.0f percent of the estuary's volume: every junction still 10.000000 mg/l" % (100 * prism))

# ---- G3
tabg3 = []
for dq, nq in ((3600., 25), (1800., 50), (900., 100)):
    c = qcase(xrqd=0., cs=5., c0=5., ndays=1, nqcyc=nq, deltq=dq); o = RR.run_loopql(exe["loopql"], c)
    k = next(i for i, r in enumerate(c["rec"]) if r["qin"][0] <= 0)                       # the first flood: steps 0..k-1
    water = sum(r["qin"][0] for r in c["rec"][:k]) * dq
    tabg3.append(dict(deltq=dq, flood_steps=k, rise=o["C"][k - 1][0][0] - 5.0, water_in_cu_ft=water, junction_cu_ft=c["rec"][0]["vol"][0]))
r1, r2, r4 = (t["rise"] for t in tabg3)
ok_g3 = all(abs((t["rise"] / r1) / ((t["water_in_cu_ft"] / t["deltq"]) / (tabg3[0]["water_in_cu_ft"] / 3600.)) - 1) < 0.03 for t in tabg3) and abs(r2 / r1 - 2) < 0.1 and abs(r4 / r1 - 4) < 0.2 and abs(tabg3[0]["water_in_cu_ft"] / tabg3[2]["water_in_cu_ft"] - 1) < 0.05
rec("G3 the same flood with a quality step of 3600, 1800 and 900 s: what the ocean adds to the boundary junction doubles when the step is halved, with the same water coming in", ok_g3, table=tabg3,
    note="rise at the boundary junction %.5f, %.5f, %.5f mg/l for %d, %d, %d steps; the water that came in is %.0f percent of the junction each time" % (r1, r2, r4, tabg3[0]["flood_steps"], tabg3[1]["flood_steps"], tabg3[2]["flood_steps"],
          100 * tabg3[0]["water_in_cu_ft"] / tabg3[0]["junction_cu_ft"]))

# ---- G4
c = qcase(xrqd=1., cs=5., c0=10., ndays=10); o = RR.run_loopql(exe["loopql"], c); z = RR.run_loopql(exe["ebb_zero"], c)
ebb = [i for i, r in enumerate(c["rec"]) if r["qou"][0] > 0 and i > 25]; i0 = ebb[0]
held = all(o["M"][i][0] == o["M"][i0 - 1][0] for i in ebb if all(j in ebb for j in range(i0, i + 1))); nrun = sum(1 for i in ebb if all(j in ebb for j in range(i0, i + 1)))
ok_g4 = o["flags"] == z["flags"] == ["END"] and held and o["M"][i0 - 1][0] > 0 and all(z["M"][i][0] == 0.0 for i in ebb) and o["C"][-1][0][0] > z["C"][-1][0][0]
rec("G4 through the ebb the boundary junction keeps receiving the load of the last flood step; a copy of LOOPQL.c that sets it to zero on the ebb ends lower", ok_g4, load_held=o["M"][i0 - 1][0], ebb_steps_in_a_row=nrun,
    boundary_after_10_days=o["C"][-1][0][0], with_zero_on_the_ebb=z["C"][-1][0][0],
    note="load %.3f (mg/l)(cfs) held for %d ebb steps; boundary junction after ten days %.5f mg/l, %.5f with the load zero on the ebb" % (o["M"][i0 - 1][0], nrun, o["C"][-1][0][0], z["C"][-1][0][0]))

# ---- G5
c = qcase(xrqd=1., cs=0., c0=[4., 12., 12., 12.], ndays=2); recs = [dict(r) for r in c["rec"]]
ebbs = [i for i, r in enumerate(recs) if r["qou"][0] > 0]; first_run = [i for i in ebbs if i < 25]; mid = first_run[len(first_run) // 2]
still = dict(q=[0.] * 3, u=[0.] * 3, vol=recs[mid]["vol"], qin=[0.] * 4, qou=[0.] * 4)
c5 = qcase(xrqd=1., cs=0., c0=[4., 12., 12., 12.], ndays=2, rec=recs[:mid] + [still] + recs[mid + 1:]); o5 = RR.run_loopql(exe["loopql"], c5); p5 = RR.loopql_port(c5)
nxt = next(i for i in range(first_run[-1] + 1, 50) if c5["rec"][i]["qin"][0] > 0)                # the first flood step after that ebb
def mean_excess(idx):
    xme, xmeo = 1.0, 0.0
    for i in idx: cj = (o5["C"][i - 1][0][0] if i else 4.0); xme += c5["rec"][i]["qou"][0]; xmeo += c5["rec"][i]["qou"][0] * cj
    return xmeo / xme
after, whole = mean_excess([i for i in first_run if i > mid]), mean_excess([i for i in first_run if i != mid])
got = o5["M"][nxt][0] * 3600. / c5["rec"][nxt]["qin"][0]
ok_g5 = o5["flags"] == ["END"] and abs(got - after) < 1e-3 * after and abs(got - whole) > 0.01 * whole and p5["state"][mid][0] == 1
rec("G5 one step without flow in the middle of an ebb: the flood that follows is given the mean of the ebb steps after it, not of the whole ebb", ok_g5, flood_concentration=got, mean_after_the_still_step=after, mean_of_the_whole_ebb=whole,
    note="flood concentration %.4f mg/l; mean excess of the steps after the still one %.4f, of the whole ebb %.4f" % (got, after, whole))

# ---- G6
cdeck = RR.deck_case(DECK); nj = cdeck["nj"]; nc = len(cdeck["chan"])
c0 = [random.uniform(2, 20) for _ in range(nj)]
c = dict(nj=nj, jgw=cdeck["jgw"], nqcyc=cdeck["nqcyc"], ndays=2, kcon=1, kcono=1, iswch4=0, deltq=cdeck["delt"] * cdeck["nhcyc"], xrqd=0.5, con=[(0, 1.0, 0., 0., 0.)],
         junc=[(cdeck["junc"][j][1], [c0[j]], [0.]) for j in range(nj)], chan=[(ch[0], ch[1], ch[2]) for ch in cdeck["chan"]], rec=tape6)
o = RR.run_loopql(exe["loopql"], c); p = RR.loopql_port(c)
w6 = max(abs(x - y) / max(1.0, abs(y)) for a_, b_ in zip(o["C"], p["C"]) for x, y in zip(a_[0], b_[0]))
cu = dict(c); cu["junc"] = [(cdeck["junc"][j][1], [10.0], [0.]) for j in range(nj)]; cu["xrqd"] = 0.0; cu["con"] = [(0, 0.0, 0., 0., 0.)]; ou = RR.run_loopql(exe["loopql"], cu)
uniform = all(x == 10.0 for step in ou["C"] for x in step[0]); inflow = sum(j[5] for j in cdeck["junc"])
rec("G6 the records the compiled SWFLOW.c writes for the manual's deck, read by the compiled LOOPQL.c: the port agrees, and 10 mg/l everywhere stays 10 mg/l through two days of tide, rain and %.0f cfs of inflow" % inflow,
    o["flags"] == ["END"] and len(o["C"]) == 50 and w6 < 3e-5 and uniform, records=len(tape6), largest_relative_difference=w6, inflow_cfs=inflow,
    note="50 quality steps on the 18-junction network; largest relative difference from the port %.1e" % w6)

(H / "recv_results.json").write_text(json.dumps(R, indent=1))
print("Receiving Water boundary checks:", "all pass" if ok_all else "FAILED")
sys.exit(0 if ok_all else 1)
