#include "vmar_adtr/trajectory_archive.h"
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include <math.h>
#include <stdint.h>
#define OK VMAR_ADTR_OK
#define ARG VMAR_ADTR_ERR_ARGUMENT
#define MEM VMAR_ADTR_ERR_MEMORY
#define STATE VMAR_ADTR_ERR_STATE
#define NF VMAR_ADTR_ERR_NOT_FOUND
#define OVER VMAR_ADTR_ERR_OVERFLOW
#define LIMIT (64u*1024u*1024u)
#define MAX_ROWS 10000u
#define MAX_STR 65536u
#define MAX_VECTOR 10000u
#define FIELDS(X) X(record_id) X(namespace_id) X(point_id) X(object_id) X(run_id) X(context) X(representation) X(role) X(function) X(nature) X(coordinate_label) X(schema) X(unit) X(source) X(route) X(artifact) X(justification) X(sha256)
typedef struct {char *unit;vmar_adtr_artifact_policy policy;} meta;
typedef struct {vmar_adtr_check c;unsigned char *bytes;char computed[65];} event;
struct vmar_adtr_archive {vmar_adtr_trajectory *t;meta *m;size_t n;event **events;size_t ne,payload_size;};
static int binary64(void);
static const char *nz(const char *s){return s?s:"";}
static int eq(const char *a,const char *b){return !strcmp(nz(a),nz(b));}
static int clean(const char *s){size_t n=0;for(const unsigned char *p=(const unsigned char*)nz(s);*p;p++){if(*p<32||*p==127||++n>MAX_STR)return 0;}return 1;}
static char *dupstr(const char *s){size_t n=strlen(nz(s))+1;char *p=malloc(n);if(p)memcpy(p,nz(s),n);return p;}
static void freeevent(event *e){if(e){free((void*)e->c.record_id);free((void*)e->c.verifier);free((void*)e->c.context);free(e->bytes);free(e);}}
vmar_adtr_status vmar_adtr_archive_create(vmar_adtr_archive **out){if(!out||!binary64())return ARG;vmar_adtr_archive *a=calloc(1,sizeof *a);if(!a)return MEM;vmar_adtr_status s=vmar_adtr_trajectory_create(&a->t);if(s!=OK){free(a);return s;}a->payload_size=24;*out=a;return OK;}
void vmar_adtr_archive_release(vmar_adtr_archive *a){if(a){for(size_t i=0;i<a->n;i++)free(a->m[i].unit);for(size_t i=0;i<a->ne;i++)freeevent(a->events[i]);free(a->m);free(a->events);vmar_adtr_trajectory_release(a->t);free(a);}}
const vmar_adtr_trajectory *vmar_adtr_archive_trajectory(const vmar_adtr_archive *a){return a?a->t:NULL;}
vmar_adtr_status vmar_adtr_archive_append(vmar_adtr_archive *a,const vmar_adtr_observation *o,const char *unit,vmar_adtr_artifact_policy policy){if(!a||!o||(unsigned)policy>1||!clean(unit)||((o->coordinate_kind<=VMAR_ADTR_COORD_REVISION)!=(*nz(unit)!=0)))return ARG;if(a->n>=MAX_ROWS||o->value_count>MAX_VECTOR||o->predecessor_count>MAX_ROWS)return OVER;
#define VALID(x) if(!clean(o->x))return ARG;
 FIELDS(VALID)
#undef VALID
 if(o->predecessor_count&&!o->predecessors)return ARG;
 size_t cost=24+8+strlen(nz(unit))+8+8+o->value_count*8+8;
#define COST(x) cost+=8+strlen(nz(o->x));
 FIELDS(COST)
#undef COST
 for(size_t i=0;i<o->predecessor_count;i++){if(!clean(o->predecessors[i]))return ARG;size_t add=8+strlen(nz(o->predecessors[i]));if(cost>LIMIT||add>LIMIT-cost)return OVER;cost+=add;}
 if(cost>LIMIT-64-a->payload_size)return OVER;
 char *u=dupstr(unit);if(!u)return MEM;meta *m=realloc(a->m,(a->n+1)*sizeof *m);if(!m){free(u);return MEM;}a->m=m;vmar_adtr_status s=vmar_adtr_trajectory_append(a->t,o);if(s!=OK){free(u);return s;}a->m[a->n++]=(meta){u,policy};a->payload_size+=cost;return OK;}
vmar_adtr_status vmar_adtr_archive_metadata(const vmar_adtr_archive *a,size_t i,const char **unit,vmar_adtr_artifact_policy *p){if(!a||!unit||!p)return ARG;if(i>=a->n)return NF;*unit=a->m[i].unit;*p=a->m[i].policy;return OK;}
vmar_adtr_status vmar_adtr_archive_verify(vmar_adtr_archive *a,const char *id,const char *verifier,const char *context,const void *bytes,size_t len){if(!a||!id||!*nz(verifier)||!*nz(context)||!clean(verifier)||!clean(context)||(!bytes&&len))return ARG;if(!clean(id))return ARG;size_t overhead=32+strlen(id)+strlen(verifier)+strlen(context);if(a->ne>=MAX_ROWS||overhead>LIMIT-64-a->payload_size||len>LIMIT-64-a->payload_size-overhead)return OVER;size_t i;vmar_adtr_status s=vmar_adtr_trajectory_find(a->t,id,&i);if(s!=OK)return s;vmar_adtr_record r;s=vmar_adtr_trajectory_get(a->t,i,&r);if(s!=OK)return s;if(!*r.observation.sha256)return STATE;
 event *e=calloc(1,sizeof *e);if(!e)return MEM;e->c.record_id=dupstr(id);e->c.verifier=dupstr(verifier);e->c.context=dupstr(context);e->c.expected=r.observation.sha256;e->c.computed=e->computed;e->c.ordinal=a->ne;e->c.byte_count=len;e->bytes=malloc(len?len:1);if(!e->c.record_id||!e->c.verifier||!e->c.context||!e->bytes){freeevent(e);return MEM;}if(len)memcpy(e->bytes,bytes,len);s=vmar_adtr_sha256(e->bytes,len,e->computed);if(s!=OK){freeevent(e);return s;}event **v=realloc(a->events,(a->ne+1)*sizeof *v);if(!v){freeevent(e);return MEM;}a->events=v;s=vmar_adtr_trajectory_verify(a->t,id,e->bytes,len,&e->c.integrity);if(s!=OK){freeevent(e);return s;}a->events[a->ne++]=e;a->payload_size+=overhead+len;return OK;}
size_t vmar_adtr_archive_check_count(const vmar_adtr_archive *a){return a?a->ne:0;}
vmar_adtr_status vmar_adtr_archive_get_check(const vmar_adtr_archive *a,size_t i,vmar_adtr_check *out){if(!a||!out)return ARG;if(i>=a->ne)return NF;*out=a->events[i]->c;return OK;}
vmar_adtr_status vmar_adtr_archive_check_bytes(const vmar_adtr_archive *a,size_t i,const void **bytes,size_t *len){if(!a||!bytes||!len)return ARG;if(i>=a->ne)return NF;*bytes=a->events[i]->bytes;*len=a->events[i]->c.byte_count;return OK;}
/* Bounded canonical payload in memory. All lengths are big-endian uint64,
 * numeric fields IEEE binary64; SHA footer covers payload, not authenticity. */
typedef struct {unsigned char *p;size_t n,cap,pos;int bad;} buf;
static void put(buf *b,const void *p,size_t n){if(b->bad||n>LIMIT-b->n){b->bad=1;return;}if(b->n+n>b->cap){size_t cap=b->cap?b->cap:256;while(cap<b->n+n)cap*=2;unsigned char *q=realloc(b->p,cap);if(!q){b->bad=1;return;}b->p=q;b->cap=cap;}if(n)memcpy(b->p+b->n,p,n);b->n+=n;}
static void uput(buf *b,uint64_t v){unsigned char x[8];for(int i=7;i>=0;i--){x[i]=(unsigned char)v;v>>=8;}put(b,x,8);}
static void dput(buf *b,double v){uint64_t x;memcpy(&x,&v,8);uput(b,x);}
static void sput(buf *b,const char *s){size_t n=strlen(nz(s));uput(b,n);put(b,nz(s),n);}
static const unsigned char *take(buf *b,size_t n){if(b->bad||n>b->n-b->pos){b->bad=1;return NULL;}const unsigned char *p=b->p+b->pos;b->pos+=n;return p;}
static uint64_t uget(buf *b){const unsigned char *p=take(b,8);uint64_t v=0;if(p)for(int i=0;i<8;i++)v=(v<<8)|p[i];return v;}
static double dget(buf *b){uint64_t x=uget(b);double v;memcpy(&v,&x,8);return v;}
static char *sget(buf *b){uint64_t n=uget(b);if(n>MAX_STR){b->bad=1;return NULL;}const unsigned char *p=take(b,(size_t)n);if(!p||memchr(p,0,(size_t)n)){b->bad=1;return NULL;}char *s=malloc((size_t)n+1);if(!s){b->bad=1;return NULL;}memcpy(s,p,(size_t)n);s[n]=0;return s;}
static int binary64(void){return sizeof(double)==8&&DBL_MANT_DIG==53&&DBL_MAX_EXP==1024;}
static void encode(const vmar_adtr_archive *a,buf *b){put(b,"ADTRAR01",8);uput(b,a->n);uput(b,a->ne);for(size_t i=0;i<a->n;i++){vmar_adtr_record r;if(vmar_adtr_trajectory_get(a->t,i,&r)!=OK){b->bad=1;return;}const vmar_adtr_observation *o=&r.observation;uput(b,o->kind);uput(b,o->coordinate_kind);dput(b,o->coordinate);
#define WRITE(x) sput(b,o->x);
 FIELDS(WRITE)
#undef WRITE
 sput(b,a->m[i].unit);uput(b,a->m[i].policy);uput(b,o->value_count);for(size_t j=0;j<o->value_count;j++)dput(b,o->values[j]);uput(b,o->predecessor_count);for(size_t j=0;j<o->predecessor_count;j++)sput(b,o->predecessors[j]);}
 for(size_t i=0;i<a->ne;i++){event *e=a->events[i];sput(b,e->c.record_id);sput(b,e->c.verifier);sput(b,e->c.context);uput(b,e->c.byte_count);put(b,e->bytes,e->c.byte_count);}}
vmar_adtr_status vmar_adtr_archive_write(const vmar_adtr_archive *a,FILE *f){if(!a||!f||!binary64())return ARG;buf b={0};encode(a,&b);char h[65];vmar_adtr_status s=STATE;if(!b.bad&&b.n<=LIMIT-64&&vmar_adtr_sha256(b.p,b.n,h)==OK&&fwrite(b.p,1,b.n,f)==b.n&&fwrite(h,1,64,f)==64&&!ferror(f))s=OK;free(b.p);return s;}
static int decode_row(buf *b,vmar_adtr_archive *a){vmar_adtr_observation o={0};uint64_t k=uget(b),c=uget(b);o.coordinate=dget(b);o.kind=(vmar_adtr_record_kind)k;o.coordinate_kind=(vmar_adtr_coordinate_kind)c;
#define READ(x) o.x=sget(b);
 FIELDS(READ)
#undef READ
 char *unit=sget(b);uint64_t policy=uget(b),nv=uget(b);double *v=NULL;char **parents=NULL;uint64_t np=0;int good=0;if(b->bad||k>3||c>5||policy>1||nv>MAX_VECTOR)goto end;if(nv){v=calloc((size_t)nv,sizeof *v);if(!v)goto end;for(size_t j=0;j<nv;j++)v[j]=dget(b);}o.values=v;o.value_count=(size_t)nv;np=uget(b);if(b->bad||np>MAX_ROWS)goto end;if(np){parents=calloc((size_t)np,sizeof *parents);if(!parents)goto end;for(size_t j=0;j<np;j++)parents[j]=sget(b);}o.predecessors=(const char *const*)parents;o.predecessor_count=(size_t)np;if(!b->bad&&vmar_adtr_archive_append(a,&o,unit,(vmar_adtr_artifact_policy)policy)==OK)good=1;
end:
#define FREE(x) free((void*)o.x);
 FIELDS(FREE)
#undef FREE
 free(unit);free(v);if(parents){for(size_t j=0;j<np;j++)free(parents[j]);free(parents);}return good;}
vmar_adtr_status vmar_adtr_archive_read(FILE *f,vmar_adtr_archive **out){if(!f||!out||!binary64())return ARG;buf b={0};unsigned char chunk[8192];size_t n;while((n=fread(chunk,1,sizeof chunk,f))){put(&b,chunk,n);if(b.bad)break;}vmar_adtr_archive *a=NULL;vmar_adtr_status s=STATE;char h[65];if(b.bad||ferror(f)||b.n<88)goto end;b.n-=64;if(vmar_adtr_sha256(b.p,b.n,h)!=OK||memcmp(h,b.p+b.n,64))goto end;const unsigned char *magic=take(&b,8);if(!magic||memcmp(magic,"ADTRAR01",8))goto end;uint64_t nr=uget(&b),ne=uget(&b);if(b.bad||nr>MAX_ROWS||ne>MAX_ROWS)goto end;if(vmar_adtr_archive_create(&a)!=OK)goto end;for(size_t i=0;i<nr;i++)if(!decode_row(&b,a))goto end;for(size_t i=0;i<ne;i++){char *id=sget(&b),*ver=sget(&b),*ctx=sget(&b);uint64_t len=uget(&b);const unsigned char *bytes=len<=LIMIT?take(&b,(size_t)len):NULL;int good=!b.bad&&bytes&&vmar_adtr_archive_verify(a,id,ver,ctx,bytes,(size_t)len)==OK;free(id);free(ver);free(ctx);if(!good)goto end;}if(b.bad||b.pos!=b.n)goto end;buf canonical={0};encode(a,&canonical);int same=!canonical.bad&&canonical.n==b.n&&!memcmp(canonical.p,b.p,b.n);free(canonical.p);if(!same)goto end;*out=a;a=NULL;s=OK;end:vmar_adtr_archive_release(a);free(b.p);return s;}
/* Structural consistency is per record: same point + schema requires same
 * vector width and unit; same point + numeric coordinate kind same unit.
 * This intentionally flags declared changes for review, not semantic error. */
static int compatible(const vmar_adtr_observation *x,const vmar_adtr_observation *y,const meta *mx,const meta *my){if(!eq(x->namespace_id,y->namespace_id)||!eq(x->point_id,y->point_id))return 1;if(x->value_count&&y->value_count&&eq(x->schema,y->schema)&&(x->value_count!=y->value_count||!eq(x->unit,y->unit)))return 0;if(x->coordinate_kind==y->coordinate_kind&&x->coordinate_kind<=VMAR_ADTR_COORD_REVISION&&!eq(mx->unit,my->unit))return 0;return 1;}
vmar_adtr_status vmar_adtr_archive_trace(const vmar_adtr_archive *a,vmar_adtr_trace_result *out){if(!a||!out)return ARG;if(!a->n)return STATE;vmar_adtr_trace_result x={0};size_t required=0,declared=0,match=0,unknown=0;for(size_t i=0;i<a->n;i++){vmar_adtr_record r;vmar_adtr_trajectory_get(a->t,i,&r);const vmar_adtr_observation *o=&r.observation;x.lower[0]+=*o->source&&*o->route;x.lower[3]+=*o->justification!=0;if(a->m[i].policy==VMAR_ADTR_ARTIFACT_REQUIRED){required++;declared+=*o->artifact&&*o->sha256;match+=r.integrity==VMAR_ADTR_ARTIFACT_MATCH;unknown+=r.integrity<=VMAR_ADTR_ARTIFACT_DECLARED;}int good=1;for(size_t j=0;j<a->n&&good;j++){vmar_adtr_record q;vmar_adtr_trajectory_get(a->t,j,&q);good=compatible(o,&q.observation,&a->m[i],&a->m[j]);}x.lower[4]+=good;}
 for(size_t i=0;i<6;i++){if(i==1||i==2)continue;if(i==5){x.upper[i]=1;continue;}x.lower[i]/=(double)a->n;x.upper[i]=x.lower[i];}if(required){x.lower[1]=x.upper[1]=(double)declared/required;x.lower[2]=(double)match/required;x.upper[2]=(double)(match+unknown)/required;}else{x.lower[1]=x.upper[1]=x.lower[2]=x.upper[2]=NAN;}
 for(size_t i=0;i<6;i++){if(isnan(x.lower[i]))continue;x.applicable++;x.identified+=x.lower[i]==x.upper[i];x.aggregate_lower+=x.lower[i];x.aggregate_upper+=x.upper[i];}x.aggregate_lower/=x.applicable;x.aggregate_upper/=x.applicable;x.coverage=(double)x.identified/x.applicable;*out=x;return OK;}
vmar_adtr_status vmar_adtr_archive_trace_recovered(const vmar_adtr_archive *a,const vmar_adtr_archive *recovered,vmar_adtr_trace_result *out){if(!a||!recovered||a==recovered||!out)return ARG;vmar_adtr_trace_result t;vmar_adtr_status s=vmar_adtr_archive_trace(a,&t);if(s!=OK)return s;buf x={0},y={0};encode(a,&x);encode(recovered,&y);if(x.bad||y.bad){free(x.p);free(y.p);return STATE;}double match=x.n==y.n&&!memcmp(x.p,y.p,x.n);free(x.p);free(y.p);t.lower[5]=t.upper[5]=match;t.aggregate_lower=0;t.aggregate_upper=0;for(size_t i=0;i<6;i++)if(!isnan(t.lower[i])){t.aggregate_lower+=t.lower[i];t.aggregate_upper+=t.upper[i];}t.aggregate_lower/=t.applicable;t.aggregate_upper/=t.applicable;t.identified++;t.coverage=(double)t.identified/t.applicable;*out=t;return OK;}
static vmar_adtr_status bridge(const vmar_adtr_archive *a,const vmar_adtr_archive *recovered,const vmar_adtr_evidence_dimension d[6],const double w[6],vmar_adtr_trace_maturity *out){if(!a||!d||!out)return ARG;vmar_adtr_trace_result t;vmar_adtr_status s=recovered?vmar_adtr_archive_trace_recovered(a,recovered,&t):vmar_adtr_archive_trace(a,&t);if(s!=OK)return s;vmar_adtr_evidence_dimension x[6];memcpy(x,d,sizeof x);x[0]=(vmar_adtr_evidence_dimension){t.aggregate_lower==t.aggregate_upper?VMAR_ADTR_EVIDENCE_CONFIRMED:VMAR_ADTR_EVIDENCE_UNKNOWN,t.aggregate_lower,"archive","traceability_interval_v1","archive_snapshot","partial structural traceability"};vmar_adtr_trace_maturity y;s=vmar_adtr_science_compute(x,w,&y.conservative);if(s!=OK)return s;double alpha=y.conservative.normalized_weights[0];y.lower=y.conservative.lower;y.upper=y.conservative.upper;if(x[0].state==VMAR_ADTR_EVIDENCE_UNKNOWN){y.lower+=alpha*t.aggregate_lower;y.upper-=alpha*(1-t.aggregate_upper);}*out=y;return OK;}

vmar_adtr_status vmar_adtr_archive_maturity(const vmar_adtr_archive *a,const vmar_adtr_evidence_dimension d[6],const double w[6],vmar_adtr_trace_maturity *out){return bridge(a,NULL,d,w,out);}
vmar_adtr_status vmar_adtr_archive_maturity_recovered(const vmar_adtr_archive *a,const vmar_adtr_archive *r,const vmar_adtr_evidence_dimension d[6],const double w[6],vmar_adtr_trace_maturity *out){if(!r)return ARG;return bridge(a,r,d,w,out);}
