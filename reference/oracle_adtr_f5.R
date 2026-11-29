#!/usr/bin/env Rscript
# Independent F5 R-C23 oracle: ORIGINAL R/09 on actual native RL M01 states.
args <- commandArgs(trailingOnly = TRUE)
if (length(args) != 3L) {
  stop("Usage: oracle_adtr_f5.R ORIGINAL_R_ROOT LEARNING.csv NATIVE.csv")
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

modules <- sprintf("R/%02d_%s_adtr.R", 1:9, c(
  "validacion", "inspeccion_puntos", "matrices", "transformaciones",
  "metricas", "conjuntos", "redes", "ecosistema", "dinamica_acoplamiento"
))
paths <- file.path(root, modules)
if (!all(file.exists(paths))) stop("Faltan módulos originales R/01–R/09.")
oracle <- new.env(parent = baseenv())
for (file in paths) source(file, local = oracle, encoding = "UTF-8")

scenarios <- unique(learning$scenario)
expected_names <- as.vector(outer(c(21, 37, 51), c(2, 8),
  function(seed, tp) paste0("factory_seed", seed, "_tp", tp)))
if (!identical(sort(scenarios), sort(expected_names))) {
  stop("F5 requiere tres semillas y dos sincronizaciones pareadas por semilla.")
}

result <- list()
add <- function(run, metric, value = "", label = "") {
  result[[length(result) + 1L]] <<- data.frame(
    scenario = as.character(run), metric = as.character(metric),
    value = as.character(value), label = as.character(label),
    stringsAsFactors = FALSE
  )
}
num <- function(run, key, value) {
  add(run, key, if (length(value) == 0L || is.na(value)) "" else value)
}
txt <- function(run, key, label) add(run, key, "", label)

for (run in scenarios) {
  rows <- learning[learning$scenario == run,
                   c("iter", "loss", "grad_norm", "eta"), drop = FALSE]
  if (nrow(rows) != 25L || any(!is.finite(as.matrix(rows))) ||
      any(diff(rows$iter) <= 0)) {
    stop("F5: trayectoria incompleta/no finita en ", run)
  }
  x <- oracle$analizar_dinamica_acoplamiento_adtr(rows)
  co <- x$coordinacion
  cr <- x$correlaciones
  st <- x$estabilizacion
  ru <- x$regla_funcional
  ct <- x$consistencia
  dep <- x$dependencia
  lv5 <- x$evidencia_nivel5

  num(run, "transitions", nrow(x$variaciones))
  num(run, "level4_present", as.integer(x$niveles_actualizados$evidencia_actual[4]))
  num(run, "level4_relation_count", nrow(x$relaciones_nivel4))
  num(run, "level5_present", as.integer(lv5$evidencia_nivel5[1]))
  num(run, "criteria_met", sum(c(lv5$cumple_regla_funcional[1],
                                 lv5$cumple_consistencia[1],
                                 lv5$cumple_dependencia_exploratoria[1])))
  num(run, "criteria_score", lv5$puntaje_criterios[1])
  num(run, "relative_loss_reduction", st$reduccion_loss_rel[1])
  num(run, "relative_gradient_reduction", st$reduccion_grad_norm_rel[1])
  num(run, "relative_eta_change", st$cambio_eta_rel[1])
  num(run, "rule_correlation", ru$correlacion_producto_mejora[1])
  num(run, "improvement_fraction", ru$proporcion_mejora_loss[1])
  num(run, "improved_gradient_decreased_fraction",
      ct$proporcion_loss_mejora_grad_disminuye[1])
  num(run, "eta_nonincreasing_fraction", ct$proporcion_eta_no_aumenta[1])
  num(run, "complete_pattern_fraction", ct$proporcion_patron_completo[1])
  num(run, "regression_r2", dep$r2[1])
  num(run, "regression_slope", dep$pendiente[1])
  num(run, "regression_intercept", dep$intercepto[1])

  txt(run, "run_id", run)
  txt(run, "variable_id", "q-network-parameters")
  txt(run, "dataset_id", "factory-frozen-bellman-probe-v1")
  txt(run, "source_engine", "vmar-mlp-rl")
  txt(run, "stabilization_pattern", st$patron_estabilizacion[1])
  txt(run, "level4_decision", x$decision_dinamica$decision[1])
  txt(run, "level5_decision", x$decision_acoplamiento$decision[1])
  txt(run, "rule_class", ru$tipo_evidencia[1])
  txt(run, "consistency_class", ct$tipo_consistencia[1])
  txt(run, "dependence_class", dep$tipo_dependencia[1])
  txt(run, "coupling_class", lv5$tipo_acoplamiento[1])

  stopifnot(nrow(co) == 3L, nrow(cr) == 3L)
  for (i in 1:3) {
    prefix <- paste0("pair", i - 1L, ".")
    txt(run, paste0(prefix, "first"), co$punto_1[i])
    txt(run, paste0(prefix, "second"), co$punto_2[i])
    num(run, paste0(prefix, "coincidences"), co$coincidencias[i])
    num(run, paste0(prefix, "agreement"), co$proporcion_coincidencia[i])
    num(run, paste0(prefix, "correlation"), cr$correlacion[i])
    txt(run, paste0(prefix, "coordination_class"), co$tipo_coordinacion[i])
    txt(run, paste0(prefix, "correlation_class"), cr$tipo_correlacion[i])
    txt(run, paste0(prefix, "level4_relation"), x$relaciones_nivel4$tipo_relacion[i])
  }
}

expected <- do.call(rbind, result)
if (nrow(expected) != 312L || nrow(actual) != 312L) {
  stop("F5 requiere 6 x 52 registros independientes de ADTR.")
}
key <- function(data) paste(data$scenario, data$metric, sep = "\034")
k_r <- key(expected)
k_c <- key(actual)
if (anyDuplicated(k_r) || anyDuplicated(k_c) ||
    length(setdiff(k_r, k_c)) || length(setdiff(k_c, k_r))) {
  stop("Paridad estructural ADTR-F5 FAIL.")
}
actual <- actual[match(k_r, k_c), , drop = FALSE]
bad_labels <- which(actual$label != expected$label)
if (length(bad_labels)) {
  for (i in head(bad_labels, 8))
    cat("Etiqueta distinta:", expected$scenario[i], expected$metric[i],
        "R=", expected$label[i], "C=", actual$label[i], "\n")
  stop("Paridad textual ADTR-F5 FAIL.")
}
bad_numbers <- integer()
for (i in seq_len(nrow(expected))) {
  r <- expected$value[i]
  c <- actual$value[i]
  if (!nzchar(r) && !nzchar(c)) next
  a <- suppressWarnings(as.numeric(r))
  b <- suppressWarnings(as.numeric(c))
  if (!is.finite(a) || !is.finite(b) ||
      abs(a-b) > 1e-12 + 1e-10 * max(abs(a), abs(b))) {
    bad_numbers <- c(bad_numbers, i)
  }
}
if (length(bad_numbers)) {
  for (i in head(bad_numbers, 8))
    cat("Valor distinto:", expected$scenario[i], expected$metric[i],
        "R=", expected$value[i], "C=", actual$value[i], "\n")
  stop("Paridad numérica ADTR-F5 FAIL.")
}
cat(sprintf(paste0("R-C23 independent ADTR-F5 RL oracle PASS, ",
                   "records=%d, runs=%d, states=%d, ",
                   "source=vmar-mlp-rl/M01, profile=legacy_r_0_1_0\n"),
            nrow(actual), length(scenarios), nrow(learning)))
