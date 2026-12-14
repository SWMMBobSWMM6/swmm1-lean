"""score_baker.py OUT.txt [...] : pull the Storage summary numbers out of a printout and set them beside the numbers printed in
Volume II (EPA 11024 DOC 08/71), Tables 2-7, 2-8, 2-10 and 2-11 (Baker Street, storm of 19-20 December 1969). Writes app/manual_baker.json when asked."""
import os as _os; ROOT=_os.environ.get('SWMM1_ROOT') or _os.path.dirname(_os.path.dirname(_os.path.abspath(__file__)))
import re,sys,json
NUM=re.compile(r'-?(?:\d+\.?\d*|\.\d+)(?:E[+-]?\d+)?')
def nums(s): return [float(x) for x in NUM.findall(s)]
def parse(path):
    L=open(path,errors='replace').read().split('\n'); runs=[]; cur=None
    for i,l in enumerate(L):
        if 'SUMMARY OF TREATMENT EFFECTIVENESS' in l: cur={'cost':{}}; runs.append(cur); sec=''
        if cur is None: continue
        t=l.strip()
        for k in ('INPUT','OVERFLOW (BYPASS)','TREATED','REMOVED','RELEASED'):
            if t.startswith(k) and 'tot_'+k not in cur and len(nums(t.replace('(BYPASS)','')))==4: cur['tot_'+k]=nums(t.replace('(BYPASS)',''))
        if t.startswith('LEVEL 1') and 'lev1' not in cur and 'BAR RACKS' in t: cur['lev1']=nums(t.split('=')[0])[2:]
        if t.startswith('BAR RACKS') and 'CU.FT' in t: cur['trash']=nums(t)[0]
        if t.startswith('OF OVERALL INPUTS'): cur['pct_all']=nums(t)
        if t.startswith('OF TREATED FRACTIONS'): cur['pct_treated']=nums(t)
        if t.startswith('TOTAL') and 'cons' not in cur and len(nums(t))==2 and 'CONSUMPTIONS' in ''.join(L[max(0,i-6):i]): cur['cons']=nums(t)
        if t.startswith('BOD') and len(t)<6: sec='bod'
        if t.startswith('S. SOLIDS'): sec='ss'
        if t.startswith('COLIFORMS'): sec='col'
        if t.startswith('AV. FLOW (CFS)'): cur['avflow']=nums(t.split(')')[1])
        if t.startswith('ARRIVING (MG/L)'): cur[sec+'_arr']=nums(t.split(')')[1])
        if t.startswith('% REDUCTION (LB)'): cur[sec+'_red']=nums(t.split(')')[1])
        if 'SUMMARY OF TREATMENT COSTS' in l: sec='cost'
        if sec=='cost':
            c=cur['cost']
            if t.startswith('BAR RACKS') and 'CU.FT' not in t: c['bar']=nums(t)[1:]
            if t.startswith("DISS AIR FLOAT'N") and len(nums(t))>=9: c['daf']=nums(t)[1:]
            if 'SUBTOTAL $' in t: c['sub']=nums(t.split('SUBTOTAL')[1])
            if t.startswith('0') and 'TOTAL  ' in t and '$' in t and 'SUB' not in t and 'PER' not in t: c['tot']=nums(t[1:])
            if t.startswith('TRIB ACRE') or ('TRIB ACRE' in t): c['acre']=nums(t)
            if 'TOTAL LAND REQUIREMENT' in t: c['land']=nums(t.split('=')[1])[0]
    return runs
# ---- the 1971 printed numbers, read from the page images of Volume II (pdf pages 44, 45, 47, 48)
P={'opt1':{'tot_flow':[8.161,2.448,5.713,0.086,8.075],'avflow':[2.69,3.63,64.24,61.83,80.03,29.38,21.11,6.48,4.29,3.54,3.40],'pct_flow':[1.05,1.50],
           'lev1':[12.8,257.0],'trash':34.262,
           'cost_bar':[141915,1293,12178,91,1419,0,33],'cost_daf':[1549642,5280,132976,370,30993,0,38],'cost_sub':[1691557,6573,145154,460,32412,0,70],
           'cost_tot':[1698130,178026],'cost_acre':[9295,974],'land':0.33,
           'q_tot':[70998.1,1300754.0,2.46e15],'bod_arr':[167.39,138.74,2981.69,1239.65,594.16,93.47,72.98,80.87,163.29,180.54,193.65],
           'ss_arr':[231.42,2112.95,53170.29,23699.04,11728.56,1617.71,1375.64,499.64,315.65,268.08,237.81],
           'bod_red':[60.06,60.03,35.96,37.36,28.90,48.78,53.82,60.13,60.07,60.06,60.06],'ss_red':[72.54,82.05,49.14,51.05,39.49,82.06,82.07,81.39,75.80,74.41,73.54],
           'pct_all_q':[36.46,49.22,58.06],'pct_treated_q':[59.60,82.09,79.72]},
   'opt2':{'tot_flow':[8.161,2.448,5.713,0.086,8.075],'avflow':[2.69,3.63,64.24,61.83,80.03,29.38,21.11,6.48,4.29,3.54,3.40],'pct_flow':[1.05,1.50],
           'lev1':[12.8,257.0],'trash':34.262,'polymer':[571.2],'chlorine':[650.2],
           'cost_bar':[141915,1293,12178,91,1419,0,33],'cost_daf':[1562142,5280,134049,370,31243,714,38],'cost_sub':[1704057,6573,146226,460,32662,714,70],
           'cost_tot':[1710630,179348],'cost_acre':[9363,982],'land':0.33,'cl2_cost':[130,915]}}
def engine(run):
    c=run['cost']
    return {'tot_flow':[run['tot_'+k][0] for k in ('INPUT','OVERFLOW (BYPASS)','TREATED','REMOVED','RELEASED')],'avflow':run['avflow'],'pct_flow':[run['pct_all'][0],run['pct_treated'][0]],
            'lev1':run['lev1'],'trash':run['trash'],'polymer':run['cons'][1:],'chlorine':run['cons'][:1],'cl2_cost':[c['daf'][5],c['tot'][2]],'cost_bar':c['bar'][:5]+c['bar'][6:],'cost_daf':c['daf'][:5]+c['daf'][6:],'cost_sub':c['sub'][:5]+c['sub'][6:],'cost_tot':c['tot'][:2],'cost_acre':c['acre'][:2],'land':c['land'],
            'q_tot':run['tot_INPUT'][1:],'bod_arr':run['bod_arr'],'ss_arr':run['ss_arr'],'bod_red':run['bod_red'],'ss_red':run['ss_red'],'pct_all_q':run['pct_all'][1:],'pct_treated_q':run['pct_treated'][1:]}
FLOWKEYS=['tot_flow','avflow','pct_flow','lev1','trash','polymer','cost_bar','cost_daf','cost_sub','cost_tot','cost_acre','land']
def score(runs,keys=FLOWKEYS,verbose=False):
    n=0; worst=0; w=None; within1=0; exact=0
    for o,r in zip(('opt1','opt2'),runs):
        e=engine(r)
        for k in keys:
            if k not in P[o]: continue
            a=P[o][k]; b=e[k]; a=a if isinstance(a,list) else [a]; b=b if isinstance(b,list) else [b]
            assert len(a)==len(b),(o,k,a,b)
            for x,y in zip(a,b):
                n+=1; d=abs(x-y)/max(abs(x),1e-9) if x else abs(y)
                if x==0 and y==0: d=0
                if d<=0.01: within1+=1
                if abs(x-y)<=0.5*10**(-(len(str(x).split('.')[1]) if '.' in str(x) and 'e' not in str(x) else 0))+1e-9: exact+=1
                if d>worst: worst=d; w=(o,k,x,y)
                if verbose: print(f'{o:5s}{k:10s}{x:>14}{y:>16.6g}{100*d:8.2f}%')
    return {'n':n,'within1pct':within1,'same_as_printed':exact,'worst_pct':round(100*worst,2),'worst':w}
if __name__=='__main__':
    for p in sys.argv[1:]:
        if p=='--json': json.dump(P,open(ROOT+'/app/manual_baker.json','w')); continue
        R=parse(p); print(p,'runs',len(R)); print(' flow+cost',score(R)); print(' quality  ',score(R[:1],['q_tot','bod_arr','ss_arr','bod_red','ss_red','pct_all_q','pct_treated_q']))
