#include "vmar_adtr/network_science.h"
#include <math.h>
#include <string.h>
#define TRY(x) do{if((x)!=VMAR_ADTR_OK)goto done;}while(0)
static int lookup(const vmar_adtr_archive *a,const char *id,size_t *idx,double *v){vmar_adtr_record r;const vmar_adtr_trajectory *t=vmar_adtr_archive_trajectory(a);if(vmar_adtr_trajectory_find(t,id,idx)||vmar_adtr_trajectory_get(t,*idx,&r)||r.observation.value_count!=1)return 1;*v=r.observation.values[0];return 0;}
int main(int argc,char **argv){if(argc!=4)return 1;FILE *f=fopen(argv[1],"rb"),*out=NULL,*tsv=NULL;if(!f)return 1;int rc=1;vmar_adtr_archive *a=NULL;vmar_adtr_relational_network *n=NULL;vmar_adtr_network_bundle *b=NULL,*b2=NULL;
 TRY(vmar_adtr_archive_read(f,&a));TRY(vmar_adtr_network_create(&n));
 for(size_t i=0;i<11;i++){char ids[3][128];snprintf(ids[0],128,"vMAR.MLP:xor:loss:%zu",i);snprintf(ids[1],128,"vMAR.MLP:xor:gradient_norm:%zu",i);snprintf(ids[2],128,"vMAR.ML:xor-observer:energy_proxy:%zu",i);double v[3];size_t idx[3];for(size_t j=0;j<3;j++){if(lookup(a,ids[j],&idx[j],&v[j]))goto done;TRY(vmar_adtr_network_add_node(n,ids[j],"mlp-ml",a,ids[j]));}if(fabs(v[2]-(v[0]+.1*v[1]*v[1]))>1e-12)goto done;
 for(size_t j=0;j<2;j++){char rid[64];snprintf(rid,sizeof rid,"energy:%zu:%zu",i,j);TRY(vmar_adtr_network_add_relation(n,rid,3*i+j,3*i+2,VMAR_ADTR_REL_FUNCTIONAL,1,"controlled","energy=loss+0.1*gradient_norm^2; matched state",0,0));for(size_t k=0;k<3;k++){char eid[64];snprintf(eid,sizeof eid,"check:%zu:%zu:%zu",i,j,k);TRY(vmar_adtr_network_add_evidence(n,eid,2*i+j,"mlp-ml",a,idx[k],VMAR_ADTR_EVIDENCE_SUPPORT,"numerical formula checked on same confirmed state"));}}}
 vmar_adtr_network_binding binding={"mlp-ml",a};out=fopen(argv[2],"wb+");if(!out)goto done;TRY(vmar_adtr_network_bundle_write(n,&binding,1,out));if(fflush(out)||fseek(out,0,SEEK_SET))goto done;TRY(vmar_adtr_network_bundle_read(out,&b));if(fseek(out,0,SEEK_SET))goto done;TRY(vmar_adtr_network_bundle_read(out,&b2));
 vmar_adtr_relation_summary s;TRY(vmar_adtr_network_summarize(vmar_adtr_network_bundle_network(b),&s));if(s.nodes!=33||s.relations!=22||s.states[VMAR_ADTR_REL_SUPPORTED]!=22||s.points!=3||s.supported_arcs!=2)goto done;
 tsv=fopen(argv[3],"wb");if(!tsv)goto done;TRY(vmar_adtr_network_export(vmar_adtr_network_bundle_network(b),tsv));
 printf("F9 MLP-ML functional network: nodes=%zu points=%zu supported=%zu arcs=%zu\n",s.nodes,s.points,s.states[VMAR_ADTR_REL_SUPPORTED],s.supported_arcs);
 /* Separate read proves reproducibility of the container, not independent scientific validation. */
 const char *refs[]={"controlled"},*functions[]={"loss","gradient_norm","energy_proxy"};vmar_adtr_network_scope scope={.references=refs,.functions=functions,.reference_count=1,.function_count=3};
 vmar_adtr_evidence_dimension ed={0},rm={0}; /* set explicit unknown below */
 ed.state=VMAR_ADTR_EVIDENCE_UNKNOWN;rm.state=VMAR_ADTR_EVIDENCE_UNKNOWN;
 vmar_adtr_network_science result;TRY(vmar_adtr_network_science_compute_recovered(b,b2,&scope,&ed,&rm,NULL,&result));
 printf("F9 MLP-ML scoped maturity: [%.6f,%.6f], ED/RM unknown\n",result.score_lower,result.score_upper);rc=0;
 done:if(out&&fclose(out))rc=1;if(tsv&&fclose(tsv))rc=1;fclose(f);vmar_adtr_network_bundle_release(b2);vmar_adtr_network_bundle_release(b);vmar_adtr_network_release(n);vmar_adtr_archive_release(a);return rc;}
