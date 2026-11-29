#!/bin/sh
set -eu

if [ "$#" -ne 1 ]; then
  printf 'Usage: sh scripts/sha256_f2.sh /absolute/path/ADTR.DSNeuralRNAS\n' >&2
  exit 2
fi

original_r="$1"
if [ ! -f "$original_r/R/01_validacion_adtr.R" ]; then
  printf 'No se encontro el proyecto ADTR R original: %s\n' "$original_r" >&2
  exit 2
fi
if [ ! -f build/adtr_f2_c.csv ]; then
  printf 'Falta build/adtr_f2_c.csv: ejecutar make emit primero.\n' >&2
  exit 2
fi

mkdir -p evidencia/F2
shasum -a 256 \
  build/adtr_f2_c.csv \
  include/vmar_adtr/adtr.h \
  src/model.c src/transformations.c src/metrics.c src/graph.c \
  tests/fixture.h tests/test_adtr.c tests/emit_adtr_f2.c \
  reference/oracle_adtr_f2.R reference/run_in_RStudio_F2.R \
  "$original_r/R/01_validacion_adtr.R" \
  "$original_r/R/02_inspeccion_puntos_adtr.R" \
  "$original_r/R/03_matrices_adtr.R" \
  "$original_r/R/04_transformaciones_adtr.R" \
  "$original_r/R/05_metricas_adtr.R" \
  "$original_r/R/06_conjuntos_adtr.R" \
  "$original_r/R/07_redes_adtr.R" \
  "$original_r/R/08_ecosistema_adtr.R" \
  > evidencia/F2/09-sha256.txt

wc -l evidencia/F2/09-sha256.txt
