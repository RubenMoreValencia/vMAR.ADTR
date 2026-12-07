# Independent base-R reference for the native final protocol; no native library calls.
run_id <- Sys.getenv("VMAR_ADTR_F9_FINAL_RUN", "mac-final")
stopifnot(grepl("^[A-Za-z0-9_-]{1,64}$",run_id))
strict <- file.path("evidencia/F9_Final/runs",run_id)
folder <- file.path("evidencia/F9_Final/extended",run_id)
stopifnot(file.exists(file.path(strict,"native.tsv")),file.exists(file.path(folder,"ecosystem.csv")))
# Reuse the original independent R oracle without changing its historical file.
e <- new.env(parent=globalenv()); e$folder <- strict
code <- readLines("reference/run_in_RStudio_F9.R",warn=FALSE)
eval(parse(text=code[!grepl('^folder <- ',code)]),envir=e)
num <- 0L
check <- function(x,y,tol=2e-9) {
 x <- as.numeric(x); y <- as.numeric(y)
 stopifnot(length(x)==length(y),all(is.finite(x)),all(is.finite(y)),all(abs(x-y)<=tol*pmax(1,abs(y))))
 num <<- num+length(x)
}
rd <- function(n) read.csv(file.path(folder,n),check.names=FALSE,stringsAsFactors=FALSE)
osc <- function(s,a) {u <- 2*a-1;z <- s[1]-u;v <- s[2];w <- sqrt(1-.15^2);h <- .2;c(u+exp(-.15*h)*(z*cos(w*h)+(v+.15*z)/w*sin(w*h)),exp(-.15*h)*(v*cos(w*h)-(z+.15*v)/w*sin(w*h)))}
cost <- function(s) -s[1]^2-.25*s[2]^2-.02
qfun <- function(w,s) c(w[1]*s[1]+w[3]*s[2]+w[5],w[2]*s[1]+w[4]*s[2]+w[6])
expect <- list(equdif_rl=list(),prototypes=list(),meta=list())
rec <- function(stem,id,value=double(),label="",parent="",engine) {expect[[stem]][[id]] <<- list(v=value,label=label,parent=parent,engine=engine)}
tr <- rd("transitions.csv");stopifnot(nrow(tr)==18);ds <- matrix(0,18,6)
for(i in 0:17){r <- tr[i+1,];s <- c(i%/%6-1,(i%/%2)%%3-1);a <- i%%2;n <- osc(s,a);rew <- cost(n);check(unlist(r),c(i,s,a,n,rew));ds[i+1,] <- c(s,a,n,rew)
 rec("equdif_rl",paste0("state:",i),s,engine="F9.protocol");rec("equdif_rl",paste0("next:",i),unlist(r[c("next_x","next_v")]),engine="vMAR.EQUDIF");rec("equdif_rl",paste0("action:",i),label=paste0("action_",a),engine="F9.protocol");rec("equdif_rl",paste0("reward:",i),r$reward,engine="F9.protocol")}
train <- rd("training.csv");stopifnot(nrow(train)==13);w <- targ <- rep(0,6);keys <- c("w00","w01","w10","w11","b0","b1")
for(k in 0:12){r <- train[k+1,];check(r$epoch,k);check(unlist(r[keys]),w);check(unlist(r[paste0("target_",keys)]),targ);gr <- rep(0,6);sq <- 0
 for(i in 1:18){z <- ds[i,];a <- z[3]+1;err <- qfun(w,z[1:2])[a]-(z[6]+.8*max(qfun(targ,z[4:5])));sq <- sq+err^2;idx <- c(a,a+2,a+4);gr[idx] <- gr[idx]+err*c(z[1:2],1)/18}
 check(r$td_rmse,sqrt(sq/18));rec("equdif_rl",paste0("theta:",k),unlist(r[keys]),parent=if(k>0)paste0("theta:",k-1)else "",engine="vMAR.MLP.RL")
 if(k<12){w <- w-.05*gr;if((k+1)%%4==0)targ <- w}}
pol <- rd("policy.csv");stopifnot(nrow(pol)==40);pos <- 0
for(phase in c("initial","trained"))for(trial in 0:1){theta <- if(phase=="initial")rep(0,6)else w;s <- c(1-2*trial,0);total <- 0
 for(k in 0:9){pos <- pos+1;r <- pol[pos,];stopifnot(r$phase==phase);q <- qfun(theta,s);a <- which.max(q)-1;n <- osc(s,a);rew <- cost(n);total <- total+rew;check(unlist(r[-1]),c(trial,k,s,q,a,n,rew,total),2e-8);pre <- paste("policy",phase,trial,k,sep=":")
 rec("equdif_rl",paste0(pre,":state"),unlist(r[c("x","v")]),engine=if(k)"vMAR.EQUDIF"else "F9.protocol");rec("equdif_rl",paste0(pre,":q"),unlist(r[c("q0","q1")]),engine="vMAR.MLP");rec("equdif_rl",paste0(pre,":action"),label=paste0("action_",a),engine="vMAR.MLP.RL");rec("equdif_rl",paste0(pre,":next"),unlist(r[c("next_x","next_v")]),parent=if(k)paste("policy",phase,trial,k-1,"next",sep=":")else "",engine="vMAR.EQUDIF");rec("equdif_rl",paste0(pre,":reward"),r$reward,engine="F9.protocol");s <- n}}
cl <- list(matrix(c(1,1,3,1,2,2,4,0),ncol=2,byrow=TRUE),matrix(c(6,5,8,5,9,5,7,7),ncol=2,byrow=TRUE));caldata <- matrix(c(2,1,2.5,1.5,7,5,7.5,5.5),ncol=2,byrow=TRUE);queries <- matrix(c(2,1,3,1,4.5,3,7,5,5,4),ncol=2,byrow=TRUE)
stat <- function(mu,z){d <- sqrt(rowSums((mu-matrix(z,2,2,byrow=TRUE))^2));pr <- exp(min(d)-d);pr <- pr/sum(pr);j <- which.min(d);c(j,pr[j],pr[j]-pr[3-j],d[j])}
quant <- function(x,p) as.numeric(quantile(x,p,type=7,names=FALSE))
cent <- rd("centroids.csv");dec <- rd("decisions.csv");cal <- rd("calibrations.csv");stopifnot(nrow(cent)==6,nrow(dec)==10,nrow(cal)==2)
for(rev in 0:2){mu <- rbind(colMeans(cl[[1]][1:(rev+2),]),colMeans(cl[[2]][1:(rev+2),]));for(j in 0:1){r <- cent[2*rev+j+1,];check(unlist(r),c(rev,c(11,22)[j+1],mu[j+1,]));rec("prototypes",paste("centroid",rev,j,sep=":"),unlist(r[c("x","y")]),parent=if(rev)paste("centroid",rev-1,j,sep=":")else "",engine="vMAR.Prototypes")}
 if(rev==0)next
 cs <- t(apply(caldata,1,function(z)stat(mu,z)));good <- cs[cs[,1]==c(1,1,2,2),,drop=FALSE];sf <- quant(good[,2],.25);mf <- quant(good[,3],.25);rad <- sapply(1:2,function(j)quant(sqrt(rowSums((cl[[j]][1:(rev+2),]-matrix(mu[j,],rev+2,2,byrow=TRUE))^2)),.9));r <- cal[rev,];check(unlist(r),c(rev,sf,mf,rad,nrow(good)));rec("prototypes",paste0("calibration:",rev),unlist(r[c("score_floor","margin_floor","radius_11","radius_22")]),engine="vMAR.Prototypes")
 for(i in 1:5){r <- dec[(rev-1)*5+i,];z <- queries[i,];a <- stat(mu,z);j <- a[1];kind <- if(a[2]>=sf-1e-14&&a[3]>=mf-1e-14)1 else if(a[4]<=rad[j]+1e-14)2 else 3;check(unlist(r),c(rev,i,z,c(11,22)[j],a[2:4],rad[j],sf,mf,nrow(good),kind,kind));rec("prototypes",paste("query",rev,i,sep=":"),z,engine="F9.protocol");rec("prototypes",paste("decision",rev,i,sep=":"),label=c("accept","cautious_accept","reject")[kind],engine="vMAR.Prototypes")}}
meta <- rd("meta.csv");stopifnot(nrow(meta)==24);eventnames <- c("frontera_gradiente_alto","frontera_meseta_presion","frontera_retroceso","frontera_oscilacion","sin_frontera","frontera_estabilizacion_parametrica","frontera_energia_alta","inicio_no_diagnosticable");factors <- c(.6,.8,.5,.4,1.02,.8,.8,1)
lg <- function(theta){x <- c(-1,0,1);err <- theta[1]*x+theta[2]-c(-1,.3,1.6);c(mean(err^2),2*mean(err*x),2*mean(err))}
for(arm in c("fixed","adaptive")){theta <- c(0,0);prev <- vel <- 0;d <- meta[meta$arm==arm,]
 for(k in 1:12){r <- d[k,];g <- lg(theta);gn <- sqrt(sum(g[2:3]^2));event <- 7;if(k>1){delta <- g[1]-prev;event <- if(gn>=.5)0 else 4;if(abs(delta)<=1e-4&&gn>.01)event <- 1;if(delta>1e-4)event <- 2;if(abs(delta)<=1e-4&&gn<=.01&&vel<=1e-4)event <- 5};factor <- if(arm=="fixed")1 else factors[event+1];eta <- max(1e-5,min(.1,.03*factor));nexttheta <- theta-.1*eta*g[2:3];ng <- lg(nexttheta);disp <- sqrt(sum((nexttheta-theta)^2));check(unlist(r[-1]),c(k,event,.03,factor,eta,eta,.1,g[1],ng[1],gn,sqrt(sum(ng[2:3]^2)),theta,nexttheta,disp,1));if(k==1)rec("meta",paste("meta",arm,"theta",0,sep=":"),theta,engine="vMAR.MLP");rec("meta",paste("meta",arm,"theta",k,sep=":"),unlist(r[c("w_after","b_after")]),parent=paste("meta",arm,"theta",k-1,sep=":"),engine="vMAR.MLP");rec("meta",paste("meta",arm,"event",k,sep=":"),label=eventnames[event+1],engine="vMAR.ML");rec("meta",paste("meta",arm,"proposed",k,sep=":"),r$eta_proposed,engine="vMAR.ML");rec("meta",paste("meta",arm,"applied",k,sep=":"),r$eta_applied,engine="vMAR.ML");prev <- g[1];vel <- disp/.1;theta <- nexttheta}}
numeric_count <- num
readtsv <- function(name) strsplit(readLines(file.path(folder,name)),"\t",fixed=TRUE)
getrows <- function(rows,key) Filter(function(x)x[1]==key,rows)
for(stem in names(expect)){rows <- readtsv(paste0(stem,".tsv"));r <- getrows(rows,"record");v <- getrows(rows,"value");ed <- getrows(rows,"edge");ex <- expect[[stem]];ids <- vapply(r,function(x)x[9],"");stopifnot(length(ids)==length(ex),setequal(ids,names(ex)),!anyDuplicated(ids));expedges <- character()
 for(b in r){item <- ex[[b[9]]];vv <- Filter(function(a)a[2]==b[2],v);stopifnot(b[6]=="2",b[19]==item$label,b[22]==item$engine,as.integer(b[7])==length(item$v),length(vv)==length(item$v));if(length(vv))check(vapply(vv,function(a)as.numeric(a[4]),0),item$v);if(nzchar(item$parent))expedges <- c(expedges,paste(item$parent,b[9],sep="->"))};stopifnot(setequal(expedges,vapply(ed,function(x)paste(x[2],x[3],sep="->"),"")))}
rows <- readtsv("ecosystem.tsv");nodes <- getrows(rows,"node");rels <- getrows(rows,"relation");ev <- getrows(rows,"evidence");stopifnot(length(nodes)==210,length(rels)==198,length(ev)==566,all(vapply(rels,function(x)x[12]=="1",TRUE)))
points <- vapply(nodes,function(x)paste(x[6],x[7],sep="|"),"");u <- unique(points);map <- match(points,u);A <- matrix(FALSE,length(u),length(u));for(r in rels){i <- map[as.integer(r[4])+1];j <- map[as.integer(r[5])+1];if(i!=j)A[i,j] <- TRUE};B <- A|t(A);seen <- rep(FALSE,length(u));components <- 0;for(i in seq_along(u)){if(seen[i])next;components <- components+1;pending <- i;seen[i] <- TRUE;while(length(pending)){k <- pending[1];pending <- pending[-1];n <- which(B[k,]&!seen);seen[n] <- TRUE;pending <- c(pending,n)}}
cg <- sum(A)/(length(u)*(length(u)-1));check(unlist(rd("ecosystem.csv")),c(4,length(nodes),length(u),length(rels),length(rels),length(ev),sum(A),components,1,1,1,1,1,1,cg,cg,(2+cg)/6,(4+cg)/6),1e-12)
stopifnot(sum(lengths(expect))==411);msg <- sprintf("ADTR-F9-Final R-C23 PASS: %d numeric fields, 411 recovered records, 198 relations, 18 ecosystem fields",numeric_count);writeLines(c(msg,capture.output(sessionInfo())),file.path(folder,"R_session.txt"));cat(msg,"\n")
