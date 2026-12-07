#!/usr/bin/env python3
"""Contrasta archivos C23 emitidos contra los CSV de referencia R archivados."""
from pathlib import Path
import csv, math
ROOT=Path(__file__).resolve().parent
for fase in ('F2','F3'):
    ar=list(csv.DictReader((ROOT/f'R_{fase}_referencia_archivada.csv').open(newline='',encoding='utf-8-sig')))
    ac=list(csv.DictReader((ROOT/f'C23_{fase}_reemitido.csv').open(newline='',encoding='utf-8-sig')))
    key_columns=[c for c in ar[0] if c not in ('value','label')]
    def to_map(rows):
        out={}
        for row in rows:
            key=tuple(row[c] for c in key_columns)
            if key in out:raise ValueError(f'Clave repetida {key}')
            out[key]=row
        return out
    rr,cc=to_map(ar),to_map(ac)
    if rr.keys()!=cc.keys():raise AssertionError(f'{fase} claves distintas')
    for key in rr:
        r,c=rr[key],cc[key]
        if r['label']!=c['label']:raise AssertionError(f'{fase} texto {key}')
        if r['value']!=c['value']:
            assert math.isclose(float(r['value']),float(c['value']),rel_tol=1e-10,abs_tol=1e-12),(fase,key)
    print(f'{fase}: {len(rr)}/{len(rr)} coincide (referencia R archivada)')
