# Optional visualization after running the R-C23 oracle. Base R only.
stopifnot(file.exists("build/adtr_f3_c.csv"))
datos_f3 <- utils::read.csv("build/adtr_f3_c.csv", stringsAsFactors = FALSE)
datos_f3 <- datos_f3[datos_f3$scenario == "original" & datos_f3$section == "T", ]
obtener <- function(m) {
  s <- datos_f3[datos_f3$metric == m, c("origin", "value")]
  s <- s[order(as.integer(s$origin)), ]
  as.numeric(s$value)
}
delta_loss <- obtener("delta_loss")
delta_grad <- obtener("delta_grad_norm")
delta_eta <- obtener("delta_eta")
mejora <- obtener("improvement_loss")
producto <- obtener("previous_eta_gradient_product")
iteraciones <- obtener("iteration")
stopifnot(length(iteraciones) == 4L)
dir.create("evidencia/F3", recursive = TRUE, showWarnings = FALSE)
grDevices::png("evidencia/F3/08-dinamica-adtr.png", width = 1200, height = 880, res = 125)
graphics::par(mfrow = c(2, 2), mar = c(4.4, 4.5, 3, 1.4))
graphics::plot(iteraciones, delta_loss, type = "b", pch = 19, col = "#205c90",
               xlab = "Iteración", ylab = "Cambio de pérdida", main = "Variación de loss")
graphics::abline(h = 0, lty = 2, col = "grey60")
graphics::plot(iteraciones, delta_grad, type = "b", pch = 19, col = "#a45b27",
               xlab = "Iteración", ylab = "Cambio de gradiente", main = "Variación de grad_norm")
graphics::abline(h = 0, lty = 2, col = "grey60")
graphics::plot(iteraciones, delta_eta, type = "b", pch = 19, col = "#268477",
               xlab = "Iteración", ylab = "Cambio de eta", main = "Variación de eta")
graphics::abline(h = 0, lty = 2, col = "grey60")
graphics::plot(producto, mejora, type = "b", pch = 19, col = "#854e9a",
               xlab = "eta previa × gradiente previo", ylab = "Mejora de pérdida",
               main = "Acoplamiento interpretado")
grDevices::dev.off()
cat("Figura disponible: evidencia/F3/08-dinamica-adtr.png\n")
