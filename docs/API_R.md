# R — consumidor y oráculo independiente

No se requiere paquete CRAN ni Rcpp. El módulo base R se instala con CMake en `share/vmar_adtr/R/adtr_scientific.R`. C23 sigue siendo el cálculo de referencia para el consumidor.

```r
source("interfaces/R/adtr_scientific.R", encoding = "UTF-8")
adtr <- adtr_consumer("build-release/adtr_inspect")
p <- "evidencia/F9_Final/extended/linux-final/ecosystem.adtrnw"
print(adtr$network_summary(p))
refs <- c("controlled", "forced_rollout", "meta_adaptive", "xy_v1")
funcs <- strsplit("loss gradient_norm energy_proxy state q_scores action next_state reward theta meta_event eta_proposed eta_applied centroid calibration query decision", " ")[[1]]
print(adtr$network_maturity(p, refs, funcs, recovered=p))
```

La interfaz devuelve vectores numéricos nombrados para resúmenes y líneas TSV para exportaciones. Los universos se declaran explícitamente; ED/RM permanecen desconocidos en el CLI. Un archivo recuperado independiente debe tener su ruta propia.

## Contraste RStudio desde raíz del proyecto

```r
Sys.setenv(VMAR_ADTR_INSPECT=file.path(getwd(), "build-release", "adtr_inspect"))
source("reference/run_in_RStudio_F10_consumer.R", encoding="UTF-8")
Sys.setenv(VMAR_ADTR_F9_FINAL_RUN="mac-release-100")
source("reference/run_in_RStudio_F9_Final.R", encoding="UTF-8")
```

La identidad debe existir y corresponder a la ejecución nativa que desea contrastar. La primera prueba llama C23; la segunda reproduce matemáticas y estructuras de manera independiente. El R histórico ADTR.DSNeuralRNAS no se incorpora como dependencia de ejecución ni se confunde con este consumidor. El registro R de F10-HF1 aprobado está archivado; en el entorno Linux de preparación no está instalado R. Para exigir R en el validador final, use `--require-r`.
