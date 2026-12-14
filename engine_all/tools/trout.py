"""trout.py : read the Transport Block's printed tables (selected outflow hydrographs and pollutographs) from an engine printout.
runs(text) -> list of dicts, one per Transport run: {'Q':{elem:[..]}, 'BOD lb/min':{..}, 'SS lb/min':{..}, 'COLI/min':{..}, 'BOD mg/L':{..}, 'SS mg/L':{..}, 'COLI/100mL':{..}, 'inQ':{..}}"""
import re
NUM=re.compile(r'^-?(\d+\.?\d*|\.\d+)(E[+-]?\d+)?$')
HEADS=[('BOD IN LBS/MIN','BOD lb/min'),('SUSPENDED SOLIDS IN LBS/MIN','SS lb/min'),('COLIFORM IN MPN/MIN','COLI/min'),('BOD IN MG/L','BOD mg/L'),
       ('SUSPENDED SOLIDS IN MG/L','SS mg/L'),('COLIFORM IN MPN/100ML','COLI/100mL')]
def _nums(l): 
    t=l.split(); return [float(x) for x in t] if t and all(NUM.match(x) for x in t) else None
def runs(text):
    L=text.split('\n'); out=[]; cur=None; key=None; elem=None; mode=None
    for l in L:
        if 'SELECTED INLET HYDROGRAPHS' in l: cur={'Q':{},'inQ':{}}; out.append(cur); mode='inQ'; key='inQ'; elem=None; continue
        if cur is None: continue
        if 'SELECTED INLET POLLUTOGRAPHS' in l: mode='inP'; key=None; continue
        if 'SELECTED OUTFLOW HYDROGRAPHS' in l: mode='Q'; key='Q'; elem=None; continue
        if 'SELECTED OUTFLOW POLLUTOGRAPHS' in l: mode='P'; key=None; continue
        if l.startswith('1') and mode in ('Q','P') and 'SELECTED' not in l and l.strip()!='1': mode=None; continue
        if mode=='P':
            for h,k in HEADS:
                if h in l: key=k; cur.setdefault(k,{}); elem=None
        if mode in ('inQ','Q','P') and key:
            v=_nums(l[1:] if l[:1] in '01' else l)
            if v is None: continue
            if len(v)>=2 and l[:8].strip() and v[0]==int(v[0]) and len(l)-len(l.lstrip())<8 and re.match(r'^\s{0,6}\d+\s',l[1:] if l[:1] in '01' else l):
                elem=int(v[0]); cur[key][elem]=v[1:]
            elif elem is not None: cur[key][elem]+=v
    return out
if __name__=='__main__':
    import sys
    for i,r in enumerate(runs(open(sys.argv[1]).read())):
        print('run',i+1,{k:{e:len(v) for e,v in d.items()} for k,d in r.items()})
