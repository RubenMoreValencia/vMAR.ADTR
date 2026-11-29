# Independent F5 RStudio launcher; original ADTR R modules remain external.
stopifnot(file.exists("evidencia/F5/learning_f5.csv"),
          file.exists("evidencia/F5/native_f5.csv"))
cat("Selecciona ADTR.DSNeuralRNAS/R/01_validacion_adtr.R\n")
seleccion_r_f5 <- file.choose()
stopifnot(basename(seleccion_r_f5) == "01_validacion_adtr.R")
raiz_r_f5 <- normalizePath(dirname(dirname(seleccion_r_f5)), mustWork = TRUE)
oraculo_f5 <- normalizePath("reference/oracle_adtr_f5.R", mustWork = TRUE)
aprendizaje_f5 <- normalizePath("evidencia/F5/learning_f5.csv", mustWork = TRUE)
nativo_f5 <- normalizePath("evidencia/F5/native_f5.csv", mustWork = TRUE)
dir.create("evidencia/F5", recursive = TRUE, showWarnings = FALSE)
ejecutable_f5 <- file.path(R.home("bin"), "Rscript")
resultado_f5 <- suppressWarnings(system2(
  command = ejecutable_f5,
  args = shQuote(c(oraculo_f5, raiz_r_f5, aprendizaje_f5, nativo_f5)),
  stdout = TRUE, stderr = TRUE
))
cat(resultado_f5, sep = "\n")
estado_f5 <- attr(resultado_f5, "status")
if (is.null(estado_f5)) estado_f5 <- 0L
cat("\nCodigo de salida:", estado_f5, "\n")
writeLines(resultado_f5, "evidencia/F5/08-paridad-r-c23.log")
writeLines(capture.output(sessionInfo()), "evidencia/F5/09-sesion-r.txt")
if (estado_f5 != 0L) stop("ADTR-F5: el oráculo independiente R-C23 no pasó.")
