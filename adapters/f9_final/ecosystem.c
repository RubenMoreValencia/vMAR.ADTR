/* Fixed experiment integration, not a general inference engine. Inputs must
 * pass the independent native protocol checker before this consumer runs. */
#include "vmar_adtr/network_science.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#define TRY(x) do{if((x)!=VMAR_ADTR_OK)goto done;}while(0)
typedef struct {vmar_adtr_relational_network *net;vmar_adtr_network_binding b[4];size_t nodes,relations,evidence;char node_ids[256][256];size_t node_archive[256];} graph;
static int getnode(graph *g,size_t a,const char *id,size_t *idx){
 for(size_t i=0;i<g->nodes;i++)if(g->node_archive[i]==a&&!strcmp(g->node_ids[i],id)){*idx=i;return 0;}
 if(g->nodes>=256||strlen(id)>=256)return 1;size_t i=g->nodes;if(vmar_adtr_network_add_node(g->net,id,g->b[a].id,g->b[a].archive,id))return 1;strcpy(g->node_ids[i],id);g->node_archive[i]=a;g->nodes++;*idx=i;return 0;
}
static int getcheck(const vmar_adtr_archive *a,const char *id,size_t *idx){
 for(size_t i=0;i<vmar_adtr_archive_check_count(a);i++){vmar_adtr_check c;if(vmar_adtr_archive_get_check(a,i,&c))return 1;if(!strcmp(c.record_id,id)){if(c.integrity!=VMAR_ADTR_ARTIFACT_MATCH)return 1;*idx=i;return 0;}}return 1;
}
static int link(graph *g,size_t a,const char *from,const char *to,vmar_adtr_relation_kind kind,const char *context,const char *criterion,const char *const *extra,size_t n){
 size_t u,v,ci;char id[80];if(getnode(g,a,from,&u)||getnode(g,a,to,&v))return 1;snprintf(id,sizeof id,"r:%zu",g->relations);if(vmar_adtr_network_add_relation(g->net,id,u,v,kind,1,context,criterion,0,0))return 1;
 for(size_t j=0;j<n+2;j++){
  const char *record=j==0?from:j==1?to:extra[j-2];int duplicate=0;if(j>1){if(!strcmp(record,from)||!strcmp(record,to))duplicate=1;for(size_t k=0;k<j-2;k++)if(!strcmp(record,extra[k]))duplicate=1;}if(duplicate)continue;
  if(getcheck(g->b[a].archive,record,&ci))return 1;snprintf(id,sizeof id,"e:%zu",g->evidence);if(vmar_adtr_network_add_evidence(g->net,id,g->relations,g->b[a].id,g->b[a].archive,ci,VMAR_ADTR_EVIDENCE_SUPPORT,"explicit experiment dependency; numerical protocol checked independently"))return 1;g->evidence++;
 }g->relations++;return 0;
}
static int read_archive(const char *path,vmar_adtr_archive **out){FILE *f=fopen(path,"rb");if(!f)return 1;int s=vmar_adtr_archive_read(f,out);if(fclose(f))s=1;return s;}
int main(int argc,char **argv){
 if(argc!=8)return 1; /* 4 archives, output bundle, network TSV, science CSV */
 graph g={0};vmar_adtr_archive *a[4]={0};vmar_adtr_network_bundle *b=NULL,*b2=NULL;FILE *f=NULL,*tsv=NULL,*csv=NULL;int rc=1;const char *bindings[]={"mlp_ml","equdif_rl","meta","prototypes"};
 for(size_t i=0;i<4;i++){if(read_archive(argv[1+i],&a[i]))goto done;g.b[i]=(vmar_adtr_network_binding){bindings[i],a[i]};}TRY(vmar_adtr_network_create(&g.net));
 for(size_t k=0;k<11;k++){
  char l[80],d[80],e[80];snprintf(l,sizeof l,"vMAR.MLP:xor:loss:%zu",k);snprintf(d,sizeof d,"vMAR.MLP:xor:gradient_norm:%zu",k);snprintf(e,sizeof e,"vMAR.ML:xor-observer:energy_proxy:%zu",k);const char *el[]={d},*ed[]={l};
  if(link(&g,0,l,e,VMAR_ADTR_REL_FUNCTIONAL,"controlled","E=loss+0.1*gradient_norm^2; same confirmed state",el,1)||link(&g,0,d,e,VMAR_ADTR_REL_FUNCTIONAL,"controlled","E=loss+0.1*gradient_norm^2; same confirmed state",ed,1))goto done;
 }
 /* Only trained policy evaluations are projected into this scoped network;
  * initial policy and training batches remain in the full evidence archive. */
 for(int trial=0;trial<2;trial++)for(size_t k=0;k<10;k++){
  char s[80],q[80],act[80],next[80],r[80];snprintf(s,sizeof s,"policy:trained:%d:%zu:state",trial,k);snprintf(q,sizeof q,"policy:trained:%d:%zu:q",trial,k);snprintf(act,sizeof act,"policy:trained:%d:%zu:action",trial,k);snprintf(next,sizeof next,"policy:trained:%d:%zu:next",trial,k);snprintf(r,sizeof r,"policy:trained:%d:%zu:reward",trial,k);const char *ea[]={act},*es[]={s};
  if(link(&g,1,s,q,VMAR_ADTR_REL_FUNCTIONAL,"trained_rollout","linear Q evaluation on state; trained parameter snapshot",NULL,0)||link(&g,1,q,act,VMAR_ADTR_REL_FUNCTIONAL,"trained_rollout","greedy action; tie smallest index",NULL,0)||link(&g,1,s,next,VMAR_ADTR_REL_FUNCTIONAL,"trained_rollout","forced oscillator conditional on action and initial state",ea,1)||link(&g,1,act,next,VMAR_ADTR_REL_FUNCTIONAL,"trained_rollout","forced oscillator conditional on action and initial state",es,1)||link(&g,1,next,r,VMAR_ADTR_REL_FUNCTIONAL,"trained_rollout","declared negative quadratic cost and action cost",ea,1))goto done;
 }
 for(size_t k=1;k<=12;k++){
  char event[80],p[80],ap[80],before[80],after[80];snprintf(event,sizeof event,"meta:adaptive:event:%zu",k);snprintf(p,sizeof p,"meta:adaptive:proposed:%zu",k);snprintf(ap,sizeof ap,"meta:adaptive:applied:%zu",k);snprintf(before,sizeof before,"meta:adaptive:theta:%zu",k-1);snprintf(after,sizeof after,"meta:adaptive:theta:%zu",k);const char *eb[]={before},*ee[]={ap};
  if(link(&g,2,event,p,VMAR_ADTR_REL_FUNCTIONAL,"meta_adaptive","legacy reactive local policy and event",NULL,0)||link(&g,2,p,ap,VMAR_ADTR_REL_FUNCTIONAL,"meta_adaptive","actual accepted adapter receipt",NULL,0)||link(&g,2,ap,after,VMAR_ADTR_REL_FUNCTIONAL,"meta_adaptive","Euler update on actual engine; conditional on prior theta",eb,1)||link(&g,2,before,after,VMAR_ADTR_REL_TRANSFORMATION,"meta_adaptive","Euler update on actual engine; conditional on applied eta",ee,1))goto done;
 }
 for(size_t rev=1;rev<=2;rev++){
  char c[80],mu[2][80],old[2][80];snprintf(c,sizeof c,"calibration:%zu",rev);
  for(size_t j=0;j<2;j++){snprintf(mu[j],80,"centroid:%zu:%zu",rev,j);snprintf(old[j],80,"centroid:%zu:%zu",rev-1,j);if(link(&g,3,old[j],mu[j],VMAR_ADTR_REL_TRANSFORMATION,"xy_v1","incremental centroid; declared batch fixture",NULL,0))goto done;}
  for(size_t j=0;j<2;j++){const char *ex[]={mu[1-j]};if(link(&g,3,mu[j],c,VMAR_ADTR_REL_FUNCTIONAL,"xy_v1","calibration bound to revision and declared partitions",ex,1))goto done;}
  for(size_t k=1;k<=5;k++){char q[80],d[80];snprintf(q,sizeof q,"query:%zu:%zu",rev,k);snprintf(d,sizeof d,"decision:%zu:%zu",rev,k);const char *eq[]={c,mu[0],mu[1]},*ec[]={q,mu[0],mu[1]};if(link(&g,3,q,d,VMAR_ADTR_REL_FUNCTIONAL,"xy_v1","calibrated decision given query and revision",eq,3)||link(&g,3,c,d,VMAR_ADTR_REL_FUNCTIONAL,"xy_v1","calibrated decision given query and revision",ec,3))goto done;}
 }
 f=fopen(argv[5],"wb+");if(!f)goto done;TRY(vmar_adtr_network_bundle_write(g.net,g.b,4,f));if(fflush(f)||fseek(f,0,SEEK_SET))goto done;TRY(vmar_adtr_network_bundle_read(f,&b));if(fseek(f,0,SEEK_SET))goto done;TRY(vmar_adtr_network_bundle_read(f,&b2));
 tsv=fopen(argv[6],"wb");if(!tsv)goto done;TRY(vmar_adtr_network_export(vmar_adtr_network_bundle_network(b),tsv));
 vmar_adtr_relation_summary s;TRY(vmar_adtr_network_summarize(vmar_adtr_network_bundle_network(b),&s));if(s.nodes!=g.nodes||s.relations!=g.relations||s.states[VMAR_ADTR_REL_SUPPORTED]!=g.relations||s.evidence!=g.evidence||vmar_adtr_network_bundle_count(b)!=4)goto done;
 const char *refs[]={"controlled","forced_rollout","meta_adaptive","xy_v1"};const char *func[]={"loss","gradient_norm","energy_proxy","state","q_scores","action","next_state","reward","theta","meta_event","eta_proposed","eta_applied","centroid","calibration","query","decision"};
 vmar_adtr_network_scope scope={.references=refs,.reference_count=4,.functions=func,.function_count=16};vmar_adtr_evidence_dimension ed={.state=VMAR_ADTR_EVIDENCE_UNKNOWN},rm={.state=VMAR_ADTR_EVIDENCE_UNKNOWN};vmar_adtr_network_science science;TRY(vmar_adtr_network_science_compute_recovered(b,b2,&scope,&ed,&rm,NULL,&science));
 csv=fopen(argv[7],"wb");if(!csv)goto done;fprintf(csv,"archives,nodes,points,relations,supported,evidence,arcs,components,T_lower,T_upper,DR_lower,DR_upper,DF_lower,DF_upper,CG_lower,CG_upper,I_lower,I_upper\n4,%zu,%zu,%zu,%zu,%zu,%zu,%zu",s.nodes,s.points,s.relations,s.states[VMAR_ADTR_REL_SUPPORTED],s.evidence,s.supported_arcs,s.supported_components);for(size_t j=0;j<4;j++)fprintf(csv,",%.17g,%.17g",science.lower[j],science.upper[j]);fprintf(csv,",%.17g,%.17g\n",science.score_lower,science.score_upper);
 printf("F9-Final scoped union: archives=4 nodes=%zu points=%zu relations=%zu evidence_bindings=%zu arcs=%zu components=%zu\n",s.nodes,s.points,s.relations,s.evidence,s.supported_arcs,s.supported_components);printf("F9-Final scoped maturity: [%.6f,%.6f] ED/RM unknown\n",science.score_lower,science.score_upper);rc=0;
 done:if(f&&fclose(f))rc=1;if(tsv&&fclose(tsv))rc=1;if(csv&&fclose(csv))rc=1;vmar_adtr_network_bundle_release(b2);vmar_adtr_network_bundle_release(b);vmar_adtr_network_release(g.net);for(size_t i=0;i<4;i++)vmar_adtr_archive_release(a[i]);return rc;
}
