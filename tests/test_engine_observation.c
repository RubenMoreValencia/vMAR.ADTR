#include "vmar_adtr/engine_observation.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do {if(!(x)){fprintf(stderr,"failure line %d\n",__LINE__);return 1;}}while(0)
int main(void){
 const char bytes[]="native fixture";
 vmar_adtr_engine_sample x[2]={{.engine="engine",.revision="1",.run="run",.object="object",.channel="signal",.record="a",.context="ctx",.unit="m",.coordinate_unit="s",.route="public_api",.coordinate_kind=VMAR_ADTR_COORD_TIME,.coordinate=0,.value=2,.evidence=bytes,.evidence_size=sizeof bytes-1}};
 x[1]=x[0];x[1].record="b";x[1].parent="a";x[1].coordinate=1;x[1].value=3;
 vmar_adtr_archive *a=NULL,*b=NULL;CHECK(vmar_adtr_engine_archive(x,2,&a)==0);
 vmar_adtr_trajectory_summary z;CHECK(vmar_adtr_trajectory_summarize(vmar_adtr_archive_trajectory(a),&z)==0&&z.records==2&&z.edges==1&&z.matched==2);
 FILE *f=tmpfile();CHECK(f&&vmar_adtr_archive_write(a,f)==0);rewind(f);CHECK(vmar_adtr_archive_read(f,&b)==0);fclose(f);vmar_adtr_trace_result t;CHECK(vmar_adtr_archive_trace_recovered(a,b,&t)==0&&t.aggregate_lower==1);
 vmar_adtr_archive_release(b);vmar_adtr_archive_release(a);a=NULL;
 x[1].unit="kg";CHECK(vmar_adtr_engine_archive(x,2,&a)!=0&&a==NULL);x[1].unit="m";
 x[1].run="other";CHECK(vmar_adtr_engine_archive(x,2,&a)!=0&&a==NULL);x[1].run="run";
 x[1].parent="missing";CHECK(vmar_adtr_engine_archive(x,2,&a)!=0&&a==NULL);
 puts("F9 observation contract PASS");return 0;
}
