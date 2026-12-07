"""Independent graph reference using set traversal, plus external hashlib digest checks."""
import csv, subprocess, sys, hashlib, ctypes, pathlib
exe=pathlib.Path(sys.argv[1]).resolve()
actual=list(csv.DictReader(subprocess.check_output([str(exe),'--csv'],text=True).splitlines()))
parents={'a':(), 'b':('a',), 'c':('a',), 'd':('b','c'), 'e':('d',), 'f':('e',), 'g':(), 'h':()}
def ancestors(b):
    seen=set(); todo=list(parents[b])
    while todo:
        a=todo.pop()
        if a not in seen: seen.add(a); todo.extend(parents[a])
    return seen
expected=dict(records=len(parents),roots=sum(not x for x in parents.values()),edges=sum(map(len,parents.values())),complete=7,declared=4,matched=1,mismatched=1,absent=2)
expected.update({f'precedence_{a}_{b}':int(a in ancestors(b)) for a in parents for b in parents})
assert len(actual)==len(expected) and len({r['case'] for r in actual})==len(actual)
assert {r['case']:int(r['value']) for r in actual}==expected
print(f'F7 independent Python graph reference: {len(expected)}/{len(expected)} PASS')
lib=ctypes.CDLL(str(pathlib.Path(sys.argv[2]).resolve())); fn=lib.vmar_adtr_sha256; fn.argtypes=[ctypes.c_void_p,ctypes.c_size_t,ctypes.c_char_p];fn.restype=ctypes.c_int
sizes=[0,1,55,56,57,63,64,65,119,120,127,128,129,1000,1000000]
for n in sizes:
    data=bytes((i*17+3)%256 for i in range(n)); out=ctypes.create_string_buffer(65)
    assert fn(data,n,out)==0 and out.value.decode()==hashlib.sha256(data).hexdigest(),n
print(f'F7 SHA-256 vs hashlib: {len(sizes)}/{len(sizes)} PASS')
