"""F10 integration gate; historical scripts remain unchanged."""
import os, pathlib as P, re, subprocess as S, sys, platform
root=P.Path(__file__).resolve().parents[1];os.chdir(root)
if len(sys.argv)!=3 or not re.fullmatch(r'[A-Za-z0-9_-]{1,64}',sys.argv[2]):raise SystemExit('usage: validate_f10.py BUILD RUN_ID')
build=P.Path(sys.argv[1]).resolve();tag=sys.argv[2];env=os.environ.copy();env.pop('PYTHONOPTIMIZE',None)
if platform.system()=='Darwin':
 cache=(build/'CMakeCache.txt').read_text();match=re.search(r'^CMAKE_OSX_DEPLOYMENT_TARGET:[^=]*=(.+)$',cache,re.M)
 if not match:raise SystemExit('Configure CMake with an explicit -DCMAKE_OSX_DEPLOYMENT_TARGET, then rebuild')
 env['MACOSX_DEPLOYMENT_TARGET']=match.group(1).strip();print('macOS deployment target: '+env['MACOSX_DEPLOYMENT_TARGET'],flush=True)
lib=build/('libvmar_adtr.dylib' if platform.system()=='Darwin' else 'libvmar_adtr.so');cli=build/'adtr_inspect'
if not lib.is_file() or not cli.is_file():raise SystemExit('Build the shared library and adtr_inspect first')
def run(*args):S.run([str(x) for x in args],env=env,check=True)
# Native protocol uses fresh run identity. Source version gates remain separate.
run(sys.executable,'scripts/validate_f9_final.py',build,tag)
# Symbol presence check on actual compiled library (including original FFI).
cmd=['nm','-gU',str(lib)] if platform.system()=='Darwin' else ['nm','-D','--defined-only',str(lib)]
actual={line.split()[-1].removeprefix('_') for line in S.check_output(cmd,text=True).splitlines() if line.split()}
expected=set((root/'evidencia/F10/F9_symbols.txt').read_text().splitlines());missing=expected-actual
if missing:raise SystemExit('Missing historical symbols: '+repr(sorted(missing)))
print(f'F10 historical symbols {len(expected)}/{len(expected)} PASS',flush=True)
run(sys.executable,'scripts/validate_f10_python.py',build)
print('ADTR-F10 native regression, fresh execution, symbol and Python consumer gates PASS')
