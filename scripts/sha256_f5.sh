#!/bin/sh
set -eu

if [ "$#" -ne 3 ]; then
  printf 'Usage: sh scripts/sha256_f5.sh ORIGINAL_ADTR_R_ROOT VMAR_ML_ROOT VMAR_MLP_RL_ROOT\n' >&2
  exit 2
fi
adtr_r="$1"
ml_root="$2"
rl_root="$3"
for f in \
  "$adtr_r/R/09_dinamica_acoplamiento_adtr.R" \
  "$ml_root/python/src/vmar_ml/trace.py" \
  "$rl_root/python/src/vmar_mlp_rl/core.py" \
  "$rl_root/C23/include/vmar_mlp_rl/ffi.h" \
  evidencia/F5/learning_f5.csv evidencia/F5/native_f5.csv \
  evidencia/F5/monitor_f5.csv evidencia/F5/summary_f5.csv \
  evidencia/F5/manifest_f5.json; do
  if [ ! -f "$f" ]; then
    printf 'F5 missing source/evidence: %s\n' "$f" >&2
    exit 2
  fi
done
mkdir -p evidencia/F5
shasum -a 256 \
  evidencia/F5/learning_f5.csv evidencia/F5/native_f5.csv \
  evidencia/F5/monitor_f5.csv evidencia/F5/summary_f5.csv \
  evidencia/F5/manifest_f5.json \
  python/src/vmar_adtr/rl_probe.py \
  python/src/vmar_adtr/analysis.py python/src/vmar_adtr/_native.py \
  python/tests/test_rl_probe.py \
  examples/python/03_fitted_q_adtr_f5.py \
  reference/oracle_adtr_f5.R reference/run_in_RStudio_F5.R \
  reference/plot_in_RStudio_F5.R \
  include/vmar_adtr/ffi.h src/ffi.c src/dynamics.c \
  "$adtr_r/R/09_dinamica_acoplamiento_adtr.R" \
  "$ml_root/python/src/vmar_ml/trace.py" \
  "$ml_root/include/vmar_ml/ffi.h" \
  "$rl_root/python/src/vmar_mlp_rl/core.py" \
  "$rl_root/C23/include/vmar_mlp_rl/ffi.h" \
  > evidencia/F5/12-sha256.txt
wc -l evidencia/F5/12-sha256.txt
