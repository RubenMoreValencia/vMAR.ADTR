# Integration smoke test, NOT an independent mathematical oracle.
source("interfaces/R/adtr_scientific.R",encoding="UTF-8")
c <- adtr_consumer()
f <- "evidencia/F9_Final/extended/linux-final"
a <- file.path(f,"equdif_rl.adtrar"); n <- file.path(f,"ecosystem.adtrnw")
s <- c$archive_summary(a,a);stopifnot(s[["records"]]==285,s[["edges"]]==48,s[["T_lower"]]==1)
s <- c$network_summary(n);stopifnot(s[["archives"]]==4,s[["nodes"]]==210,s[["relations"]]==198,s[["evidence"]]==566)
refs <- c("controlled","forced_rollout","meta_adaptive","xy_v1")
funcs <- strsplit("loss gradient_norm energy_proxy state q_scores action next_state reward theta meta_event eta_proposed eta_applied centroid calibration query decision"," ")[[1]]
m <- c$network_maturity(n,refs,funcs,n);stopifnot(abs(m[["I_lower"]]-49/144)<1e-12,abs(m[["I_upper"]]-97/144)<1e-12)
stopifnot(any(grepl("generalized_trajectory_v1",c$archive_records(a),fixed=TRUE)),any(grepl("relational_network_v1",c$network_records(n),fixed=TRUE)))
cat("ADTR-F10 R native consumer PASS\n")
