#include "vmar_adtr/engine_observation.h"
#include <stdio.h>
#include <string.h>
#define OK VMAR_ADTR_OK
#define ARG VMAR_ADTR_ERR_ARGUMENT
static int present(const char *s){return s&&*s;}
vmar_adtr_status vmar_adtr_engine_archive(const vmar_adtr_engine_sample *samples,size_t count,vmar_adtr_archive **out){
 if(!samples||!count||!out)return ARG;
 vmar_adtr_archive *a=NULL;vmar_adtr_status s=vmar_adtr_archive_create(&a);if(s)return s;
 for(size_t i=0;i<count;i++){
  const vmar_adtr_engine_sample *x=&samples[i];char ns[256],point[256],hash[65];
  if(!present(x->engine)||!present(x->revision)||!present(x->run)||!present(x->object)||!present(x->channel)||!present(x->record)||!present(x->context)||!present(x->unit)||!present(x->coordinate_unit)||!present(x->route)||!x->evidence||!x->evidence_size||(unsigned)x->coordinate_kind>VMAR_ADTR_COORD_REVISION){s=ARG;goto fail;}
  /* length-prefixed identities avoid delimiter ambiguity */
  int n=snprintf(ns,sizeof ns,"%zu:%s%zu:%s",strlen(x->engine),x->engine,strlen(x->revision),x->revision);
  int p=snprintf(point,sizeof point,"%zu:%s%zu:%s",strlen(x->object),x->object,strlen(x->channel),x->channel);
  if(n<0||p<0||(size_t)n>=sizeof ns||(size_t)p>=sizeof point){s=VMAR_ADTR_ERR_OVERFLOW;goto fail;}
  if(present(x->parent)){
   size_t j;vmar_adtr_record r;const vmar_adtr_trajectory *t=vmar_adtr_archive_trajectory(a);
   s=vmar_adtr_trajectory_find(t,x->parent,&j);if(s)goto fail;s=vmar_adtr_trajectory_get(t,j,&r);if(s)goto fail;
   const char *u;vmar_adtr_artifact_policy policy;s=vmar_adtr_archive_metadata(a,j,&u,&policy);if(s)goto fail;
   if(strcmp(r.observation.run_id,x->run)||strcmp(r.observation.unit,x->unit)||strcmp(u,x->coordinate_unit)||r.observation.coordinate_kind!=x->coordinate_kind){s=ARG;goto fail;}
  }
  s=vmar_adtr_sha256(x->evidence,x->evidence_size,hash);if(s)goto fail;
  vmar_adtr_observation o={.record_id=x->record,.namespace_id=ns,.point_id=point,.object_id=x->object,.run_id=x->run,.context=x->context,.representation="scalar",.role="observed_output",.function=x->channel,.nature="numeric",.kind=VMAR_ADTR_RECORD_OBSERVATION,.coordinate_kind=x->coordinate_kind,.coordinate=x->coordinate,.schema=x->channel,.unit=x->unit,.values=&x->value,.value_count=1,.source=x->engine,.route=x->route,.artifact=x->record,.justification="captured producer observation; not scientific validation",.sha256=hash,.predecessors=&x->parent,.predecessor_count=present(x->parent)?1:0};
  s=vmar_adtr_archive_append(a,&o,x->coordinate_unit,VMAR_ADTR_ARTIFACT_REQUIRED);if(s)goto fail;
  s=vmar_adtr_archive_verify(a,x->record,"F9.capture",x->context,x->evidence,x->evidence_size);if(s)goto fail;
 }
 *out=a;return OK;
fail:vmar_adtr_archive_release(a);return s;
}
