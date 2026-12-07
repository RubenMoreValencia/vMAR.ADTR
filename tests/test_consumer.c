#include "vmar_adtr/consumer.h"
#include <math.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"failure line %d\n",__LINE__);return 1;}}while(0)
int main(int argc,char **argv){
 CHECK(argc==3);vmar_adtr_trajectory_summary t={0};vmar_adtr_trace_result tr;
 CHECK(!vmar_adtr_consumer_archive_summary(argv[1],argv[1],&t,&tr));CHECK(t.records==285&&t.edges==48&&tr.aggregate_lower==1&&tr.aggregate_upper==1);
 CHECK(vmar_adtr_consumer_archive_summary("",NULL,&t,&tr)==VMAR_ADTR_ERR_ARGUMENT&&t.records==285);
 vmar_adtr_relation_summary s;size_t a;CHECK(!vmar_adtr_consumer_network_summary(argv[2],&s,&a));CHECK(a==4&&s.nodes==210&&s.relations==198&&s.evidence==566&&s.supported_arcs==23);
 const char *refs[]={"controlled","forced_rollout","meta_adaptive","xy_v1"};const char *func[]={"loss","gradient_norm","energy_proxy","state","q_scores","action","next_state","reward","theta","meta_event","eta_proposed","eta_applied","centroid","calibration","query","decision"};
 vmar_adtr_network_scope scope={.references=refs,.reference_count=4,.functions=func,.function_count=16};vmar_adtr_evidence_dimension ed={.state=VMAR_ADTR_EVIDENCE_UNKNOWN},rm=ed;vmar_adtr_network_science q;
 CHECK(!vmar_adtr_consumer_network_science(argv[2],argv[2],&scope,&ed,&rm,NULL,&q));CHECK(fabs(q.score_lower-49.0/144)<1e-12&&fabs(q.score_upper-97.0/144)<1e-12);
 CHECK(vmar_adtr_consumer_network_science(argv[2],NULL,NULL,&ed,&rm,NULL,&q)==VMAR_ADTR_ERR_ARGUMENT);CHECK(fabs(q.score_lower-49.0/144)<1e-12);
 vmar_adtr_network_bundle *b=NULL;CHECK(vmar_adtr_consumer_bundle_open(argv[1],&b)!=0&&b==NULL);puts("F10 consumer native PASS");return 0;
}
