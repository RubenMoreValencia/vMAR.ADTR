#include "vmar_adtr/engine_observation_v2.h"
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"failure line %d\n",__LINE__);return 1;}}while(0)
int main(void){
 const char *h="aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
 double v[]={1,2},w[]={3,4};const char *parent[]={"a"};
 vmar_adtr_observation o={.record_id="a",.point_id="p",.object_id="obj",.run_id="run",.context="ctx",.representation="vector",.role="observed",.function="state",.nature="numeric",.kind=VMAR_ADTR_RECORD_OBSERVATION,.coordinate_kind=VMAR_ADTR_COORD_TIME,.coordinate=0,.schema="xy",.unit="m",.values=v,.value_count=2,.route="probe",.justification="controlled fixture"};
 vmar_adtr_engine_sample_v2 x[3]={{"engine","1",h,o,"s","1,2",3},{"engine","1",h,o,"s","3,4",3},{"engine","1",h,o,"","accepted",8}};
 x[1].observation.record_id="b";x[1].observation.coordinate=1;x[1].observation.values=w;x[1].observation.predecessors=parent;x[1].observation.predecessor_count=1;
 x[2].observation.record_id="c";x[2].observation.point_id="decision";x[2].observation.kind=VMAR_ADTR_RECORD_EVENT;x[2].observation.coordinate_kind=VMAR_ADTR_COORD_EVENT;x[2].observation.coordinate_label="accepted";x[2].observation.representation="categorical";x[2].observation.nature="decision";x[2].observation.schema="decision_v1";x[2].observation.values=NULL;x[2].observation.value_count=0;x[2].observation.unit="";
 vmar_adtr_archive *a=NULL,*b=NULL;CHECK(!vmar_adtr_engine_archive_v2(x,3,&a));FILE *f=tmpfile();CHECK(f);CHECK(!vmar_adtr_archive_write(a,f));rewind(f);CHECK(!vmar_adtr_archive_read(f,&b));fclose(f);
 vmar_adtr_record r;CHECK(!vmar_adtr_trajectory_get(vmar_adtr_archive_trajectory(b),1,&r));CHECK(r.observation.value_count==2&&r.observation.values[1]==4&&strstr(r.observation.namespace_id,h));CHECK(!vmar_adtr_trajectory_get(vmar_adtr_archive_trajectory(b),2,&r));CHECK(!strcmp(r.observation.coordinate_label,"accepted")&&r.observation.value_count==0);int p=0;CHECK(!vmar_adtr_trajectory_precedes(vmar_adtr_archive_trajectory(b),"a","b",&p)&&p);CHECK(vmar_adtr_archive_check_count(b)==3);vmar_adtr_trace_result t;CHECK(!vmar_adtr_archive_trace_recovered(a,b,&t)&&t.aggregate_lower==1&&t.aggregate_upper==1);vmar_adtr_archive_release(a);vmar_adtr_archive_release(b);
 a=NULL;x[1].fingerprint="bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb";CHECK(vmar_adtr_engine_archive_v2(x,3,&a)!=0&&a==NULL);x[1].fingerprint="invalid";CHECK(vmar_adtr_engine_archive_v2(x,3,&a)!=0&&a==NULL);puts("F9-Final vector/event recovery and version separation PASS");return 0;
}
