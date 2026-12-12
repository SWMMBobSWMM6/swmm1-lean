#!/usr/bin/env python3
"""Column-exact SWMM1 Runoff Block card-deck writer (formats from RHYDRO)."""
def I(v,w): return str(int(v)).rjust(w)
def F(v,w,d):
    s=f"{v:.{d}f}"
    if len(s)>w: s=f"{v:.{max(0,w-len(str(int(abs(v))))-2)}f}"
    return s.rjust(w)
def card(*parts): return "".join(parts).rstrip()+"\n"

def qcards(ktnum,ninlts,dt,khour,kmin,ntstep,nprint,dryday,clfreq,nopass,cbden,cbbod,cbvol,qsubs):
    out=[]
    out.append(card(I(ktnum,5),I(ninlts,5),F(dt,5,0),I(khour,5),I(kmin,5),I(ntstep,5),I(nprint,5)))   # 2I5,F5.0,4I5
    out.append(card(F(dryday,10,0),F(clfreq,10,0),I(nopass,5)))                                        # 2F10.0,I5
    out.append(card(F(cbden,10,2),F(cbbod,10,0),F(cbvol,10,0)))                                        # 3F10.0
    for knum,inp,kland,asub,glen in qsubs:                                                             # 3I5,2F10.2
        out.append(card(I(knum,5),I(inp,5),I(kland,5),F(asub,10,2),F(glen,10,2)))
    return "".join(out)

def deck(title1,title2,inlet,nstep,nhr,nmn,delt,gages,pctzer,thisto,rains,subs,guts,isave,iprnt,interv):
    out=[]
    out.append(card(title1[:80])); out.append(card(title2[:80]))
    out.append(card(I(inlet,5),I(nstep,5),I(nhr,3),I(nmn,2),F(delt,5,1),I(len(rains),5),F(pctzer,5,0)))   # 2I5,I3,I2,F5.1,I5,F5.0
    nh=len(rains[0])
    out.append(card(I(nh,5),F(thisto,5,0)))                                                                 # I5,F5.0
    for r in rains:                                                                                        # 10F5.0
        for i in range(0,nh,10): out.append(card(*[F(x,5,2) for x in r[i:i+10]]))
    for s in subs:                                                                                          # 3I5,3F5.0,7F5.3,F10.5
        jk,n,ngoto,w1,w2,w3,w4,w5,w6,w7,w8,w9,w10,w11=s
        out.append(card(I(jk,5),I(n,5),I(ngoto,5),F(w1,5,0),F(w2,5,1),F(w3,5,1),F(w4,5,3),F(w5,5,3),F(w6,5,3),F(w7,5,3),F(w8,5,3),F(w9,5,2),F(w10,5,2),F(w11,10,5)))
    out.append(card(I(0,5)))
    for g in guts:                                                                                          # 4I5,7F8.0
        jk,n,ngoto,np,g1,g2,g3,g4,g5,g6,g7=g
        out.append(card(I(jk,5),I(n,5),I(ngoto,5),I(np,5),F(g1,8,2),F(g2,8,1),F(g3,8,4),F(g4,8,2),F(g5,8,2),F(g6,8,4),F(g7,8,2)))
    out.append(card(I(0,5)))
    out.append(card(I(len(isave),5)))
    if isave: out.append(card(*[I(x,5) for x in isave]))
    out.append(card(I(len(iprnt),5),I(interv,5)))
    if iprnt: out.append(card(*[I(x,5) for x in iprnt]))
    return "".join(out)

if __name__=="__main__":
    import sys
    # Deck 2: two gages, eight subareas, five gutters/pipes in a tree, 10-min data, 4 hours
    rain1=[0.1,0.3,0.6,1.0,1.6,2.4,3.0,2.6,1.9,1.3,0.9,0.6,0.4,0.3,0.2,0.1,0.1,0.0]
    rain2=[0.0,0.2,0.4,0.8,1.3,1.9,2.4,2.1,1.6,1.1,0.8,0.5,0.4,0.3,0.2,0.1,0.0,0.0]
    subs=[ # jk n ngoto width area %imp slope nimp nperv simp sperv fmax fmin decay(1/s)
     (1,1,1,600,12.0,45.,0.020,0.013,0.25,0.062,0.184,3.0,0.52,0.00115),
     (1,2,1,450, 8.0,65.,0.015,0.013,0.25,0.062,0.184,3.0,0.52,0.00115),
     (1,3,2,800,20.0,25.,0.030,0.013,0.30,0.062,0.250,3.0,0.52,0.00115),
     (2,4,3,500, 9.5,55.,0.010,0.013,0.25,0.062,0.184,2.5,0.40,0.00115),
     (2,5,3,700,15.0,35.,0.025,0.013,0.25,0.062,0.184,3.0,0.52,0.00115),
     (2,6,4,400, 6.0,80.,0.008,0.013,0.25,0.062,0.184,3.0,0.52,0.00115),
     (1,7,5,900,25.0,15.,0.040,0.013,0.35,0.062,0.300,3.0,0.52,0.00115),
     (2,8,0,300, 4.0,90.,0.005,0.013,0.25,0.062,0.184,3.0,0.52,0.00115),
    ]
    guts=[ # jk n ngoto np width length slope sl sr n dfull
     (1,1,2,1, 3.0, 900.,0.010,2.0,2.0,0.016,3.0),
     (1,2,5,2, 3.5,1200.,0.006,0.0,0.0,0.013,0.0),
     (1,3,4,1, 4.0, 700.,0.008,1.5,1.5,0.018,3.0),
     (1,4,5,2, 4.0,1000.,0.004,0.0,0.0,0.013,0.0),
     (1,5,0,2, 5.0,1500.,0.003,0.0,0.0,0.013,0.0),
    ]
    d=deck("SWMM1 RUNOFF BLOCK SAMPLE DECK 2 -- EIGHT SUBAREAS, TWO RAINGAGES, FIVE GUTTERS/PIPES",
           "TREE: 1->2->5, 3->4->5, 5->INLET, SUBAREA 8 DIRECT TO INLET.  10-MINUTE DATA, 4 HOURS",
           1,48,8,0,5.0,2,25.,10.,[rain1,rain2],subs,guts,[1,2,3,4,5],[1,2,3,4,5],2)
    # surface quality cards (SFQUAL): subareas grouped by the saved point (INPUT) they drain to
    q=qcards(8,5,5.0,8,0,48,0, 12.,7.,1, 1.5,50.,100., [
        (1,1,1,12.0,18.0),(2,1,2, 8.0,14.0),           # gutter 1: single- and multi-family
        (3,2,5,20.0,22.0),                              # pipe 2: parkland
        (4,3,3, 9.5,16.0),(5,3,1,15.0,20.0),            # gutter 3: commercial, residential
        (6,4,4, 6.0,12.0),                              # pipe 4: industrial
        (7,5,5,25.0,24.0),(8,5,3, 4.0, 9.0)])           # pipe 5: parkland, commercial (sub 8 drains to the inlet)
    d=d+q
    open(sys.argv[1] if len(sys.argv)>1 else "decks/test2.dat","w").write(d)
    print(d)
