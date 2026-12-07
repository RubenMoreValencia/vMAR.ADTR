# Independent reference: six structural trace dimensions and F6 interval bridge.
# Counts and states specified independently from C23 output.
ref <- function(case, lo, hi) {
  a <- !is.na(lo); n <- sum(lo[a]==hi[a]); L <- mean(lo[a]); U <- mean(hi[a])
  r <- data.frame(case=case)
  for(i in seq_len(6)) { r[[paste0('l',i-1)]] <- lo[i]; r[[paste0('u',i-1)]] <- hi[i] }
  r$lower <- L; r$upper <- U; r$coverage <- n/sum(a); r$applicable <- sum(a); r$identified <- n
  # Independent fixed F6 values: DR=.5, DF=.4, CG=.5, ED=.2, RM=.3
  r$maturity_lower <- (L+.5+.4+.5+.2-.3)/6
  r$maturity_upper <- (U+.5+.4+.5+.2-.3)/6
  r
}
l <- c(3/4,2/3,1/3,3/4,1/4,0); u <- c(3/4,2/3,2/3,3/4,1/4,1)
expected <- do.call(rbind,list(ref('partial',l,u),ref('recovered',replace(l,6,1),u),ref('different',l,replace(u,6,0)),ref('not_required',c(.75,NA,NA,.75,.25,1),c(.75,NA,NA,.75,.25,1)),ref('declared_only',c(1,1,0,1,1,1),rep(1,6)),ref('declared_no_recovery',c(1,1,0,1,1,0),rep(1,6)),ref('all_verified',rep(1,6),rep(1,6)),ref('verified_no_recovery',c(1,1,1,1,1,0),rep(1,6))))
exe <- Sys.getenv('ADTR_F7_FINAL_EXE','build-f7-final/test_trajectory_archive')
stopifnot(file.exists(exe)); raw <- system2(exe,'--csv',stdout=TRUE); stopifnot(is.null(attr(raw,'status')))
actual <- read.csv(text=paste(raw,collapse='\n'),na.strings=c('nan','NaN','NA'))
stopifnot(identical(names(expected),names(actual)),!anyDuplicated(actual$case),setequal(expected$case,actual$case))
actual <- actual[match(expected$case,actual$case),]
for(k in setdiff(names(expected),'case')) { x<-actual[[k]]; y<-expected[[k]]; stopifnot(identical(is.na(x),is.na(y)),all(abs(x[!is.na(y)]-y[!is.na(y)])<1e-10)) }
dir.create('evidencia/F7_Final',recursive=TRUE,showWarnings=FALSE)
write.csv(expected,'evidencia/F7_Final/R_reference.csv',row.names=FALSE)
write.csv(actual,'evidencia/F7_Final/R_comparison.csv',row.names=FALSE)
capture.output(sessionInfo(),file='evidencia/F7_Final/R_session.txt')
cat('ADTR-F7-Final R-C23 PASS:',nrow(expected),'scenarios,',nrow(expected)*(ncol(expected)-1),'fields\n')
