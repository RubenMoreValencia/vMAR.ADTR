# Independent matrix-based oracle. No C output used to derive expectations.
exe <- file.path(getwd(),'build-f8-final','test_network_science')
if(!file.exists(exe)) stop('Compile build-f8-final first')
observed <- read.csv(text=paste(system2(exe,stdout=TRUE),collapse='\n'))
links <- matrix(c(1,2,1,2,3,0,3,4,1,1,2,1),ncol=3,byrow=TRUE)
contexts <- c('ctx','ctx','ctx','other')
refs <- c('observed','learned','learned','observed'); funcs <- c('measure','classify','measure','control')
states <- list(c(1),c(1,0,0),c(1,1,2),c(3,1,2,1),c(3,1,3,1),c(3,1,3,1),c(3,1,3,1),c(3,1,3,1),c(3,1,3,1))
reference <- do.call(rbind,lapply(seq_along(states),function(i){
  st <- states[[i]]; ids <- seq_along(st)
  if(i==6) ids <- ids[contexts[ids]=='ctx']; if(i==7) ids <- ids[contexts[ids]=='other']
  metrics <- function(allowed){a<-matrix(FALSE,4,4); p<-rep(FALSE,4)
    for(j in ids) if(st[j] %in% allowed){u<-links[j,1];v<-links[j,2];p[c(u,v)]<-TRUE;a[u,v]<-TRUE;if(links[j,3]==0)a[v,u]<-TRUE}
    c(sum(a),length(unique(refs[p]))/2,length(unique(funcs[p]))/3)
  }
  l<-metrics(1);u<-metrics(c(0,1,3));s<-st[ids]; risk<-if(i==8)c(0,1) else c(.3,.3)
  tl<-if(i==9)1 else 5/6
  c(scenario=i-1,relations=length(s),unknown=sum(s==0),supported=sum(s==1),refuted=sum(s==2),conflict=sum(s==3),arcs_lower=l[1],arcs_upper=u[1],T_lower=tl,T_upper=1,DR_lower=l[2],DR_upper=u[2],DF_lower=l[3],DF_upper=u[3],CG_lower=l[1]/12,CG_upper=u[1]/12,I_lower=(tl+l[2]+l[3]+l[1]/12+.2-risk[2])/6,I_upper=(1+u[2]+u[3]+u[1]/12+.2-risk[1])/6)
}))
stopifnot(identical(names(observed),colnames(reference)),nrow(observed)==9)
equal <- abs(as.matrix(observed)-reference)<=1e-12;stopifnot(all(equal))
dir.create('evidencia/F8_Final/local',recursive=TRUE,showWarnings=FALSE)
write.csv(reference,'evidencia/F8_Final/local/R_reference.csv',row.names=FALSE)
write.csv(equal,'evidencia/F8_Final/local/R_comparison.csv',row.names=FALSE)
writeLines(capture.output(sessionInfo()),'evidencia/F8_Final/local/R_session.txt')
cat('ADTR-F8-Final R-C23 PASS: 9 scenarios, 162 fields\n')
