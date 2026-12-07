# Independent numeric references; native MLP loss is an observed input, not an R optimizer oracle.
folder <- "evidencia/F9/local"
a <- read.delim(file.path(folder,"native.tsv"),header=FALSE,sep="\t",quote="",comment.char="",colClasses="character",na.strings=NULL)
stopifnot(nrow(a)==88,ncol(a)==15,!anyDuplicated(a[[6]]))
get <- function(engine,obj,channel) {
 b <- a[a[[1]]==engine & a[[4]]==obj & a[[5]]==channel,]
 setNames(as.numeric(b[[14]]),as.numeric(b[[13]]))
}
count <- 0L
check <- function(x,y,tol=1e-10) {
 stopifnot(length(x)==length(y),all(abs(x-y)<=tol*pmax(1,abs(y))))
 count <<- count+length(x)
}
x <- get("vMAR","decay","state"); check(x,exp(-as.numeric(names(x))),4e-7)
l <- get("vMAR.MLP","xor","loss"); g <- get("vMAR.MLP","xor","gradient_norm"); stopifnot(length(l)==11,l[11]<l[1])
check(get("vMAR.ML","xor-observer","energy_proxy"),l+.1*g^2)
check(get("vMAR.ML","xor-observer","delta_loss"),diff(l))
check(get("vMAR.MLP.RL","frozen-batch","bellman_target"),c(1,2,-1,5)+.5*c(3,0,4,5))
for (obj in c("class-11","class-22")) {
 xy <- if(obj=="class-11") matrix(c(1,1,3,1,2,2),ncol=2,byrow=TRUE) else matrix(c(6,5,8,5,9,5),ncol=2,byrow=TRUE)
 for(j in 1:2) check(get("vMAR.Prototypes",obj,c("centroid_x","centroid_y")[j]),c(mean(xy[1:2,j]),mean(xy[,j])))
}
x <- get("vMAR.EQUDIF","oscillator","position"); t <- as.numeric(names(x)); w <- sqrt(1-.15^2)
check(x,exp(-.15*t)*(cos(w*t)+.15/w*sin(w*t)),2e-7)
check(get("vMAR.EQUDIF","oscillator","velocity"),-exp(-.15*t)*sin(w*t)/w,2e-7)
stopifnot(count==66)
r <- strsplit(readLines(file.path(folder,"recovered.tsv")),"\t",fixed=TRUE)
records <- Filter(function(x)x[1]=="record",r); vals <- Filter(function(x)x[1]=="value",r); edges <- Filter(function(x)x[1]=="edge",r)
stopifnot(length(records)==88,length(vals)==88,length(edges)==73)
for(i in seq_len(nrow(a))) {
 b <- records[[i]]; v <- vals[[i]]; stopifnot(b[9]==a[i,6],b[22]==a[i,1],b[21]==a[i,9],as.numeric(b[5])==as.numeric(a[i,13]),as.numeric(v[4])==as.numeric(a[i,14]),b[6]=="2")
}
expected <- paste(a[a[[7]]!="",7],a[a[[7]]!="",6],sep="->")
actual <- vapply(edges,function(e)paste(e[2],e[3],sep="->"),"")
stopifnot(setequal(expected,actual))
# Independent network endpoints, from the explicit mathematical formula.
n <- strsplit(readLines(file.path(folder,"mlp_ml_network.tsv")),"\t",fixed=TRUE)
nodes <- Filter(function(x)x[1]=="node",n); relations <- Filter(function(x)x[1]=="relation",n); ev <- Filter(function(x)x[1]=="evidence",n)
stopifnot(length(nodes)==33,length(relations)==22,length(ev)==66)
ids <- vapply(nodes,function(x)x[3],""); actual <- vapply(relations,function(x)paste(ids[as.integer(x[4])+1],ids[as.integer(x[5])+1],sep="->"),"")
expected <- unlist(lapply(0:10,function(i)paste(paste0("vMAR.MLP:xor:",c("loss","gradient_norm"),":",i),paste0("vMAR.ML:xor-observer:energy_proxy:",i),sep="->")))
stopifnot(setequal(actual,expected))
writeLines(c("F9 R: 66 numeric checks, 88 observations, 73 explicit edges, 22 functional relations PASS",capture.output(sessionInfo())),file.path(folder,"R_session.txt"))
cat("ADTR-F9 R-C23 PASS: 66 numeric checks, 88 observations, 73 explicit edges, 22 functional relations\n")
