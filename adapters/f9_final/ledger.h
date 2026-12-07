#ifndef F9_FINAL_LEDGER_H
#define F9_FINAL_LEDGER_H
#include "vmar_adtr/engine_observation_v2.h"
#include "vmar_adtr/network_science.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#define F9N 512
/* Fixed bounded fixture memory. All samples are stable until archive creation. */
typedef struct {
 vmar_adtr_engine_sample_v2 s[F9N];
 char id[F9N][80],ev[F9N][1024],label[F9N][80],point[F9N][80],object[F9N][80],parent_id[F9N][80];
 double vals[F9N][16];
 const char *parent[F9N];size_t n;
 const char *fingerprint,*run;
} ledger;
static int add(ledger *l,const char *engine,const char *revision,const char *id,const char *point,const char *object,const char *context,const char *function,const char *schema,const char *unit,const char *route,vmar_adtr_coordinate_kind coord,double k,const char *label,const double *v,size_t n,const char *parent,const char *evidence){
 if(l->n>=F9N||n>16||strlen(id)>=80||strlen(point)>=80||strlen(object)>=80||(parent&&strlen(parent)>=80)||strlen(evidence)>=1024||(label&&strlen(label)>=80))return 1;
 size_t i=l->n;strcpy(l->id[i],id);strcpy(l->ev[i],evidence);if(label)strcpy(l->label[i],label);if(n)memcpy(l->vals[i],v,n*sizeof(double));strcpy(l->point[i],point);strcpy(l->object[i],object);if(parent)strcpy(l->parent_id[i],parent);l->parent[i]=parent?l->parent_id[i]:NULL;
 vmar_adtr_observation o={.record_id=l->id[i],.point_id=l->point[i],.object_id=l->object[i],.run_id=l->run,.context=context,.representation=n>1?"vector":n?"scalar":"categorical",.role="observed_output",.function=function,.nature=n?"numeric":"decision",.kind=n?VMAR_ADTR_RECORD_OBSERVATION:VMAR_ADTR_RECORD_EVENT,.coordinate_kind=coord,.coordinate=k,.coordinate_label=label?l->label[i]:NULL,.schema=schema,.unit=unit,.values=n?l->vals[i]:NULL,.value_count=n,.route=route,.justification="native controlled experiment; row evidence supplied",.predecessors=parent?&l->parent[i]:NULL,.predecessor_count=parent?1:0};
 l->s[i]=(vmar_adtr_engine_sample_v2){engine,revision,l->fingerprint,o,coord==VMAR_ADTR_COORD_TIME?"model_time":coord==VMAR_ADTR_COORD_ITERATION?"iteration":coord==VMAR_ADTR_COORD_REVISION?"revision":"",l->ev[i],strlen(l->ev[i])};l->n++;return 0;
}
static int persist(ledger *l,const char *path,const char *tsv,vmar_adtr_archive **out){
 FILE *f=NULL,*t=NULL;vmar_adtr_archive *a=NULL,*b=NULL;int rc=1;
 if(vmar_adtr_engine_archive_v2(l->s,l->n,&a))goto done;
 f=fopen(path,"wb+");if(!f||vmar_adtr_archive_write(a,f)||fflush(f)||fseek(f,0,SEEK_SET)||vmar_adtr_archive_read(f,&b))goto done;
 vmar_adtr_trace_result tr;if(vmar_adtr_archive_trace_recovered(a,b,&tr)||tr.aggregate_lower!=1||tr.aggregate_upper!=1)goto done;
 t=fopen(tsv,"wb");if(!t||vmar_adtr_trajectory_export(vmar_adtr_archive_trajectory(b),t)||fflush(t))goto done;
 printf("F9-Final generalized native capture: %zu records T=[%.6f,%.6f]\n",l->n,tr.aggregate_lower,tr.aggregate_upper);*out=b;b=NULL;rc=0;
 done:if(f&&fclose(f))rc=1;if(t&&fclose(t))rc=1;vmar_adtr_archive_release(a);vmar_adtr_archive_release(b);return rc;
}
#endif
