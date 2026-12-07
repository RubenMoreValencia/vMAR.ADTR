"""Resume the Python gate without repeating native experiments or reusing run IDs."""
import os
from pathlib import Path
import platform
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
if len(sys.argv) != 2:
    raise SystemExit("usage: validate_f10_python.py BUILD")
build = Path(sys.argv[1]).resolve()
lib = build / ("libvmar_adtr.dylib" if platform.system() == "Darwin" else "libvmar_adtr.so")
cli = build / "adtr_inspect"
if not lib.is_file() or not cli.is_file():
    raise SystemExit("Build the shared library and adtr_inspect first")
env = os.environ.copy()
env.pop("PYTHONOPTIMIZE", None)
paths = [str(root / "python/src")]
if env.get("PYTHONPATH"):
    paths.append(env["PYTHONPATH"])
env.update(VMAR_ADTR_INSPECT=str(cli), VMAR_ADTR_LIBRARY_PATH=str(lib),
           PYTHONPATH=os.pathsep.join(paths))
subprocess.run([sys.executable, "-m", "unittest", "discover", "-s", "python/tests", "-v"],
               cwd=root, env=env, check=True)
print("ADTR-F10 Python consumer and available optional integration gates PASS")
