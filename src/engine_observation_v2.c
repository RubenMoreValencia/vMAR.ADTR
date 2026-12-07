#include "vmar_adtr/engine_observation_v2.h"
#include <string.h>
#include <stdio.h>
static int text(const char *s){return s&&*s;}
static int hex(const char *s){return s&&strlen(s)==64&&strspn(s,"0123456789abcdef")==64;}
vmar_adtr_status vmar_adtr_engine_archive_v2(const vmar_adtr_engine_sample_v2 *samples,size_t count,vmar_adtr_archive **out){
 if(!samples||!count||!out)return VMAR_ADTR_ERR_ARGUMENT;
 vmar_adtr_archive *a=NULL; vmar_adtr_status s=vmar_adtr_archive_create(&a);if(s)return s;
 for(size_t i=0;i<count;i++){
  const vmar_adtr_engine_sample_v2 *x=&samples[i]; vmar_adtr_observation o=x->observation;char ns[512],digest[65];
  if(!text(x->engine)||!text(x->revision)||!hex(x->fingerprint)||!text(o.point_id)||!text(o.object_id)||!text(o.run_id)||!text(o.schema)||!text(o.route)||!text(o.justification)||!x->evidence||!x->evidence_size){s=VMAR_ADTR_ERR_ARGUMENT;goto fail;}
  int n=snprintf(ns,sizeof ns,"%zu:%s%zu:%s%s",strlen(x->engine),x->engine,strlen(x->revision),x->revision,x->fingerprint);
  if(n<0||(size_t)n>=sizeof ns){s=VMAR_ADTR_ERR_OVERFLOW;goto fail;}
  o.namespace_id=ns;o.source=x->engine;o.artifact=o.record_id;
  s=vmar_adtr_sha256(x->evidence,x->evidence_size,digest);if(s)goto fail;o.sha256=digest;
  s=vmar_adtr_archive_append(a,&o,x->coordinate_unit,VMAR_ADTR_ARTIFACT_REQUIRED);if(s)goto fail;
  s=vmar_adtr_archive_verify(a,o.record_id,"F9.v2.capture",o.context,x->evidence,x->evidence_size);if(s)goto fail;
 }
 *out=a;return VMAR_ADTR_OK;
 fail:vmar_adtr_archive_release(a);return s;
}
