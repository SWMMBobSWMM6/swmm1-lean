"""score_v2b.py : score the Cincinnati (Bloody Run) and Kingman Lake (Washington) decks of Volume II, Appendix A, against what Volume II prints.
 python3 tools/score_v2b.py cinci OUT.txt | king OUT.txt | design OUT.txt   [--json writes app/manual_v2b.json = the printed 1971 values]"""
import sys,re,json,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import trout
NUM=r'-?(?:\d+\.?\d*|\.\d+)(?:E[+-]?\d+)?'
PRINTED={
 'cinci':{'t31_reported':[0.93,0.54,1.45,15.50,0.50,13.94],'t31_computed':[0.90,0.50,2.12,12.58,0.80,13.61],
   # Figure 3-9, 'computed runoff', read from the plot (hours of day, cfs); reading error about 40 cfs
   'fig39':[[7.75,47],[8.0,47],[8.25,100],[8.5,1510],[8.75,1771],[9.0,1554],[9.25,1488],[9.5,1064],[9.75,893],[10.0,501],[10.25,301]]},
 'king':{'t41':{'bod':[4,220,47],'ss':[6,977,267]},
   't42_bod':[220,135,79,84,49,40,14,4,6,6,10,19,27,37,42,63,90],'t42_ss':[261,425,921,755,798,698,252,25,9,7,13,20,28,38,44,60,80],
   'tot_ss':581000,'tot_bod':46500,'fig415':{'without':4800,'with':4100,'relief':2000},
   # Table 4-3, every number that does not depend on the storm, in print order
   't43':[75.00,77.35,50.00,8,6,1,2,2,1,35.00,670000,3272,0.0,77.40,10.00,0.00,
          0.00,0,3.50,2345000,7.00,4690000,10.50,7035000,14.00,9380000,17.50,11725000,21.00,14070000,24.50,16415000,28.00,18760000,31.50,21104990,35.00,23450000,
          288.54,15.00,2,38.67,12.89,18.05,35.00,4,434.13,20.00,95.00,80.00,12.00,3.00,2,8000.00,69615]}}
def cinci(path):
    t=open(path).read(); r=trout.runs(t)[0]; q=r['Q'][107]; pk=max(q); k=q.index(pk)+1
    sub=[float(m.group(1)) for m in re.finditer(r'SUBTOTALS\s*\n\s*\n\s+(?:%s)\s+(?:%s)\s+(%s)'%(NUM,NUM,NUM),t)]
    tot=re.search(r'\n.\s+TOTALS\s*\n\s*\n\s+(?:%s)\s+(?:%s)\s+(%s)'%(NUM,NUM,NUM),t)
    ce=float(re.search(r'ERROR IN CONTINUITY, PERCENTAGE OF RAINFALL,\s*(%s)'%NUM,t).group(1))
    return {'dwf107':q[0],'peak':pk,'peak_step':k,'peak_hour':7.5+k/12,'q107':q,'filth_running':sub+([float(tot.group(1))] if tot else []),'continuity_pct':ce,
            'bod_peak_lbmin':max(r['BOD lb/min'][107]),'ss_peak_lbmin':max(r['SS lb/min'][107])}
def king(path):
    t=open(path).read(); R=trout.runs(t); r=R[0]; b=r['BOD mg/L'][149]; s=r['SS mg/L'][149]; q=r['Q'][149]
    o={'bod':[min(b),max(b),sum(b)/len(b)],'ss':[min(s),max(s),sum(s)/len(s)],'bod30':[b[6*i] for i in range(16)],'ss30':[s[6*i] for i in range(16)],
       'tot_bod':sum(r['BOD lb/min'][149])*5,'tot_ss':sum(r['SS lb/min'][149])*5,'pk_without':max(q),'pk_without_140':max(r['Q'][140]),'q_without':q,
       'surcharged':sorted(set(int(x) for x in re.findall(r'ELEMENT\s+(\d+) SURCHARGING',t.split('TRANSPOR')[1] if 'TRANSPOR' in t else t)))}
    if len(R)>1: o.update({'pk_with':max(R[1]['Q'][149]),'pk_relief':max(R[1]['Q'][156]),'q_with':R[1]['Q'][149],'q_relief':R[1]['Q'][156]})
    return o
def design(path):
    L=open(path).read().split('\n'); a=[i for i,l in enumerate(L) if 'SPECIFIED TREATMENT CAPACITY USED' in l]
    if not a: return None
    out=[]
    for l in L[a[0]:a[0]+60]:
        if 'PERFORMANCE PER TIME STEP' in l: break
        if 'MAXIMUM DEMAND RATE' in l: continue
        if '=' in l: out+=[float(m) for m in re.findall(r'=\s*(%s)'%NUM,l)]
        else:
            v=l[1:].split()
            if len(v)>=6 and all(re.fullmatch(NUM,x) for x in v): out+=[float(x) for x in v]
    return out
def score_design(v):
    P=PRINTED['king']['t43']; n=len(P); same=w1=0
    if not v or len(v)!=n: return {'n':n,'got':len(v or []),'same':0,'within1pct':0}
    for a,b in zip(v,P):
        dec=2 if abs(b)<1000 and b!=int(b) or b in (75.0,50.0,35.0,77.4,10.0,15.0,20.0,95.0,80.0,12.0,3.0,8000.0) else 0
        if abs(round(a,2)-b)<5e-7 or abs(a-b)<5e-7: same+=1
        if abs(a-b)<=0.01*max(abs(b),1e-9) or abs(a-b)<5e-7: w1+=1
    return {'n':n,'got':len(v),'same':same,'within1pct':w1,'diff':[(a,b) for a,b in zip(v,P) if abs(a-b)>5e-7]}
if __name__=='__main__':
    if '--json' in sys.argv: json.dump(PRINTED,open(os.path.dirname(os.path.abspath(__file__))+'/../app/manual_v2b.json','w')); print('wrote app/manual_v2b.json')
    a=[x for x in sys.argv[1:] if not x.startswith('--')]
    if a:
        if a[0]=='cinci': o=cinci(a[1]); o.pop('q107'); print(o)
        if a[0]=='king':
            o=king(a[1]); [o.pop(k,None) for k in ('q_without','q_with','q_relief')]; print(o)
        if a[0]=='design': v=design(a[1]); print(len(v or []),score_design(v))
