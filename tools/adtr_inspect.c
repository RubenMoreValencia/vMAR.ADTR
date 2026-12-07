#include "vmar_adtr/consumer.h"
#include <string.h>
#include <stdlib.h>
#include <locale.h>
#define N(k,v) printf(k "\t%zu\n",(size_t)(v))
#define D(k,v) printf(k "\t%.17g\n",(double)(v))
static int fail(vmar_adtr_status s){fprintf(stderr,"ADTR status %d: %s\n",(int)s,vmar_adtr_status_message(s));return (int)s;}
static int split(char *s,const char **out,size_t *n){*n=0;while(s&&*s){if(*n==256)return 0;out[(*n)++]=s;char *p=strchr(s,',');if(!p)return 1;*p=0;s=p+1;}return 0;}
int main(int argc,char **argv){
 setlocale(LC_NUMERIC,"C");
 if(argc==2&&!strcmp(argv[1],"profile")){puts(VMAR_ADTR_CONSUMER_PROFILE);return 0;}
 if(argc<3){fprintf(stderr,"usage: adtr_inspect archive-summary|archive-records|network-summary|network-records|network-maturity PATH [arguments]\n");return 1;}
 const char *mode=argv[1],*path=argv[2];vmar_adtr_status s;
 if(!strcmp(mode,"archive-summary")&&(argc==3||argc==4)){
  vmar_adtr_trajectory_summary q;vmar_adtr_trace_result t;s=vmar_adtr_consumer_archive_summary(path,argc==4?argv[3]:NULL,&q,&t);if(s)return fail(s);
  N("records",q.records);N("roots",q.roots);N("edges",q.edges);N("complete_provenance",q.complete_provenance);N("matched",q.matched);N("mismatched",q.mismatched);N("declared",q.declared);N("absent",q.absent);D("T_lower",t.aggregate_lower);D("T_upper",t.aggregate_upper);D("coverage",t.coverage);
 }else if(!strcmp(mode,"network-summary")&&argc==3){
  vmar_adtr_relation_summary q;size_t a;s=vmar_adtr_consumer_network_summary(path,&q,&a);if(s)return fail(s);
  N("archives",a);N("nodes",q.nodes);N("points",q.points);N("relations",q.relations);N("evidence",q.evidence);N("eligible",q.eligible);N("unknown",q.states[0]);N("supported",q.states[1]);N("refuted",q.states[2]);N("conflict",q.states[3]);N("structural_arcs",q.structural_arcs);N("supported_arcs",q.supported_arcs);N("structural_components",q.structural_components);N("supported_components",q.supported_components);D("density",q.density);D("supported_density",q.supported_density);D("evidence_coverage",q.evidence_coverage);
 }else if(!strcmp(mode,"archive-records")&&argc==3){
  vmar_adtr_archive *a=NULL;s=vmar_adtr_consumer_archive_open(path,&a);if(!s)s=vmar_adtr_trajectory_export(vmar_adtr_archive_trajectory(a),stdout);vmar_adtr_archive_release(a);if(s)return fail(s);
 }else if(!strcmp(mode,"network-records")&&argc==3){
  vmar_adtr_network_bundle *b=NULL;s=vmar_adtr_consumer_bundle_open(path,&b);if(!s)s=vmar_adtr_network_export(vmar_adtr_network_bundle_network(b),stdout);vmar_adtr_network_bundle_release(b);if(s)return fail(s);
 }else if(!strcmp(mode,"network-maturity")&&(argc==5||argc==6)){
  const char *refs[256],*func[256];size_t nr,nf;if(!split(argv[3],refs,&nr)||!split(argv[4],func,&nf))return fail(VMAR_ADTR_ERR_ARGUMENT);
  vmar_adtr_network_scope scope={.references=refs,.functions=func,.reference_count=nr,.function_count=nf};vmar_adtr_evidence_dimension ed={.state=VMAR_ADTR_EVIDENCE_UNKNOWN},rm=ed;vmar_adtr_network_science q;
  s=vmar_adtr_consumer_network_science(path,argc==6?argv[5]:NULL,&scope,&ed,&rm,NULL,&q);if(s)return fail(s);
  const char *keys[]={"T","DR","DF","CG","ED","RM"};for(size_t i=0;i<6;i++)printf("%s_lower\t%.17g\n%s_upper\t%.17g\n",keys[i],q.lower[i],keys[i],q.upper[i]);D("I_lower",q.score_lower);D("I_upper",q.score_upper);N("identified",q.identified);
 }else return fail(VMAR_ADTR_ERR_ARGUMENT);
 return fflush(stdout)||ferror(stdout)?VMAR_ADTR_ERR_STATE:0;
}
