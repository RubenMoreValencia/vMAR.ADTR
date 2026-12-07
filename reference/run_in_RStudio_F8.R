# Independent matrix-based reference, no C output used to derive expectations.
root <- getwd()
exe <- file.path(root, 'build-f8', 'test_relational_network')
if (!file.exists(exe)) stop('Compile build-f8 first')
observed <- read.csv(text=paste(system2(exe,'--csv',stdout=TRUE),collapse='\n'),na.strings=c('nan','NaN','NA'))
links <- matrix(c(1,2,1, 2,3,0, 1,1,0, 3,4,1, 1,2,1, 3,1,1, 4,1,1, 2,1,1),ncol=3,byrow=TRUE)
checks <- matrix(c(1,1, 2,1, 4,0, 5,2, 1,2, 6,1, 7,0, 8,1),ncol=2,byrow=TRUE)
limits <- c(0,3,5,6,8); counts <- c(0,2,4,6,8)
ratio <- function(x,y) if(y==0) NA_real_ else x/y
components <- function(a) {
  reach <- (a+t(a))>0; diag(reach)<-TRUE
  for(k in 1:4) reach <- reach | outer(reach[,k],reach[k,],`&`)
  sum(1/rowSums(reach))
}
reference <- do.call(rbind,lapply(1:5,function(s){
  n<-limits[s]; m<-counts[s]; pos<-neg<-rep(FALSE,n)
  for(j in seq_len(m)){i<-checks[j,1]; p<-checks[j,2];if(p==1)pos[i]<-TRUE;if(p==2)neg[i]<-TRUE}
  state<-as.integer(pos)+2L*as.integer(neg);a<-b<-matrix(FALSE,4,4)
  for(i in seq_len(n)){u<-links[i,1];v<-links[i,2];d<-links[i,3];if(u==v)next;a[u,v]<-TRUE;if(!d)a[v,u]<-TRUE;if(state[i]==1){b[u,v]<-TRUE;if(!d)b[v,u]<-TRUE}}
  c(scenario=s-1,nodes=5,points=4,relations=n,evidence=m,eligible=sum(checks[seq_len(m),2]!=0),unknown=sum(state==0),supported=sum(state==1),refuted=sum(state==2),conflict=sum(state==3),types=n,functions=3,arcs=sum(a),supported_arcs=sum(b),components=components(a),supported_components=components(b),density=sum(a)/12,supported_density=sum(b)/12,supported_fraction=ratio(sum(state==1),n),coverage=ratio(sum(state!=0),n),conflict_fraction=ratio(sum(state==3),n),reciprocity=ratio(sum(a&t(a)),sum(a)))
}))
stopifnot(identical(colnames(reference),names(observed)),nrow(observed)==5)
a<-as.matrix(observed); equal<-(is.na(a)&is.na(reference))|(!is.na(a)&!is.na(reference)&abs(a-reference)<=1e-12)
stopifnot(all(equal))
dir.create('evidencia/F8/local',recursive=TRUE,showWarnings=FALSE)
write.csv(reference,'evidencia/F8/local/R_reference.csv',row.names=FALSE)
write.csv(equal,'evidencia/F8/local/R_comparison.csv',row.names=FALSE)
writeLines(capture.output(sessionInfo()),'evidencia/F8/local/R_session.txt')
cat('ADTR-F8 R-C23 PASS: 5 scenarios, 110 fields\n')
