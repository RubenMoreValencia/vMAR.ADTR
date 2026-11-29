#!/bin/sh
set -eu

if [ "$#" -ne 1 ]; then
  printf 'Usage: sh scripts/sha256_f3.sh /absolute/path/ADTR.DSNeuralRNAS\n' >&2
  exit 2
fi
original_r="$1"
if [ ! -f "$original_r/R/09_dinamica_acoplamiento_adtr.R" ]; then
  printf 'No se encontro el modulo 09 del proyecto R original: %s\n' "$original_r" >&2
  exit 2
fi
if [ ! -f build/adtr_f3_c.csv ]; then
  printf 'Falta build/adtr_f3_c.csv: ejecutar make emit-f3.\n' >&2
  exit 2
fi

mkdir -p evidencia/F3
shasum -a 256 \
  build/adtr_f3_c.csv \
  include/vmar_adtr/adtr.h include/vmar_adtr/dynamics.h \
  src/dynamics.c tests/test_dynamics.c tests/fixture_f3.h tests/emit_adtr_f3.c \
  reference/oracle_adtr_f3.R reference/run_in_RStudio_F3.R \
  "$original_r/R/01_validacion_adtr.R" \
  "$original_r/R/02_inspeccion_puntos_adtr.R" \
  "$original_r/R/03_matrices_adtr.R" \
  "$original_r/R/04_transformaciones_adtr.R" \
  "$original_r/R/05_metricas_adtr.R" \
  "$original_r/R/06_conjuntos_adtr.R" \
  "$original_r/R/07_redes_adtr.R" \
  "$original_r/R/08_ecosistema_adtr.R" \
  "$original_r/R/09_dinamica_acoplamiento_adtr.R" \
  > evidencia/F3/09-sha256.txt
wc -l evidencia/F3/09-sha256.txt
