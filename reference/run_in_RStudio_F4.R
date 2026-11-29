# F4 independent integration oracle; original ADTR R project can be elsewhere.
stopifnot(file.exists("evidencia/F4/learning_f4.csv"),
          file.exists("evidencia/F4/native_f4.csv"))
cat("Selecciona ADTR.DSNeuralRNAS/R/01_validacion_adtr.R\n")
seleccion_r_f4 <- file.choose()
stopifnot(basename(seleccion_r_f4) == "01_validacion_adtr.R")
raiz_r_f4 <- normalizePath(dirname(dirname(seleccion_r_f4)), mustWork = TRUE)
oraculo_f4 <- normalizePath("reference/oracle_adtr_f4.R", mustWork = TRUE)
aprendizaje_f4 <- normalizePath("evidencia/F4/learning_f4.csv", mustWork = TRUE)
nativo_f4 <- normalizePath("evidencia/F4/native_f4.csv", mustWork = TRUE)
dir.create("evidencia/F4", recursive = TRUE, showWarnings = FALSE)
ejecutable_f4 <- file.path(R.home("bin"), "Rscript")
resultado_f4 <- suppressWarnings(system2(
  command = ejecutable_f4,
  args = shQuote(c(oraculo_f4, raiz_r_f4, aprendizaje_f4, nativo_f4)),
  stdout = TRUE, stderr = TRUE
))
cat(resultado_f4, sep = "\n")
estado_f4 <- attr(resultado_f4, "status")
if (is.null(estado_f4)) estado_f4 <- 0L
cat("\nCodigo de salida:", estado_f4, "\n")
writeLines(resultado_f4, "evidencia/F4/08-paridad-r-c23.log")
writeLines(capture.output(sessionInfo()), "evidencia/F4/09-sesion-r.txt")
if (estado_f4 != 0L) stop("ADTR-F4: el oráculo de integración R-C23 no pasó.")
