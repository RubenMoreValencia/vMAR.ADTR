# Independent reference: explicit fixture graph, transitive closure by matrix
# multiplication, provenance and artifact labels defined from fixture conditions.
# Does not source the C23 results when computing expectations.
ids <- letters[1:8]
parents <- list(a=character(),b='a',c='a',d=c('b','c'),e='d',f='e',g=character(),h=character())
A <- matrix(0L,8,8,dimnames=list(ids,ids))
for (id in ids) A[parents[[id]],id] <- 1L
reach <- A > 0
power <- A
for (k in 2:7) { power <- power %*% A; reach <- reach | power > 0 }
provenance <- c(rep(TRUE,6),FALSE,TRUE)
integrity <- c('matched','mismatched',rep('declared',4),'absent','absent')
expected <- c(records=length(ids),roots=sum(colSums(A)==0),edges=sum(A),complete=sum(provenance),declared=sum(integrity=='declared'),matched=sum(integrity=='matched'),mismatched=sum(integrity=='mismatched'),absent=sum(integrity=='absent'))
for (a in ids) for (b in ids) expected[paste('precedence',a,b,sep='_')] <- as.integer(reach[a,b])
exe <- Sys.getenv('ADTR_F7_EXE','build-f7/test_trajectory')
stopifnot(file.exists(exe))
raw <- system2(exe,'--csv',stdout=TRUE); stopifnot(is.null(attr(raw,'status')))
actual <- read.csv(text=paste(raw,collapse='\n'),stringsAsFactors=FALSE)
stopifnot(!anyDuplicated(actual$case),setequal(names(expected),actual$case))
actual <- actual[match(names(expected),actual$case),]
stopifnot(all(actual$value==unname(expected)))
dir.create('evidencia/F7',recursive=TRUE,showWarnings=FALSE)
write.csv(data.frame(case=names(expected),value=unname(expected)),'evidencia/F7/R_reference.csv',row.names=FALSE)
write.csv(actual,'evidencia/F7/R_comparison.csv',row.names=FALSE)
capture.output(sessionInfo(),file='evidencia/F7/R_session.txt')
cat('ADTR-F7 R-C23 PASS:',length(expected),'records (8 summary, 64 precedence)\n')
