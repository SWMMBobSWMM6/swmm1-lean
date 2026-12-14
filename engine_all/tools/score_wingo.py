"""score_wingo.py OUT.txt : the dry-weather flow table printed by FILTH against Table 5-1 of Volume II (pdf page 108), Wingohocking."""
import os as _os; ROOT=_os.environ.get('SWMM1_ROOT') or _os.path.dirname(_os.path.dirname(_os.path.abspath(__file__)))
import re,sys
sys.path.insert(0,ROOT+'/tools'); import wingo_data as W
NUM=re.compile(r'-?(?:\d+\.?\d*|\.\d+)(?:E[+-]?\d+)?')
def parse(path):
    L=open(path,errors='replace').read().split('\n'); rows={}; subs=[]; tot=None; on=False
    for i,l in enumerate(L):
        if 'QUANTITY AND QUALITY OF D W F' in l: on=True
        if not on: continue
        v=[float(x) for x in NUM.findall(l[1:])]
        if len(v)==8 and v[0]==int(v[0]) and v[5] in (1,2,3,4,5) and v[0]>=100: rows[int(v[0])]=(v[2],v[6],v[7],v[3],int(v[1]))
        if 'SUBTOTALS' in l or 'TOTALS' in l:
            w=[float(x) for x in NUM.findall(L[i+2][1:].replace('LBS',''))]
            (subs if 'SUBTOTALS' in l else [None]).append(w) if 'SUBTOTALS' in l else None
            if 'SUBTOTALS' not in l: tot=w
        if 'DAILY AND HOURLY CORRECTION' in l: break
    return rows,subs,tot
def score(path,verbose=False):
    rows,subs,tot=parse(path); n=same=0; bad=[]
    for k,d,b,s in W.T51:
        e=rows.get(k)
        for j,x in enumerate((d,b,s)):
            n+=1; y=e[j] if e else float('nan')
            if abs(x-round(y,2))<1e-9: same+=1
            else: bad.append((k,'DWF BOD SS'.split()[j],x,y))
    sn=ss=0; sb=[]
    for (d,b,s,p),w in zip(W.T51_SUB+[W.T51_TOT],subs+[tot]):
        for x,y,nd in ((d,w[0],2),(b,w[3],2),(s,w[4],2),(p,w[5],0)):
            sn+=1
            if abs(x-round(y,nd))<1e-9: ss+=1
            else: sb.append((x,y))
    return {'rows':len(rows),'n':n,'same':same,'bad':bad,'sub_n':sn,'sub_same':ss,'sub_bad':sb,'subs':subs,'tot':tot}
if __name__=='__main__':
    r=score(sys.argv[1]); print({k:v for k,v in r.items() if k not in ('subs','tot')}); print(r['subs']); print(r['tot'])
