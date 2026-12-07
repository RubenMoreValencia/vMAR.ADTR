#include "vmar_adtr/trajectory.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define OK VMAR_ADTR_OK
#define ARG VMAR_ADTR_ERR_ARGUMENT
#define MEM VMAR_ADTR_ERR_MEMORY
#define OVER VMAR_ADTR_ERR_OVERFLOW
#define STATE VMAR_ADTR_ERR_STATE
#define NF VMAR_ADTR_ERR_NOT_FOUND
#define NUM VMAR_ADTR_ERR_NUMERIC
#define STRINGS(X) X(record_id) X(namespace_id) X(point_id) X(object_id) X(run_id) X(context) X(representation) X(role) X(function) X(nature) X(coordinate_label) X(schema) X(unit) X(source) X(route) X(artifact) X(justification) X(sha256)
struct vmar_adtr_trajectory {vmar_adtr_record *rows;size_t n,cap;};
static const char *nz(const char *s){return s?s:"";}
static int present(const char *s){return s&&*s;}
static int clean(const char *s){for(const unsigned char *p=(const unsigned char*)nz(s);*p;p++)if(*p<32||*p==127)return 0;return 1;}
static int eq(const char *a,const char *b){return strcmp(nz(a),nz(b))==0;}
static int digest(const char *s){if(!present(s)||strlen(s)!=64)return 0;for(size_t i=0;i<64;i++)if(!strchr("0123456789abcdef",s[i]))return 0;return 1;}
static char *copy(const char *s){size_t n=strlen(nz(s))+1;char *p=malloc(n);if(p)memcpy(p,nz(s),n);return p;}
static void clear(vmar_adtr_observation *o){
#define FREE(x) free((void*)o->x);
 STRINGS(FREE)
#undef FREE
 free((void*)o->values);if(o->predecessors){for(size_t j=0;j<o->predecessor_count;j++)free((void*)o->predecessors[j]);free((void*)o->predecessors);}
}
vmar_adtr_status vmar_adtr_trajectory_create(vmar_adtr_trajectory **out){if(!out)return ARG;vmar_adtr_trajectory *t=calloc(1,sizeof *t);if(!t)return MEM;*out=t;return OK;}
void vmar_adtr_trajectory_release(vmar_adtr_trajectory *t){if(t){for(size_t i=0;i<t->n;i++)clear(&t->rows[i].observation);free(t->rows);free(t);}}
vmar_adtr_status vmar_adtr_trajectory_find(const vmar_adtr_trajectory *t,const char *id,size_t *out){if(!t||!present(id)||!out)return ARG;for(size_t i=0;i<t->n;i++)if(eq(t->rows[i].observation.record_id,id)){*out=i;return OK;}return NF;}
static int same(const vmar_adtr_observation *a,const vmar_adtr_observation *b){return eq(a->namespace_id,b->namespace_id)&&eq(a->point_id,b->point_id);}
vmar_adtr_status vmar_adtr_trajectory_append(vmar_adtr_trajectory *t,const vmar_adtr_observation *o){
 if(!t||!o)return ARG;
#define CLEAN(x) if(!clean(o->x))return ARG;
 STRINGS(CLEAN)
#undef CLEAN
 if(!present(o->record_id)||!present(o->namespace_id)||!present(o->point_id)||!present(o->object_id)||!present(o->run_id)||!present(o->context)||!present(o->representation)||!present(o->role)||!present(o->function)||!present(o->nature))return ARG;
 if((unsigned)o->kind>VMAR_ADTR_RECORD_TRANSFORMATION||(unsigned)o->coordinate_kind>VMAR_ADTR_COORD_TRANSFORMATION)return ARG;
 if(o->coordinate_kind<=VMAR_ADTR_COORD_REVISION){if(!isfinite(o->coordinate))return NUM;if(o->coordinate_kind!=VMAR_ADTR_COORD_TIME&&(o->coordinate<0||o->coordinate>9007199254740991.0||floor(o->coordinate)!=o->coordinate))return NUM;if(present(o->coordinate_label))return ARG;}else if(!present(o->coordinate_label))return ARG;
 if(o->value_count>SIZE_MAX/sizeof(double)||o->predecessor_count>SIZE_MAX/sizeof(char*))return OVER;
 if((o->value_count&&(!o->values||!present(o->schema)||!present(o->unit)))||(!o->value_count&&o->kind==VMAR_ADTR_RECORD_OBSERVATION)|| (o->predecessor_count&&!o->predecessors))return ARG;
 for(size_t i=0;i<o->value_count;i++)if(!isfinite(o->values[i]))return NUM;
 if(present(o->sha256)&&(!digest(o->sha256)||!present(o->artifact)))return ARG;
 size_t idx;if(vmar_adtr_trajectory_find(t,o->record_id,&idx)==OK)return STATE;
 for(size_t i=0;i<o->predecessor_count;i++){if(!present(o->predecessors[i])||!clean(o->predecessors[i]))return ARG;if(vmar_adtr_trajectory_find(t,o->predecessors[i],&idx)!=OK)return NF;if(!same(o,&t->rows[idx].observation))return ARG;for(size_t j=0;j<i;j++)if(eq(o->predecessors[i],o->predecessors[j]))return ARG;}
 vmar_adtr_observation x={0};x.kind=o->kind;x.coordinate_kind=o->coordinate_kind;x.coordinate=o->coordinate_kind<=VMAR_ADTR_COORD_REVISION?o->coordinate:0;x.value_count=o->value_count;x.predecessor_count=o->predecessor_count;
#define COPY(xfield) x.xfield=copy(o->xfield);if(!x.xfield)goto fail;
 STRINGS(COPY)
#undef COPY
 if(x.value_count){double *v=malloc(x.value_count*sizeof *v);if(!v)goto fail;memcpy(v,o->values,x.value_count*sizeof *v);x.values=v;}
 if(x.predecessor_count){const char **p=calloc(x.predecessor_count,sizeof *p);if(!p)goto fail;x.predecessors=p;for(size_t i=0;i<x.predecessor_count;i++){p[i]=copy(o->predecessors[i]);if(!p[i])goto fail;}}
 if(t->n==t->cap){if(t->cap>SIZE_MAX/2/sizeof *t->rows){clear(&x);return OVER;}size_t cap=t->cap?t->cap*2:8;vmar_adtr_record *p=realloc(t->rows,cap*sizeof *p);if(!p)goto fail;t->rows=p;t->cap=cap;}
 t->rows[t->n++]=(vmar_adtr_record){x,present(x.sha256)?VMAR_ADTR_ARTIFACT_DECLARED:VMAR_ADTR_ARTIFACT_ABSENT};return OK;
fail:clear(&x);return MEM;
}
vmar_adtr_status vmar_adtr_trajectory_count(const vmar_adtr_trajectory *t,size_t *out){if(!t||!out)return ARG;*out=t->n;return OK;}
vmar_adtr_status vmar_adtr_trajectory_get(const vmar_adtr_trajectory *t,size_t index,vmar_adtr_record *out){if(!t||!out)return ARG;if(index>=t->n)return NF;*out=t->rows[index];return OK;}
vmar_adtr_status vmar_adtr_trajectory_precedes(const vmar_adtr_trajectory *t,const char *a,const char *b,int *out){if(!t||!out)return ARG;size_t ia,ib;vmar_adtr_status s=vmar_adtr_trajectory_find(t,a,&ia);if(s!=OK)return s;s=vmar_adtr_trajectory_find(t,b,&ib);if(s!=OK)return s;if(ia>=ib){*out=0;return OK;}unsigned char *seen=calloc(ib+1,1);if(!seen)return MEM;seen[ib]=1;for(size_t i=ib;i>ia;i--)if(seen[i]){const vmar_adtr_observation *o=&t->rows[i].observation;for(size_t j=0;j<o->predecessor_count;j++){size_t p;if(vmar_adtr_trajectory_find(t,o->predecessors[j],&p)!=OK){free(seen);return STATE;}seen[p]=1;}}*out=seen[ia]!=0;free(seen);return OK;}
vmar_adtr_status vmar_adtr_trajectory_summarize(const vmar_adtr_trajectory *t,vmar_adtr_trajectory_summary *out){if(!t||!out)return ARG;vmar_adtr_trajectory_summary x={0};x.records=t->n;for(size_t i=0;i<t->n;i++){const vmar_adtr_record *r=&t->rows[i];const vmar_adtr_observation *o=&r->observation;if(!o->predecessor_count)x.roots++;if(o->predecessor_count>SIZE_MAX-x.edges)return OVER;x.edges+=o->predecessor_count;if(present(o->source)&&present(o->route)&&present(o->artifact)&&present(o->justification))x.complete_provenance++;switch(r->integrity){case VMAR_ADTR_ARTIFACT_ABSENT:x.absent++;break;case VMAR_ADTR_ARTIFACT_DECLARED:x.declared++;break;case VMAR_ADTR_ARTIFACT_MATCH:x.matched++;break;case VMAR_ADTR_ARTIFACT_MISMATCH:x.mismatched++;break;}}*out=x;return OK;}
vmar_adtr_status vmar_adtr_trajectory_verify(vmar_adtr_trajectory *t,const char *id,const void *bytes,size_t len,vmar_adtr_integrity *out){if(!out||(!bytes&&len))return ARG;size_t i;vmar_adtr_status s=vmar_adtr_trajectory_find(t,id,&i);if(s!=OK)return s;vmar_adtr_record *r=&t->rows[i];if(!present(r->observation.sha256))return STATE;char hex[65];s=vmar_adtr_sha256(bytes,len,hex);if(s!=OK)return s;r->integrity=eq(hex,r->observation.sha256)?VMAR_ADTR_ARTIFACT_MATCH:VMAR_ADTR_ARTIFACT_MISMATCH;*out=r->integrity;return OK;}
vmar_adtr_status vmar_adtr_trajectory_export(const vmar_adtr_trajectory *t,FILE *stream){if(!t||!stream)return ARG;
#define PRINT(...) if(fprintf(stream,__VA_ARGS__)<0)return STATE;
 PRINT("profile\t%s\n",VMAR_ADTR_TRAJECTORY_PROFILE)
 for(size_t i=0;i<t->n;i++){const vmar_adtr_record *r=&t->rows[i];const vmar_adtr_observation *o=&r->observation;PRINT("record\t%zu\t%d\t%d\t%.17g\t%d\t%zu\t%zu",i,(int)o->kind,(int)o->coordinate_kind,o->coordinate,(int)r->integrity,o->value_count,o->predecessor_count)
#define FIELD(x) PRINT("\t%s",o->x)
 STRINGS(FIELD)
#undef FIELD
 PRINT("\n") for(size_t j=0;j<o->value_count;j++){PRINT("value\t%zu\t%zu\t%.17g\n",i,j,o->values[j])}for(size_t j=0;j<o->predecessor_count;j++){PRINT("edge\t%s\t%s\n",o->predecessors[j],o->record_id)}}
#undef PRINT
 return ferror(stream)?STATE:OK;}
