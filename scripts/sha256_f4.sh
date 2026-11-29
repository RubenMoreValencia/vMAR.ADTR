#!/bin/sh
set -eu

if [ "$#" -ne 2 ]; then
  printf 'Usage: sh scripts/sha256_f4.sh ORIGINAL_ADTR_R_ROOT VMAR_ML_ROOT\n' >&2
  exit 2
fi
original_r="$1"
ml_root="$2"
if [ ! -f "$original_r/R/09_dinamica_acoplamiento_adtr.R" ]; then
  printf 'Missing original ADTR R/09: %s\n' "$original_r" >&2
  exit 2
fi
if [ ! -f "$ml_root/python/src/vmar_ml/trace.py" ]; then
  printf 'Missing original vMAR.ML Python M01 adapter: %s\n' "$ml_root" >&2
  exit 2
fi
if [ ! -f evidencia/F4/learning_f4.csv ] || [ ! -f evidencia/F4/native_f4.csv ]; then
  printf 'Run examples/python/02_vmar_ml_real_learning.py first.\n' >&2
  exit 2
fi
mkdir -p evidencia/F4
shasum -a 256 \
  evidencia/F4/learning_f4.csv evidencia/F4/native_f4.csv \
  include/vmar_adtr/ffi.h include/vmar_adtr/dynamics.h \
  src/ffi.c src/dynamics.c \
  tests/test_ffi.c tests/test_dynamics.c \
  python/pyproject.toml python/src/vmar_adtr/_native.py \
  python/src/vmar_adtr/analysis.py python/src/vmar_adtr/__init__.py \
  python/tests/test_native_binding.py \
  examples/python/01_direct_dynamics.py \
  examples/python/02_vmar_ml_real_learning.py \
  reference/oracle_adtr_f4.R reference/run_in_RStudio_F4.R \
  "$ml_root/python/src/vmar_ml/trace.py" \
  "$ml_root/include/vmar_ml/ffi.h" \
  "$original_r/R/09_dinamica_acoplamiento_adtr.R" \
  > evidencia/F4/10-sha256.txt
wc -l evidencia/F4/10-sha256.txt
