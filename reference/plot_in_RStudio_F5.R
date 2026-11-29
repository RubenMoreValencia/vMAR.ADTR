# Four continuous F5 diagnostics, keeping seed-level paths visible.
archivo_f5 <- "evidencia/F5/monitor_f5.csv"
stopifnot(file.exists(archivo_f5))
monitor_f5 <- utils::read.csv(archivo_f5, stringsAsFactors = FALSE)
stopifnot(nrow(monitor_f5) == 150L,
          all(monitor_f5$target_period %in% c(2L, 8L)))
dir.create("evidencia/F5", recursive = TRUE, showWarnings = FALSE)
figura_f5 <- "evidencia/F5/11-dinamica-adtr-rl.png"
grDevices::png(figura_f5, width = 1700, height = 1100, res = 150)
old_par <- graphics::par(mfrow = c(2, 2), mar = c(4.2, 4.5, 3.2, 1.4))
variables_f5 <- c("probe_loss", "grad_norm", "heldout_td_rmse",
                  "greedy_action0_fraction")
titulos_f5 <- c("Pérdida del banco fijo (C23)",
                "Norma real de gradiente (C23)",
                "TD-RMSE fijo (no es gradiente)",
                "Preferencia greedy por acción 0")
colores_f5 <- c("2" = "#16689B", "8" = "#BB5B24")
for (j in seq_along(variables_f5)) {
  variable <- variables_f5[j]
  valores <- monitor_f5[[variable]]
  graphics::plot(NA, xlim = range(monitor_f5$k), ylim = range(valores),
                 xlab = "Actualización confirmada k", ylab = variable,
                 main = titulos_f5[j])
  for (period in c(2L, 8L)) {
    for (seed in c(21L, 37L, 51L)) {
      a <- monitor_f5[monitor_f5$target_period == period &
                      monitor_f5$seed == seed, , drop = FALSE]
      graphics::lines(a$k, a[[variable]], col = grDevices::adjustcolor(
        colores_f5[as.character(period)], alpha.f = 0.30), lwd = 1)
    }
    b <- stats::aggregate(monitor_f5[[variable]],
       by = list(k = monitor_f5$k, period = monitor_f5$target_period),
       FUN = mean)
    b <- b[b$period == period, , drop = FALSE]
    graphics::lines(b$k, b$x, col = colores_f5[as.character(period)], lwd = 2.5)
  }
  graphics::legend("topright", legend = c("objetivo 2 actualizaciones", "objetivo 8 actualizaciones"),
                   col = colores_f5, lwd = 2.5, cex = 0.78, bty = "n")
}
graphics::par(old_par)
grDevices::dev.off()
cat("Figura disponible:", figura_f5, "\n")
