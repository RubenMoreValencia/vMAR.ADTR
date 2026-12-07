"""Replay archived states through native C23, not retraining the engines."""
import csv, math, pathlib
from vmar_adtr import analyze
root=pathlib.Path(__file__).resolve().parents[1]
for phase in ('F4','F5'):
    folder=root/'evidencia'/phase
    states=list(csv.DictReader((folder/f'learning_{phase.lower()}.csv').open()))
    records=list(csv.DictReader((folder/f'native_{phase.lower()}.csv').open()))
    for case in sorted({r['scenario'] for r in records}):
        ref={r['metric']:r for r in records if r['scenario']==case}
        args={k:ref[k]['label'] for k in ('run_id','variable_id','dataset_id','source_engine')}
        rows=[tuple(float(r[k]) for k in ('iter','loss','grad_norm','eta')) for r in states if r['scenario']==case]
        with analyze(rows,**args) as a:
            for k,r in ref.items():
                if r['label']: assert a.text(k)==r['label'],(phase,case,k)
                elif not r['value']:
                    assert k.endswith('.correlation') and math.isnan(a.metric(k)),(phase,case,k,'expected undefined correlation')
                else: assert math.isclose(a.metric(k),float(r['value']),rel_tol=1e-10,abs_tol=1e-12),(phase,case,k)
    print(f'{phase}: {len(records)}/{len(records)} archived records agree')
