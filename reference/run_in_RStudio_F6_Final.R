# Independent mathematical reference for the proposed interval profile.
# Run from project root. First reproduce the original R/08 oracle.
source('reference/run_in_RStudio_F6.R', encoding='UTF-8')
exe <- Sys.getenv('ADTR_F6_SCIENCE_EXE','build-f6/test_maturity_science')
stopifnot(file.exists(exe))
raw <- system2(exe,'--csv',stdout=TRUE)
stopifnot(is.null(attr(raw,'status')))
actual <- read.csv(text=paste(raw,collapse='\n'),na.strings=c('nan','NaN','NA'))
base <- c(.6,.5,.4,.5,.2,.3)
ref <- function(id,x=base,w=rep(1,6),omit=integer(),unknown=integer()) {
  a <- setdiff(seq_len(6),omit); known <- setdiff(a,unknown)
  w <- w/sum(w[a]); w[omit] <- 0
  sign <- c(rep(1,5),-1)
  v <- sum(w[known]*sign[known]*x[known])
  lo <- v-sum(w[intersect(unknown,6)])
  hi <- v+sum(w[intersect(unknown,1:5)])
  exact <- !any(w[unknown]>0)
  data.frame(case=id,lower=lo,upper=hi,score=if(exact)v else NA_real_,coverage=length(known)/length(a),weighted_coverage=sum(w[known]),identified=as.integer(exact),applicable=length(a),observed=length(known))
}
expected <- do.call(rbind,list(ref('baseline'),ref('trace_improved',replace(base,1,.9)),ref('dynamic_improved',replace(base,5,.8)),ref('risk_increased',replace(base,6,.9)),ref('unknown_risk',unknown=6),ref('unknown_dynamic',unknown=5),ref('not_applicable_dynamic',omit=5),ref('weighted',w=c(3,1,1,1,1,2)),ref('unknown_zero_weight',w=c(1,1,1,1,0,1),unknown=5),ref('all_unknown',unknown=1:6),ref('negative_score',c(0,0,0,0,0,1)),ref('not_met',replace(base,5,0))))
stopifnot(!anyDuplicated(actual$case),setequal(actual$case,expected$case))
actual <- actual[match(expected$case,actual$case),]
for (col in setdiff(names(expected),'case')) {
  a <- actual[[col]]; b <- expected[[col]]
  stopifnot(identical(is.na(a),is.na(b)),all(abs(a[!is.na(b)]-b[!is.na(b)])<1e-10))
}
dir.create('evidencia/F6_Final',recursive=TRUE,showWarnings=FALSE)
write.csv(expected,'evidencia/F6_Final/R_science_reference.csv',row.names=FALSE)
write.csv(actual,'evidencia/F6_Final/R_science_comparison.csv',row.names=FALSE)
capture.output(sessionInfo(),file='evidencia/F6_Final/R_session.txt')
cat('ADTR-F6-Final scientific R-C23 PASS:',nrow(expected),'scenarios\n')
