"""infil_port.py : cards INFI 26-103 of subroutine INFIL, the melt part, in integer arithmetic as FORTRAN does it
(integer division truncates toward zero).  Written for checks/melt_check.py; it is not the engine.
melt_check.py compares it with the compiled C translation."""
import math

def tdiv(a, b):
    """FORTRAN integer division"""
    return a // b if a >= 0 else -((-a) // b)

def daily(ndd):
    """INFI 30-68: NDXDAY(1..375) from the twelve monthly values; index 0 unused"""
    x = [None] * 381
    for i in range(1, 13): x[(i - 1) * 30 + 15] = ndd[i - 1]                     # INFI 30-35
    ny1, ny2, nx1 = x[345], x[15], 345                                          # INFI 37-46
    for nx in range(346, 376): x[nx] = tdiv((ny2 - ny1) * (nx - nx1), 30) + ny1
    for i in range(1, 16): x[i] = x[360 + i]                                    # INFI 48-52
    nx, nx1, nx2 = 16, 15, 45                                                   # INFI 54-68
    while True:
        for k in range(30):
            ny1, ny2 = x[nx1], x[nx2]
            x[nx] = tdiv((ny2 - ny1) * (nx - nx1), 30) + ny1; nx += 1
        nx1 += 30; nx2 += 30
        if nx2 > 345: break
    return x

def melt(ndd, ndyud, rsmax):
    """INFI 24-99.  Returns dict(sinfil, mfrez, mltbe, mlten, narea1, x)"""
    r = dict(sinfil=0.0, mfrez=0, mltbe=0, mlten=0, narea1=None)
    if rsmax <= 0.0: return r                                                   # INFI 24
    x = daily(ndd); r["x"] = x
    i = 1
    while i <= 360 and not x[i] > 750: i += 1                                   # INFI 70-73: I is 361 after a loop that runs out
    r["mfrez"] = i
    if ndyud <= r["mfrez"]: return r                                            # INFI 75
    ntot = 0; i = r["mfrez"]
    while i <= 360 and not x[i] <= 750: ntot += x[i] - 750; i += 1              # INFI 78-80
    r["narea1"] = ntot; r["mltbe"] = i                                          # INFI 81-82
    if ndyud < r["mltbe"]: return r                                             # INFI 84
    ntot = 0; i = r["mltbe"]
    while i <= 360:                                                             # INFI 85-88
        ntot += 750 - x[i]
        if ntot >= r["narea1"]: break
        i += 1
    r["mlten"] = i                                                              # INFI 90
    if ndyud >= r["mlten"]: return r                                            # INFI 91
    r["sinfil"] = rsmax * math.sin(((float(ndyud) - float(r["mltbe"])) / (float(r["mlten"]) - float(r["mltbe"]))) * 3.1416)   # INFI 93-97
    return r
