"""Full source-release validation; no network or remote publication is performed."""
import argparse
import os
from pathlib import Path
import platform
import re
import subprocess as S
import sys

root=Path(__file__).resolve().parents[1]
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('build',type=Path); p.add_argument('run_id')
p.add_argument('--require-r',action='store_true',help='Fail if Rscript is unavailable')
a=p.parse_args(); build=a.build.resolve()
if not re.fullmatch(r'[A-Za-z0-9_-]{1,44}',a.run_id):p.error('run_id must be 1–44 safe characters (suffixes reserved)')
env=os.environ.copy();env.pop('PYTHONOPTIMIZE',None)
cache=(build/'CMakeCache.txt').read_text()
cc=re.search(r'^CMAKE_C_COMPILER:[^=]*=(.+)$',cache,re.M)
if cc:env['CC']=cc.group(1).strip()
if platform.system()=='Darwin':
    m=re.search(r'^CMAKE_OSX_DEPLOYMENT_TARGET:[^=]*=(.+)$',cache,re.M)
    if not m or not m.group(1).strip():p.error('configure explicit macOS deployment target')
    env['MACOSX_DEPLOYMENT_TARGET']=m.group(1).strip()
def run(script,*args):S.run([sys.executable,str(root/'scripts'/script),*map(str,args)],cwd=root,env=env,check=True)
run('validate_f10.py',build,a.run_id)
run('test_f9_version_modes.py',build,a.run_id+'-versions')
run('validate_release_distribution.py',build,'--run-id',a.run_id,*(['--require-r'] if a.require_r else []))
print('ADTR-F10-Final source release 1.0.0 validation PASS (optional integrations and R status explicitly reported)',flush=True)
