"""Install and verify the 1.0.0 source distribution without using the development package."""
import argparse
import ctypes
import json
import os
from pathlib import Path
import platform
import re
import shutil
import subprocess as S
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('build', type=Path)
p.add_argument('--run-id', default='linux-final', help='Experimental archive to inspect (existing run)')
p.add_argument('--require-r', action='store_true')
a = p.parse_args()
build = a.build.resolve()
if not re.fullmatch(r'[A-Za-z0-9_-]{1,64}', a.run_id):
    p.error('invalid run id')
fixture = root / 'evidencia/F9_Final/extended' / a.run_id / 'ecosystem.adtrnw'
if not fixture.is_file():
    p.error('network fixture missing: run the native protocol first')
meta = json.loads((root/'RELEASE.json').read_text())
if meta['distribution_version'] != '1.0.0' or (root/'VERSION').read_text().strip() != '1.0.0':
    p.error('release metadata mismatch')
cache = (build/'CMakeCache.txt').read_text()
compiler = re.search(r'^CMAKE_C_COMPILER:[^=]*=(.+)$', cache, re.M)
if compiler is None:
    p.error('missing CMake compiler')
config = ['-DCMAKE_C_COMPILER='+compiler.group(1).strip(), '-DCMAKE_BUILD_TYPE=Release']
env = os.environ.copy(); env.pop('PYTHONOPTIMIZE', None); env.pop('PYTHONPATH', None)
if platform.system() == 'Darwin':
    match = re.search(r'^CMAKE_OSX_DEPLOYMENT_TARGET:[^=]*=(.+)$', cache, re.M)
    if not match or not match.group(1).strip():
        p.error('configure explicit macOS deployment target')
    env['MACOSX_DEPLOYMENT_TARGET'] = match.group(1).strip()
    config.append('-DCMAKE_OSX_DEPLOYMENT_TARGET='+env['MACOSX_DEPLOYMENT_TARGET'])

def run(*args, cwd=None, capture=False, override=None):
    return S.run([str(x) for x in args], cwd=cwd, env=override or env, check=True, text=True, capture_output=capture).stdout

with tempfile.TemporaryDirectory(prefix='adtr-install-') as d:
    tmp = Path(d); prefix = tmp/'installed'
    run('cmake','--install',build,'--prefix',prefix)
    libname = 'libvmar_adtr.dylib' if platform.system()=='Darwin' else 'libvmar_adtr.so'
    libs = [f for f in prefix.rglob(libname) if f.is_file()]
    if len(libs)!=1:
        raise SystemExit(f'Expected one installed shared library, found {libs}')
    lib = libs[0]; cli = prefix/'bin/adtr_inspect'
    share = prefix/'share/vmar_adtr'
    for f in [share/'VERSION', share/'RELEASE.json', share/'LICENSE', share/'CITATION.cff', share/'R/adtr_scientific.R', share/'docs/SCIENTIFIC_SPECIFICATION.md', share/'docs/API_C23.md', share/'docs/API_PYTHON.md', share/'docs/API_R.md']:
        if not f.is_file(): raise SystemExit(f'Missing installed distribution file: {f}')
    if (share/'VERSION').read_text().strip()!='1.0.0': raise SystemExit('Installed version mismatch')
    native = ctypes.CDLL(str(lib))
    for name, expected in [('vmar_adtr_ffi_kernel_version',0x00000300),('vmar_adtr_ffi_abi_version',0x00010000)]:
        fn=getattr(native,name);fn.restype=ctypes.c_uint32;fn.argtypes=[]
        if fn()!=expected: raise SystemExit(f'Installed ABI handshake mismatch: {name}')
    cmd=['nm','-gU',str(lib)] if platform.system()=='Darwin' else ['nm','-D','--defined-only',str(lib)]
    symbols={line.split()[-1].removeprefix('_') for line in run(*cmd,capture=True).splitlines() if line.split()}
    expected=set((root/'evidencia/F10/F10_symbols.txt').read_text().splitlines())
    if not expected <= symbols or len(expected)!=94: raise SystemExit(f'Installed symbol mismatch: {expected-symbols}')
    if platform.system()=='Darwin':
        soname = run('otool','-D',lib,capture=True)
        if 'libvmar_adtr.0.dylib' not in soname: raise SystemExit('Unexpected install name')
    elif platform.system()=='Linux':
        soname=run('readelf','-d',lib,capture=True)
        if 'Library soname: [libvmar_adtr.so.0]' not in soname: raise SystemExit('Unexpected SONAME')
    else: raise SystemExit('Release distribution validator supports Linux and macOS')
    print('Release installed native ABI 1.0, kernel 0.3.0, 94/94 symbols and SONAME/install name 0 PASS',flush=True)
    if run(cli,'profile',capture=True).strip()!='scientific_consumer_v1': raise SystemExit('CLI profile mismatch')
    values=dict(line.split('\t',1) for line in run(cli,'network-summary',fixture,capture=True).splitlines())
    if tuple(map(int,[values[k] for k in ['archives','nodes','points','relations','evidence']]))!=(4,210,24,198,566): raise SystemExit('Installed CLI result mismatch')
    print('Release installed CLI network PASS',flush=True)
    for example, exes in [('consumer_f10',['consumer_static','consumer_shared']),('consumer_cmake',['adtr_external_consumer'])]:
        dest=tmp/example
        run('cmake','-S',share/'examples'/example,'-B',dest,*config,'-DCMAKE_PREFIX_PATH='+str(prefix))
        run('cmake','--build',dest,'-j','2')
        for exe in exes:
            data=run(dest/exe,*([fixture] if example=='consumer_f10' else []),capture=True).strip()
            print(data,flush=True)
            if example=='consumer_f10' and data!='archives=4 nodes=210 relations=198': raise SystemExit('Installed CMake consumer mismatch')
            if example=='consumer_cmake' and not data.startswith('ffi_abi=1.0 transitions=4'): raise SystemExit('Legacy consumer mismatch')
    print('Release installed CMake consumers 3/3 PASS',flush=True)
    # Build a pure Python wheel from a copy, then install offline into a fresh venv.
    pkg=tmp/'python-source';shutil.copytree(root/'python',pkg,ignore=shutil.ignore_patterns('__pycache__','*.pyc','*.egg-info','build','dist'))
    wheels=tmp/'wheels';wheels.mkdir()
    run(sys.executable,'-m','pip','wheel','--no-deps','--no-build-isolation','--no-index','--wheel-dir',wheels,pkg,cwd=tmp)
    ws=list(wheels.glob('vmar_adtr-1.0.0-*.whl'))
    if len(ws)!=1: raise SystemExit('Expected exactly one 1.0.0 wheel')
    run(sys.executable,'-m','venv',tmp/'venv',cwd=tmp)
    py=tmp/'venv/bin/python'
    run(py,'-m','pip','install','--no-deps','--no-index',ws[0],cwd=tmp)
    test_env=dict(env,VMAR_ADTR_LIBRARY_PATH=str(lib),VMAR_ADTR_INSPECT=str(cli),ADTR_TEST_NETWORK=str(fixture))
    run(py,'-c',"""import os, importlib.metadata as m
from pathlib import Path
from vmar_adtr import ScientificConsumer, NativeLibrary
assert m.version('vmar-adtr')=='1.0.0'
assert NativeLibrary().lib.vmar_adtr_ffi_abi_version()==65536
c=ScientificConsumer(); p=Path(os.environ['ADTR_TEST_NETWORK'])
s=c.network_summary(p); assert (s['archives'],s['nodes'],s['relations'],s['evidence'])==(4,210,198,566)
refs=['controlled','forced_rollout','meta_adaptive','xy_v1']
funcs='loss gradient_norm energy_proxy state q_scores action next_state reward theta meta_event eta_proposed eta_applied centroid calibration query decision'.split()
m=c.network_maturity(p,refs,funcs,recovered=p)
assert abs(m['I_lower']-49/144)<1e-12 and abs(m['I_upper']-97/144)<1e-12
print('Release installed Python wheel 1.0.0: ABI, CLI, graph, maturity PASS')""",cwd=tmp,override=test_env)
    r=shutil.which('Rscript')
    if r:
        r_env=dict(env,VMAR_ADTR_INSPECT=str(cli),VMAR_ADTR_F9_FINAL_RUN=a.run_id,ADTR_TEST_NETWORK=str(fixture),ADTR_INSTALLED_R=str(share/'R/adtr_scientific.R'))
        run(r,'--vanilla','-e',"source(Sys.getenv('ADTR_INSTALLED_R'),encoding='UTF-8'); z<-adtr_consumer()$network_summary(Sys.getenv('ADTR_TEST_NETWORK'));stopifnot(z[['nodes']]==210,z[['relations']]==198);cat('Release installed R consumer PASS\\n')",cwd=tmp,override=r_env)
        run(r,'--vanilla','reference/run_in_RStudio_F10_consumer.R',cwd=root,override=r_env)
        run(r,'--vanilla','reference/run_in_RStudio_F9_Final.R',cwd=root,override=r_env)
    elif a.require_r:
        raise SystemExit('Rscript unavailable; required R validation not run')
    else:
        print('Release R gate NOT RUN: Rscript unavailable (historical macOS approval archived)',flush=True)
print('ADTR-F10-Final installed distribution gates PASS (R status reported above)',flush=True)
