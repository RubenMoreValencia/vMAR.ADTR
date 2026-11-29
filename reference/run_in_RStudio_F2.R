# ADTR-F2: run from the vMAR.ADTR project directory in RStudio.
# The ORIGINAL R library must be selected separately; the C bundle does not
# contain a copy of the ADTR.DSNeuralRNAS/R functions.

stopifnot(file.exists("build/adtr_f2_c.csv"))

cat("Selecciona ADTR.DSNeuralRNAS/R/01_validacion_adtr.R\n")
seleccion_r <- file.choose()
stopifnot(basename(seleccion_r) == "01_validacion_adtr.R")
raiz_r <- normalizePath(dirname(dirname(seleccion_r)), mustWork = TRUE)

oraculo <- normalizePath("reference/oracle_adtr_f2.R", mustWork = TRUE)
salida_c <- normalizePath("build/adtr_f2_c.csv", mustWork = TRUE)
dir.create("evidencia/F2", recursive = TRUE, showWarnings = FALSE)
csv_r <- file.path(getwd(), "evidencia/F2/05-referencia-r.csv")

ejecutable <- file.path(R.home("bin"), "Rscript")
resultado <- suppressWarnings(system2(
  command = ejecutable,
  args = shQuote(c(oraculo, raiz_r, salida_c, csv_r)),
  stdout = TRUE,
  stderr = TRUE
))
cat(resultado, sep = "\n")
estado <- attr(resultado, "status")
if (is.null(estado)) estado <- 0L
cat("\nCodigo de salida:", estado, "\n")

writeLines(resultado, "evidencia/F2/06-paridad-r-c23.log")
writeLines(capture.output(sessionInfo()), "evidencia/F2/07-sesion-r.txt")
if (estado != 0L) stop("ADTR-F2: el oráculo independiente R-C23 no pasó.")
