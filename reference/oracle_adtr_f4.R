#!/usr/bin/env Rscript
# Independent vMAR.ADTR F4 oracle: actual M01-derived learning observations,
# external ORIGINAL R/09 analysis vs 104 native C23 FFI results.
args <- commandArgs(trailingOnly = TRUE)
if (length(args) != 3L) {
  stop("Usage: oracle_adtr_f4.R ORIGINAL_R_ROOT LEARNING.csv NATIVE.csv", call. = FALSE)
}
root <- normalizePath(args[[1L]], mustWork = TRUE)
if (file.exists(root) && !dir.exists(root)) root <- dirname(dirname(root))
learning <- utils::read.csv(normalizePath(args[[2L]], mustWork = TRUE),
                            stringsAsFactors = FALSE, check.names = FALSE)
actual <- utils::read.csv(normalizePath(args[[3L]], mustWork = TRUE),
                          colClasses = rep("character", 4L), na.strings = character(0),
                          stringsAsFactors = FALSE, check.names = FALSE)
stopifnot(identical(names(learning), c("scenario", "iter", "loss", "grad_norm", "eta")),
          identical(names(actual), c("scenario", "metric", "value", "label")))

files <- sprintf("R/%02d_%s_adtr.R", 1:9, c(
  "validacion", "inspeccion_puntos", "matrices", "transformaciones",
  "metricas", "conjuntos", "redes", "ecosistema", "dinamica_acoplamiento"
))
paths <- file.path(root, files)
if (!all(file.exists(paths))) stop("Faltan módulos originales R/01–R/09.")
oracle <- new.env(parent = baseenv())
for (f in paths) source(f, local = oracle, encoding = "UTF-8", echo = FALSE)

out <- list()
add <- function(scenario, metric, value = "", label = "") {
  out[[length(out) + 1L]] <<- data.frame(
    scenario = as.character(scenario), metric = as.character(metric),
    value = as.character(value), label = as.character(label),
    stringsAsFactors = FALSE
  )
}
num <- function(s, m, x) add(s, m, if (length(x) == 0L || is.na(x)) "" else x)
txt <- function(s, m, x) add(s, m, "", x)

scenarios <- unique(learning$scenario)
if (!identical(sort(scenarios), c("real_gd_alternating", "real_gd_decreasing"))) {
  stop("El escenario F4 exportado cambió; revisar el protocolo de aprendizaje.")
}
for (scenario in scenarios) {
  rows <- learning[learning$scenario == scenario,
                   c("iter", "loss", "grad_norm", "eta"), drop = FALSE]
  if (nrow(rows) != 9L || any(!is.finite(as.matrix(rows)))) {
    stop("La trayectoria no contiene nueve estados finitos para ", scenario)
  }
  # Source functions are not reimplemented in this script.
  a <- oracle$analizar_dinamica_acoplamiento_adtr(rows)
  co <- a$coordinacion
  cr <- a$correlaciones
  st <- a$estabilizacion
  ru <- a$regla_funcional
  ct <- a$consistencia
  dep <- a$dependencia
  lv5 <- a$evidencia_nivel5

  num(scenario, "transitions", nrow(a$variaciones))
  num(scenario, "level4_present", as.integer(a$niveles_actualizados$evidencia_actual[4]))
  num(scenario, "level4_relation_count", nrow(a$relaciones_nivel4))
  num(scenario, "level5_present", as.integer(lv5$evidencia_nivel5[1]))
  num(scenario, "criteria_met", sum(c(
    lv5$cumple_regla_funcional[1], lv5$cumple_consistencia[1],
    lv5$cumple_dependencia_exploratoria[1]
  )))
  num(scenario, "criteria_score", lv5$puntaje_criterios[1])
  num(scenario, "relative_loss_reduction", st$reduccion_loss_rel[1])
  num(scenario, "relative_gradient_reduction", st$reduccion_grad_norm_rel[1])
  num(scenario, "relative_eta_change", st$cambio_eta_rel[1])
  num(scenario, "rule_correlation", ru$correlacion_producto_mejora[1])
  num(scenario, "improvement_fraction", ru$proporcion_mejora_loss[1])
  num(scenario, "improved_gradient_decreased_fraction",
      ct$proporcion_loss_mejora_grad_disminuye[1])
  num(scenario, "eta_nonincreasing_fraction", ct$proporcion_eta_no_aumenta[1])
  num(scenario, "complete_pattern_fraction", ct$proporcion_patron_completo[1])
  num(scenario, "regression_r2", dep$r2[1])
  num(scenario, "regression_slope", dep$pendiente[1])
  num(scenario, "regression_intercept", dep$intercepto[1])

  txt(scenario, "run_id", scenario)
  txt(scenario, "variable_id", "linear-weight")
  txt(scenario, "dataset_id", "linear-fit-4obs")
  txt(scenario, "source_engine", "gradient-descent-python")
  txt(scenario, "stabilization_pattern", st$patron_estabilizacion[1])
  txt(scenario, "level4_decision", a$decision_dinamica$decision[1])
  txt(scenario, "level5_decision", a$decision_acoplamiento$decision[1])
  txt(scenario, "rule_class", ru$tipo_evidencia[1])
  txt(scenario, "consistency_class", ct$tipo_consistencia[1])
  txt(scenario, "dependence_class", dep$tipo_dependencia[1])
  txt(scenario, "coupling_class", lv5$tipo_acoplamiento[1])

  for (i in 1:3) {
    k <- paste0("pair", i-1L, ".")
    txt(scenario, paste0(k, "first"), co$punto_1[i])
    txt(scenario, paste0(k, "second"), co$punto_2[i])
    num(scenario, paste0(k, "coincidences"), co$coincidencias[i])
    num(scenario, paste0(k, "agreement"), co$proporcion_coincidencia[i])
    num(scenario, paste0(k, "correlation"), cr$correlacion[i])
    txt(scenario, paste0(k, "coordination_class"), co$tipo_coordinacion[i])
    txt(scenario, paste0(k, "correlation_class"), cr$tipo_correlacion[i])
    txt(scenario, paste0(k, "level4_relation"), a$relaciones_nivel4$tipo_relacion[i])
  }
}
expected <- do.call(rbind, out)
if (nrow(expected) != 104L || nrow(actual) != 104L) {
  stop("F4 espera 104 registros: revisar origen/alcance de la exportación.")
}
key <- function(data) paste(data$scenario, data$metric, sep = "\034")
k_r <- key(expected)
k_c <- key(actual)
if (anyDuplicated(k_r) || anyDuplicated(k_c) ||
    length(setdiff(k_r, k_c)) || length(setdiff(k_c, k_r))) {
  stop("Paridad estructural ADTR-F4 FAIL.")
}
actual <- actual[match(k_r, k_c), , drop = FALSE]
bad_text <- which(actual$label != expected$label)
if (length(bad_text)) {
  for (i in head(bad_text, 8))
    cat("Categoría distinta:", expected$scenario[i], expected$metric[i],
        "R=", expected$label[i], "C=", actual$label[i], "\n")
  stop("Paridad textual ADTR-F4 FAIL.")
}
bad_number <- integer()
for (i in seq_len(nrow(expected))) {
  x <- expected$value[i]
  y <- actual$value[i]
  if (!nzchar(x) && !nzchar(y)) next
  a <- suppressWarnings(as.numeric(x))
  b <- suppressWarnings(as.numeric(y))
  if (!is.finite(a) || !is.finite(b) ||
      abs(a-b) > 1e-12 + 1e-10 * max(abs(a), abs(b))) {
    bad_number <- c(bad_number, i)
  }
}
if (length(bad_number)) {
  for (i in head(bad_number, 8))
    cat("Número distinto:", expected$scenario[i], expected$metric[i],
        "R=", expected$value[i], "C=", actual$value[i], "\n")
  stop("Paridad numérica ADTR-F4 FAIL.")
}
cat(sprintf("R-C23 independent ADTR-F4 M01 integration oracle PASS, records=%d, runs=%d, source=vmar_ml_trace, profile=legacy_r_0_1_0\n",
            nrow(expected), length(scenarios)))
