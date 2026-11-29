#!/usr/bin/env Rscript
# Independent ADTR-F2 R-C23 oracle. Source ONLY the original external
# ADTR.DSNeuralRNAS/R/*.R modules, never a C-translated implementation.
# Usage: Rscript reference/oracle_adtr_f2.R /path/ADTR.DSNeuralRNAS \
#        build/adtr_f2_c.csv [evidencia/F2/05-referencia-r.csv]

args <- commandArgs(trailingOnly = TRUE)
if (length(args) < 2L || length(args) > 3L) {
  stop("Usage: oracle_adtr_f2.R ORIGINAL_R_ROOT C_RESULT.csv [R_REFERENCE.csv]", call. = FALSE)
}

original_root <- normalizePath(args[[1L]], mustWork = TRUE)
if (file.exists(original_root) && !dir.exists(original_root)) {
  original_root <- dirname(dirname(original_root))
}
csv_c <- normalizePath(args[[2L]], mustWork = TRUE)
files <- sprintf("R/%02d_%s_adtr.R", 1:8, c(
  "validacion", "inspeccion_puntos", "matrices", "transformaciones",
  "metricas", "conjuntos", "redes", "ecosistema"
))
full_paths <- file.path(original_root, files)
if (!all(file.exists(full_paths))) {
  stop("Faltan módulos del proyecto R original: ",
       paste(files[!file.exists(full_paths)], collapse = ", "), call. = FALSE)
}

# A dedicated environment prevents accidental dependence on similarly named
# objects in an RStudio global session. The original functions remain intact.
oracle <- new.env(parent = baseenv())
for (f in full_paths) source(f, local = oracle, encoding = "UTF-8", echo = FALSE)

# Exactly the independent demonstrator described by original R script 11;
# matrices and classifications are created by original R functions below.
ajuste_demo <- list(
  unidad = list(variable_objetivo = "y", entradas = c("x1", "x2"), modelo = "mlp_simple"),
  preparado = data.frame(
    x1 = c(0.10, 0.20, 0.35),
    x2 = c(0.40, 0.30, 0.15),
    y = c(0.50, 0.60, 0.70)
  ),
  prediccion = c(0.48, 0.62, 0.69),
  trayectoria = data.frame(
    iter = 1:5,
    loss = c(0.120, 0.080, 0.050, 0.030, 0.020),
    grad_norm = c(0.90, 0.65, 0.40, 0.22, 0.10),
    eta = c(0.10, 0.10, 0.08, 0.08, 0.05)
  ),
  metricas = list(loss_inicial = 0.120, loss_final = 0.020, reduccion_rel = 0.8333)
)

coll <- oracle$construir_matrices_desde_objeto_adtr(ajuste_demo, "ajuste_demo")
point_names <- unique(coll$punto)
if (nrow(coll) != 14L || length(point_names) != 4L) {
  stop("El escenario del oráculo R original cambió (esperados 14 registros y 4 puntos).")
}

rows <- list()
add <- function(section, point = "", origin = "", destination = "",
                metric, value = "", label = "") {
  rows[[length(rows) + 1L]] <<- data.frame(
    section = as.character(section), point = as.character(point),
    origin = as.character(origin), destination = as.character(destination),
    metric = as.character(metric), value = as.character(value),
    label = as.character(label), stringsAsFactors = FALSE
  )
}

add("summary", metric = "projection_count", value = nrow(coll))
add("summary", metric = "point_count", value = length(point_names))
add("summary", metric = "edge_count", value = length(point_names) * (length(point_names) - 1L))

for (p in point_names) {
  m <- coll[coll$punto == p, , drop = FALSE]
  columns <- c(
    system = "sistema", representation = "representacion", role = "rol",
    # 'function' is a reserved R keyword: keep it quoted as a record key.
    "function" = "funcion", nature = "naturaleza",
    source = "fuente_programatica", observation = "observacion"
  )
  for (i in seq_len(nrow(m))) {
    for (metric_name in names(columns)) {
      add("M", p, i, "", metric_name, "", m[[columns[[metric_name]]]][i])
    }
  }

  pm <- oracle$calcular_metricas_referenciales_adtr(m)
  km <- oracle$construir_matriz_transformaciones_adtr(m)
  tm <- oracle$calcular_metricas_transformacionales_adtr(km)

  add("M_metrics", p, metric = "rows", value = pm$filas_matriz)
  add("M_metrics", p, metric = "coverage", value = pm$cobertura_referencial)
  add("M_metrics", p, metric = "representations", value = pm$diversidad_representaciones)
  add("M_metrics", p, metric = "roles", value = pm$diversidad_roles)
  add("M_metrics", p, metric = "functions", value = pm$diversidad_funcional)
  add("M_metrics", p, metric = "natures", value = pm$diversidad_naturalezas)
  add("M_metrics", p, metric = "traceability", value = pm$indice_trazabilidad)

  add("K_metrics", p, metric = "total", value = nrow(km))
  classes <- c(
    "equivalencia_fuerte", "equivalencia_parcial", "equivalencia_parcial_inversa",
    "complementariedad", "no_reducibilidad", "no_reducibilidad_inversa",
    "emergencia_funcional", "relacion_indeterminada"
  )
  for (cl in classes) {
    total_cl <- sum(km$tipo_transformacion == cl)
    add("K_metrics", p, metric = paste0("count_", cl), value = total_cl)
    add("K_metrics", p, metric = paste0("index_", cl), value = total_cl / nrow(km))
  }
  add("K_metrics", p, metric = "index_equivalencia_parcial_total",
      value = tm$indice_equivalencia_parcial_total)
  add("K_metrics", p, metric = "index_no_reducibilidad_total",
      value = tm$indice_no_reducibilidad_total)

  integrated <- oracle$integrar_metricas_adtr(pm, tm)
  complexity <- oracle$calcular_indice_complejidad_adtr(integrated)
  add("I", p, metric = "complejidad_punto", value = complexity$indice_complejidad_adtr)

  pairs <- expand.grid(origen = seq_len(nrow(m)), destino = seq_len(nrow(m)))
  pairs <- pairs[pairs$origen != pairs$destino, , drop = FALSE]
  stopifnot(nrow(pairs) == nrow(km))
  for (i in seq_len(nrow(km))) {
    add("K", p, pairs$origen[i], pairs$destino[i],
        "class", "", km$tipo_transformacion[i])
    add("K", p, pairs$origen[i], pairs$destino[i],
        "justification", "", km$justificacion[i])
  }
}

pm_all <- oracle$calcular_metricas_por_punto_adtr(coll)
relations <- oracle$construir_relaciones_puntos_adtr(coll)
nodes <- oracle$construir_nodos_adtr(coll, pm_all)
edges <- oracle$construir_aristas_adtr(relations)
gm_all <- oracle$calcular_metricas_red_adtr(nodes, edges)
stopifnot(nrow(nodes) == 4L, nrow(edges) == 12L)

for (p in point_names) {
  node <- nodes[nodes$id == p, , drop = FALSE]
  gm <- gm_all[gm_all$punto == p, , drop = FALSE]
  stopifnot(nrow(node) == 1L, nrow(gm) == 1L)
  add("G_node", p, metric = "type", label = node$tipo_punto)
  mapped <- c(
    in_degree = "grado_entrada", out_degree = "grado_salida",
    degree = "grado_total", in_weight = "peso_entrada",
    out_weight = "peso_salida", weight = "peso_total",
    degree_centrality = "centralidad_grado", weight_centrality = "centralidad_peso"
  )
  for (metric_name in names(mapped)) {
    add("G_node", p, metric = metric_name, value = gm[[mapped[[metric_name]]]])
  }
}
for (i in seq_len(nrow(edges))) {
  add("G_edge", origin = edges$from[i], destination = edges$to[i],
      metric = "type", label = edges$tipo_relacion[i])
  add("G_edge", origin = edges$from[i], destination = edges$to[i],
      metric = "weight", value = edges$peso[i])
}

expected <- do.call(rbind, rows)
if (nrow(expected) != 345L) {
  stop("El banco de registros R cambió: se esperaban 345 registros en el perfil histórico.")
}
actual <- utils::read.csv(csv_c, header = TRUE, colClasses = rep("character", 7L),
                          na.strings = character(0), check.names = FALSE,
                          fileEncoding = "UTF-8", stringsAsFactors = FALSE)
stopifnot(identical(names(actual), names(expected)))

key <- function(x) do.call(paste, c(x[c(
  "section", "point", "origin", "destination", "metric"
)], sep = "\034"))
ref_keys <- key(expected)
c_keys <- key(actual)
if (anyDuplicated(ref_keys) || anyDuplicated(c_keys)) {
  stop("El oráculo encontró claves duplicadas en los registros.")
}
missing_c <- setdiff(ref_keys, c_keys)
unexpected_c <- setdiff(c_keys, ref_keys)
if (length(missing_c) || length(unexpected_c)) {
  cat("Filas faltantes desde C:", length(missing_c), "\n")
  cat("Filas adicionales desde C:", length(unexpected_c), "\n")
  if (length(missing_c)) print(utils::head(missing_c, 8L))
  if (length(unexpected_c)) print(utils::head(unexpected_c, 8L))
  stop("Paridad estructural R-C23 FALLÓ.", call. = FALSE)
}

actual <- actual[match(ref_keys, c_keys), , drop = FALSE]
bad_label <- which(actual$label != expected$label)
if (length(bad_label)) {
  for (i in head(bad_label, 8L)) {
    cat("Texto distinto:", expected$section[i], expected$point[i],
        expected$metric[i], "esperado:", expected$label[i],
        "recibido:", actual$label[i], "\n")
  }
  stop("Paridad categórica/textual R-C23 FALLÓ.", call. = FALSE)
}

bad_number <- integer()
for (i in seq_len(nrow(expected))) {
  ra <- expected$value[i]
  cb <- actual$value[i]
  if (!nzchar(ra) && !nzchar(cb)) next
  a <- suppressWarnings(as.numeric(ra))
  b <- suppressWarnings(as.numeric(cb))
  if (!is.finite(a) || !is.finite(b) ||
      abs(a - b) > (1e-12 + 1e-10 * max(abs(a), abs(b)))) {
    bad_number <- c(bad_number, i)
  }
}
if (length(bad_number)) {
  for (i in head(bad_number, 8L)) {
    cat("Número distinto:", expected$section[i], expected$point[i],
        expected$metric[i], "R=", expected$value[i], "C=", actual$value[i], "\n")
  }
  stop("Paridad numérica R-C23 FALLÓ.", call. = FALSE)
}

if (length(args) == 3L) {
  output <- args[[3L]]
  dir.create(dirname(output), recursive = TRUE, showWarnings = FALSE)
  utils::write.csv(expected, output, row.names = FALSE, na = "")
}
cat(sprintf(
  "R-C23 independent ADTR-F2 oracle PASS, records=%d, points=%d, projections=%d, K(y)=20, edges=%d, profile=legacy_r_0_1_0\n",
  nrow(expected), length(point_names), nrow(coll), nrow(edges)
))
