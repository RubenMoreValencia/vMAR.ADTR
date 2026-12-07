# F10 read-only native consumer; no dependency on independent R oracles.
adtr_consumer <- function(executable=Sys.getenv("VMAR_ADTR_INSPECT", "adtr_inspect")) {
  run <- function(...) {
    args <- vapply(list(...), as.character, character(1))
    err <- tempfile(); on.exit(unlink(err), add=TRUE)
    out <- suppressWarnings(system2(executable, args=shQuote(args), stdout=TRUE, stderr=err))
    status <- attr(out,"status")
    if (!is.null(status) && status != 0L) stop(paste(readLines(err,warn=FALSE),collapse="\n"))
    out
  }
  stopifnot(identical(run("profile"),"scientific_consumer_v1"))
  summary <- function(lines) {
    parts <- strsplit(lines,"\t",fixed=TRUE)
    stopifnot(all(lengths(parts)==2L))
    setNames(as.numeric(vapply(parts,`[[`,character(1),2L)),vapply(parts,`[[`,character(1),1L))
  }
  universe <- function(x) {
    stopifnot(is.character(x),length(x)>0L,length(x)<=256L,!anyNA(x),all(nzchar(x)),!anyDuplicated(x),!any(grepl("[,[:cntrl:]]",x)))
    paste(x,collapse=",")
  }
  list(archive_summary=function(path,recovered=NULL) summary(do.call(run,c(list("archive-summary",path),as.list(recovered)))),
       archive_records=function(path) run("archive-records",path),
       network_summary=function(path) summary(run("network-summary",path)),
       network_records=function(path) run("network-records",path),
       network_maturity=function(path,references,functions,recovered=NULL) summary(do.call(run,c(list("network-maturity",path,universe(references),universe(functions)),as.list(recovered)))))
}
