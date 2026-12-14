"""trcost_port.py : a port of subroutine TRCOST (TRCO 41-441), card for card, in double precision.
Written for checks/trcost_check.py (stage 31).  A level code outside its list goes on to the statement after
the computed GO TO, as the C translation does.  Returns None where the cards STOP."""
import math

FIELDS = ("ratepc nyrs modyr sitef ienr ucland ucpowr uccl2 ucpoly ucalum itreat istor icl2 qmod qdesyn head1 head2 nscrn scrcap tsurfa ovrsed "
          "volcon stormx cpcuyd aplan triba wtrmt1 wtrmt5 waint3 waint4 cl2ut3 cl2ut7 chemut3 chemut4 alumut").split()
BASE = dict(ratepc=7., nyrs=25, modyr=1975, sitef=1., ienr=[1385, 1500, 1600, 1700, 1800, 1900, 2000, 2100, 2200, 2300, 2400], ucland=0., ucpowr=0., uccl2=0., ucpoly=0., ucalum=0.,
            itreat=[11, 21, 31, 41, 51, 61, 71], istor=1, icl2=0, qmod=50., qdesyn=77.35, head1=30., head2=20., nscrn=2, scrcap=38.7, tsurfa=20000., ovrsed=1000.,
            volcon=69615., stormx=0., cpcuyd=0., aplan=0., triba=500., wtrmt1=100000., wtrmt5=20000., waint3=45., waint4=44., cl2ut3=300., cl2ut7=500., chemut3=2000., chemut4=1500., alumut=50000.)

def case(**kw):
    c = dict(BASE); c["ienr"] = list(BASE["ienr"]); c["itreat"] = list(BASE["itreat"]); c.update(kw); return c

def text(c):
    return "%r %d %d %r\n%s\n%r %r %r %r %r\n%s %d %d\n%s\n%s\n" % (
        c["ratepc"], c["nyrs"], c["modyr"], c["sitef"], " ".join(map(str, c["ienr"])), c["ucland"], c["ucpowr"], c["uccl2"], c["ucpoly"], c["ucalum"],
        " ".join(map(str, c["itreat"])), c["istor"], c["icl2"],
        " ".join(repr(float(c[k])) if k != "nscrn" else str(c[k]) for k in "qmod qdesyn head1 head2 nscrn scrcap tsurfa ovrsed volcon stormx cpcuyd aplan triba wtrmt1 wtrmt5".split()),
        " ".join(repr(float(c[k])) for k in "waint3 waint4 cl2ut3 cl2ut7 chemut3 chemut4 alumut".split()))

def trcost(c):
    ratepc, nyrs, modyr, sitef = c["ratepc"], c["nyrs"], c["modyr"], c["sitef"]
    if modyr < 1970 or modyr > 1980: return None                                               # TRCO 43-44
    if ratepc == 0.0: ratepc = 7.00
    if nyrs == 0: nyrs = 25
    if sitef == 0.0: sitef = 1.00
    crc = (1.0 + 0.01 * ratepc) ** nyrs; crf = 0.01 * ratepc * crc / (crc - 1.0); kenr = modyr - 1969
    enr = [0.] + [float(v) for v in c["ienr"]]; E = enr[kenr]
    ucland = c["ucland"] or 20000.0; ucpowr = c["ucpowr"] or 0.02; uccl2 = c["uccl2"] or 0.20; ucpoly = c["ucpoly"] or 1.25; ucalum = c["ucalum"] or 0.03
    cap = [0.] * 8; aland = [0.] * 8; cla = [0.] * 8; ann = [0.] * 8; ala = [0.] * 8; bas = [0.] * 8; cl2 = [0.] * 8; chc = [0.] * 8; oth = [0.] * 8
    it = [0] + list(c["itreat"]); q = c["qmod"]; qmgd = q
    if q < 12.0: q = 12.0
    qdesyn = c["qdesyn"]; lg = math.log10(qmgd); sc = None
    def land(L): cla[L] = aland[L] * ucland * E / enr[1]; ann[L] = cap[L] * crf; ala[L] = cla[L] * 0.01 * ratepc
    def pump(L, head, eff):
        cap[L] = 25000.0 * qmgd ** 0.58 * sitef * E / 1314.0
        if qmgd > 20.0: cap[L] = 16000.0 * qmgd ** 0.73 * sitef * E / 1314.0
        if qmgd > 100.0: cap[L] = qmgd * (16000.0 / 100.0 ** 0.27) * sitef * E / 1314.0
        h = max(head, 10.0)
        cap[L] = cap[L] + (h - 10.0) * (0.0017 + (lg - 0.778) * 0.00095 / 1.824)
        aland[L] = qmgd * (975.0 - qmgd) * 6.0 / (475.0 * 43560.0); land(L); bas[L] = cap[L] * 0.02
        oth[L] = 15.00 + ucpowr * 62.4 * qdesyn * h / (550.0 * 1.341 * eff)
    if it[1] - 10 != 1:                                                                        # TRCO133-158
        scrcap = max(c["scrcap"], 120.0)
        cap[1] = c["nscrn"] * (11000.0 + 1000.0 * (scrcap - 120.0) / 240.0) * E / 1000.0
        cap[1] += (1000.0 * 10.0 * qmgd ** 0.625 if qmgd <= 100.0 else 1000.0 * (qmgd / 100.0) * 178.0) * E / 1034.0
        cap[1] *= sitef; aland[1] = (2700.0 + 3.0 * qdesyn) / 43560.0; land(1); bas[1] = cap[1] * 0.01
        oth[1] = 20.0 + 0.07 * c["wtrmt1"] * E / 250.0
    if it[2] - 20 != 1: pump(2, c["head1"], 0.7)                                               # TRCO163-185
    k = it[3] - 30                                                                             # TRCO189-264
    if k != 1:
        if k in (4, 5): branch = {4: "3400", 5: "3500"}[k]
        else: branch = "3200"
        if branch == "3200":
            if qmgd <= 15.0: cap[3] = 1.35 * qmgd * math.exp(2.3026 / (0.2075 + 0.0114 * lg))
            if 15.0 < qmgd <= 100.0: cap[3] = 1.35 * qmgd * math.exp(2.3026 * (4.6032 - 0.0559 * lg))
            if qmgd > 100.0: cap[3] = 28000.0 * 1.35 * qmgd
            cap[3] = cap[3] * sitef * E / 1098.0
            if it[3] == 33: cap[3] += 500.0 * qmgd
            if c["icl2"] > 0: cap[3] += 500.0 * qmgd
            aland[3] = 10000.0 * qmgd / (25.0 * 43560.0); aland[3] = max(aland[3], 2.0 * c["tsurfa"] / 43560.0)
            land(3); bas[3] = cap[3] * 0.02; cl2[3] = c["cl2ut3"] * uccl2; chc[3] = c["chemut3"] * ucpoly; oth[3] = c["waint3"] * 1000.0 * 0.004 + 15.00
            if it[3] == 33: branch = "3400"
        if branch == "3400":
            capsc = qmgd * 12000.0 * sitef * E / 1314.0; cap[3] += capsc
            alsc = (q / 6.0) * 3000.0 / (43560.0 * math.sqrt(q / 6.0)); aland[3] += alsc; clasc = alsc * ucland
            land(3); bmsc = capsc * 0.02; bas[3] += bmsc; othsc = c["waint3"] * 1000.0 * 0.006 + 15.00; oth[3] += othsc
            sc = dict(capsc=capsc, clasc=clasc, annsc=capsc * crf, alasc=clasc * 0.01 * ratepc, bmsc=bmsc, othsc=othsc)
        if branch == "3500":
            if c["istor"] == 2:
                cap[3] = c["cpcuyd"] * (c["stormx"] / 27.0) * sitef * E / 1314.0; aland[3] = c["aplan"] / 43560.0; oth[3] = c["waint3"] * 1000.0 * 0.005
            else:
                cap[3] = 43000.0 * (qmgd * 700.0 / c["ovrsed"]) ** 0.91
                if qmgd > 100.0: cap[3] = 430.0 * qmgd * (70000. / c["ovrsed"]) ** 0.91
                cap[3] = cap[3] * sitef * E / 1000.0; aland[3] = q * 1000000.0 * 2.0 / (c["ovrsed"] * 43560.0); oth[3] = c["waint3"] * 1000.0 * 0.004 + 15.00
            land(3); bas[3] = cap[3] * 0.01; chc[3] = 0.0; cl2[3] = c["cl2ut3"] * uccl2
    k = it[4] - 40                                                                             # TRCO268-302
    if k != 1:
        if k == 3:
            cap[4] = 0.6 * 90000.0 * qmgd ** 0.67; cap[4] = cap[4] * sitef * E / 1058.0
            aland[4] = q * 1000000.0 * 2.5 / (1440.0 * 20.0 * 43560.0); land(4); bas[4] = cap[4] * 0.02; chc[4] = c["chemut4"] * ucpoly; oth[4] = c["waint4"] * 1000.0 * 0.010 + 15.00
        else:
            cap[4] = 30000.0 if qmgd < 25.0 else 20000.0; cap[4] = cap[4] * qmgd * sitef * E / 1314.0
            aland[4] = 0.50 * q * 3000.0 / (43560.0 * math.sqrt(q / 12.0))
            if qmgd < 25.0: aland[4] *= 1.333
            land(4); bas[4] = cap[4] * 0.02; oth[4] = c["waint4"] * 1000.0 * 0.006 + 15.00
    if it[5] - 50 != 1:                                                                        # TRCO306-331
        if qmgd >= 100.0: cap[5] = qmgd * 200.0 * sitef * E / 1314.0 + 0.7 * 1000.0 * (qmgd / 100.0) * 178.0 * sitef * E / 1034.0
        else: cap[5] = qmgd * (5000.0 / qmgd ** 0.7) * sitef * E / 1314.0 + 0.7 * 1000.0 * 10.0 * qmgd ** 0.625 * sitef * E / 1034.0
        aland[5] = (2700.0 + 3.0 * qdesyn) / 43560.0; land(5); bas[5] = cap[5] * 0.015; oth[5] = 15.0 + 0.30 * c["wtrmt5"] * 1000.0 / 250.0
    if it[6] - 60 != 1: pump(6, c["head2"], 0.8)                                               # TRCO337-359
    if it[7] - 70 != 1:                                                                        # TRCO363-381
        cap[7] = 18350.0 * qmgd ** 0.628 * sitef * E / 1000.0; aland[7] = 1.15 * c["volcon"] / (10.0 * 43560.0); land(7); bas[7] = cap[7] * 0.02
        cl2[7] = c["cl2ut7"] * uccl2; oth[7] = 15.00
    rows = [[cap[L], cla[L], ann[L], ala[L], bas[L], cl2[L], chc[L], oth[L]] for L in range(1, 8)]
    sub = [sum(r[i] for r in rows) for i in range(8)]
    tot = [sub[0] + sub[1], sub[2] + sub[3] + sub[4], sub[5] + sub[6] + sub[7]]
    return dict(crf=crf, rows=rows, sub=sub, tot=tot, per_acre=[t / c["triba"] if c["triba"] else float("nan") for t in tot], land=sum(aland[1:]), screens=sc, aland=aland[1:])

def parse(out):
    """The harness's W lines as the same dictionary."""
    W = []; flags = []
    for l in out.split("\n"):
        w = l.split()
        if not w: continue
        if w[0] == "W": W.append([x.split("/") for x in w[2:]])
        else: flags.append(l.strip())
    fl = lambda x: float(x[1])
    rows = [[fl(x) for x in w[5:]] for w in W if len(w) == 13]
    three = [[fl(x) for x in w] for w in W if len(w) == 3]
    sc = [[fl(x) for x in w] for w in W if len(w) == 6]
    return dict(flags=flags, crf=next((fl(w[2]) for w in W if len(w) == 5 and w[1][0].lstrip("-").isdigit() and 0 < int(w[1][0]) < 200 and int(w[3][0]) > 1900), None),
                rows=rows, sub=next(([fl(x) for x in w] for w in W if len(w) == 8), None), tot=three[0] if three else None, per_acre=three[1] if len(three) > 1 else None,
                land=next((fl(w[0]) for w in W[::-1] if len(w) == 1), None), screens=sc[0] if sc else None,
                unit=next(([fl(x) for x in w] for w in W if len(w) == 5 and not (0 < int(w[1][0]) < 200 and int(w[3][0]) > 1900)), None))
