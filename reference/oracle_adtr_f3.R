#!/usr/bin/env Rscript
# ADTR-F3 independent oracle: original R/01 through R/09 vs C23 CSV.
# Usage: Rscript reference/oracle_adtr_f3.R ORIGINAL_R_ROOT \
#          build/adtr_f3_c.csv [evidencia/F3/05-referencia-r.csv]
args <- commandArgs(trailingOnly = TRUE)
if (length(args) < 2L || length(args) > 3L) {
  stop("Usage: oracle_adtr_f3.R ORIGINAL_R_ROOT C_CSV [R_REFERENCE.csv]", call. = FALSE)
}
original_root <- normalizePath(args[[1L]], mustWork = TRUE)
if (file.exists(original_root) && !dir.exists(original_root)) {
  original_root <- dirname(dirname(original_root))
}
csv_c <- normalizePath(args[[2L]], mustWork = TRUE)
files <- sprintf("R/%02d_%s_adtr.R", 1:9, c(
  "validacion", "inspeccion_puntos", "matrices", "transformaciones", "metricas",
  "conjuntos", "redes", "ecosistema", "dinamica_acoplamiento"
))
paths <- file.path(original_root, files)
if (!all(file.exists(paths))) {
  stop("Faltan módulos R originales: ", paste(files[!file.exists(paths)], collapse = ", "))
}
oracle <- new.env(parent = baseenv())
for (f in paths) source(f, local = oracle, encoding = "UTF-8", echo = FALSE)

# Reconstruct all cases independently from the legacy R implementation.
cases <- list(
  original = data.frame(
    iter = 1:5,
    loss = c(.120, .080, .050, .030, .020),
    grad_norm = c(.90, .65, .40, .22, .10),
    eta = c(.10, .10, .08, .08, .05)
  ),
  oscilacion = data.frame(
    iter = 1:6,
    loss = c(.120, .090, .110, .080, .060, .055),
    grad_norm = c(.90, .65, .68, .52, .40, .34),
    eta = c(.10, .09, .11, .08, .08, .05)
  ),
  corto_constante = data.frame(
    iter = 1:4,
    loss = rep(.120, 4), grad_norm = rep(.90, 4), eta = rep(.10, 4)
  )
)

rows <- list()
add <- function(section, scenario, origin = "", destination = "", metric,
                value = "", label = "") {
  rows[[length(rows) + 1L]] <<- data.frame(
    section = as.character(section), scenario = as.character(scenario),
    origin = as.character(origin), destination = as.character(destination),
    metric = as.character(metric), value = as.character(value),
    label = as.character(label), stringsAsFactors = FALSE
  )
}
num <- function(s, c, m, x, origin = "", destination = "") {
  add(s, c, origin, destination, m,
      if (length(x) == 0L || is.na(x)) "" else x)
}
txt <- function(s, c, m, x, origin = "", destination = "") {
  add(s, c, origin, destination, m, "", x)
}

for (scenario in names(cases)) {
  trace <- cases[[scenario]]
  a <- oracle$analizar_dinamica_acoplamiento_adtr(trace)
  v <- a$variaciones
  t <- a$tabla_acoplamiento
  co <- a$coordinacion
  cr <- a$correlaciones
  st <- a$estabilizacion
  ru <- a$regla_funcional
  ct <- a$consistencia
  dep <- a$dependencia
  lv5 <- a$evidencia_nivel5

  stopifnot(nrow(v) == nrow(trace) - 1L, nrow(co) == 3L,
            nrow(cr) == 3L, nrow(t) == nrow(v))
  num("summary", scenario, "transitions", nrow(v))
  for (i in seq_len(nrow(v))) {
    num("T", scenario, "iteration", v$iter[i], i)
    num("T", scenario, "delta_loss", v$delta_loss[i], i)
    num("T", scenario, "delta_grad_norm", v$delta_grad_norm[i], i)
    num("T", scenario, "delta_eta", v$delta_eta[i], i)
    num("T", scenario, "improvement_loss", t$mejora_loss[i], i)
    num("T", scenario, "previous_eta_gradient_product", t$producto_eta_grad_prev[i], i)
    txt("T", scenario, "direction_loss", v$direccion_loss[i], i)
    txt("T", scenario, "direction_grad_norm", v$direccion_grad_norm[i], i)
    txt("T", scenario, "direction_eta", v$direccion_eta[i], i)
    txt("T", scenario, "direction_improvement", t$direccion_mejora_loss[i], i)
  }
  for (i in seq_len(nrow(co))) {
    p1 <- co$punto_1[i]
    p2 <- co$punto_2[i]
    num("pair", scenario, "coincidences", co$coincidencias[i], p1, p2)
    num("pair", scenario, "agreement", co$proporcion_coincidencia[i], p1, p2)
    txt("pair", scenario, "coordination_class", co$tipo_coordinacion[i], p1, p2)
    num("pair", scenario, "correlation", cr$correlacion[i], p1, p2)
    txt("pair", scenario, "correlation_class", cr$tipo_correlacion[i], p1, p2)
    txt("pair", scenario, "level4_relation", a$relaciones_nivel4$tipo_relacion[i], p1, p2)
  }
  num("stabilization", scenario, "relative_loss_reduction", st$reduccion_loss_rel[1])
  num("stabilization", scenario, "relative_gradient_reduction", st$reduccion_grad_norm_rel[1])
  num("stabilization", scenario, "relative_eta_change", st$cambio_eta_rel[1])
  txt("stabilization", scenario, "pattern", st$patron_estabilizacion[1])

  num("level4", scenario, "relation_count", nrow(a$relaciones_nivel4))
  num("level4", scenario, "present", as.integer(a$niveles_actualizados$evidencia_actual[4]))
  txt("level4", scenario, "decision", a$decision_dinamica$decision[1])

  num("rule", scenario, "correlation", ru$correlacion_producto_mejora[1])
  txt("rule", scenario, "class", ru$tipo_evidencia[1])
  num("rule", scenario, "improvement_fraction", ru$proporcion_mejora_loss[1])

  num("consistency", scenario, "improved_gradient_decreased",
      ct$transiciones_loss_mejora_grad_disminuye[1])
  num("consistency", scenario, "eta_nonincreasing",
      ct$transiciones_con_eta_no_aumenta[1])
  num("consistency", scenario, "complete_pattern",
      ct$transiciones_patron_completo[1])
  num("consistency", scenario, "improved_gradient_decreased_fraction",
      ct$proporcion_loss_mejora_grad_disminuye[1])
  num("consistency", scenario, "eta_nonincreasing_fraction",
      ct$proporcion_eta_no_aumenta[1])
  num("consistency", scenario, "complete_pattern_fraction",
      ct$proporcion_patron_completo[1])
  txt("consistency", scenario, "class", ct$tipo_consistencia[1])

  num("regression", scenario, "r2", dep$r2[1])
  num("regression", scenario, "slope", dep$pendiente[1])
  num("regression", scenario, "intercept", dep$intercepto[1])
  txt("regression", scenario, "class", dep$tipo_dependencia[1])

  criteria_met <- sum(c(lv5$cumple_regla_funcional[1],
                        lv5$cumple_consistencia[1],
                        lv5$cumple_dependencia_exploratoria[1]))
  num("level5", scenario, "criteria_met", criteria_met)
  num("level5", scenario, "score", lv5$puntaje_criterios[1])
  num("level5", scenario, "present", as.integer(lv5$evidencia_nivel5[1]))
  txt("level5", scenario, "coupling_class", lv5$tipo_acoplamiento[1])
  txt("level5", scenario, "decision", a$decision_acoplamiento$decision[1])
}

expected <- do.call(rbind, rows)
if (nrow(expected) != 255L) stop("El banco R original cambió: se esperaban 255 registros.")
actual <- utils::read.csv(csv_c, header = TRUE, colClasses = rep("character", 7L),
                          na.strings = character(0), check.names = FALSE,
                          fileEncoding = "UTF-8", stringsAsFactors = FALSE)
stopifnot(identical(names(expected), names(actual)))
key <- function(x) do.call(paste, c(x[c(
  "section", "scenario", "origin", "destination", "metric"
)], sep = "\034"))
ref_keys <- key(expected)
c_keys <- key(actual)
if (anyDuplicated(ref_keys) || anyDuplicated(c_keys)) {
  stop("Claves duplicadas en el banco de comparación ADTR-F3.")
}
missing <- setdiff(ref_keys, c_keys)
unexpected <- setdiff(c_keys, ref_keys)
if (length(missing) || length(unexpected)) {
  cat("Claves faltantes:", length(missing), " adicionales:", length(unexpected), "\n")
  if (length(missing)) print(utils::head(missing))
  if (length(unexpected)) print(utils::head(unexpected))
  stop("Paridad estructural ADTR-F3 FAIL.")
}
actual <- actual[match(ref_keys, c_keys), , drop = FALSE]
bad_label <- which(actual$label != expected$label)
if (length(bad_label)) {
  for (i in head(bad_label, 10))
    cat("Etiqueta distinta:", expected$scenario[i], expected$metric[i],
        "R=", expected$label[i], "C=", actual$label[i], "\n")
  stop("Paridad textual ADTR-F3 FAIL.")
}
bad_numeric <- integer()
for (i in seq_len(nrow(expected))) {
  x <- expected$value[i]
  y <- actual$value[i]
  if (!nzchar(x) && !nzchar(y)) next
  a <- suppressWarnings(as.numeric(x))
  b <- suppressWarnings(as.numeric(y))
  if (!is.finite(a) || !is.finite(b) ||
      abs(a-b) > 1e-12 + 1e-10 * max(abs(a), abs(b))) {
    bad_numeric <- c(bad_numeric, i)
  }
}
if (length(bad_numeric)) {
  for (i in head(bad_numeric, 10))
    cat("Valor distinto:", expected$scenario[i], expected$metric[i],
        "R=", expected$value[i], "C=", actual$value[i], "\n")
  stop("Paridad numérica ADTR-F3 FAIL.")
}
if (length(args) == 3L) {
  dir.create(dirname(args[[3L]]), recursive = TRUE, showWarnings = FALSE)
  utils::write.csv(expected, args[[3L]], row.names = FALSE, na = "")
}
cat(sprintf("R-C23 independent ADTR-F3 oracle PASS, records=%d, scenarios=%d, profile=legacy_r_0_1_0, level4+level5=observational\n",
            nrow(expected), length(cases)))
