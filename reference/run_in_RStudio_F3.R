# ADTR-F3. Run from the vMAR.ADTR project root in RStudio.
# The original R implementation is selected independently from this bundle.
stopifnot(file.exists("build/adtr_f3_c.csv"))
cat("Selecciona ADTR.DSNeuralRNAS/R/01_validacion_adtr.R\n")
seleccion_r_f3 <- file.choose()
stopifnot(basename(seleccion_r_f3) == "01_validacion_adtr.R")
raiz_r_f3 <- normalizePath(dirname(dirname(seleccion_r_f3)), mustWork = TRUE)

oraculo_f3 <- normalizePath("reference/oracle_adtr_f3.R", mustWork = TRUE)
csv_c_f3 <- normalizePath("build/adtr_f3_c.csv", mustWork = TRUE)
dir.create("evidencia/F3", recursive = TRUE, showWarnings = FALSE)
csv_r_f3 <- file.path(getwd(), "evidencia/F3/05-referencia-r.csv")
ejecutable_f3 <- file.path(R.home("bin"), "Rscript")
resultado_f3 <- suppressWarnings(system2(
  command = ejecutable_f3,
  args = shQuote(c(oraculo_f3, raiz_r_f3, csv_c_f3, csv_r_f3)),
  stdout = TRUE, stderr = TRUE
))
cat(resultado_f3, sep = "\n")
estado_f3 <- attr(resultado_f3, "status")
if (is.null(estado_f3)) estado_f3 <- 0L
cat("\nCodigo de salida:", estado_f3, "\n")
writeLines(resultado_f3, "evidencia/F3/06-paridad-r-c23.log")
writeLines(capture.output(sessionInfo()), "evidencia/F3/07-sesion-r.txt")
if (estado_f3 != 0L) stop("ADTR-F3: el oráculo independiente R-C23 no pasó.")
