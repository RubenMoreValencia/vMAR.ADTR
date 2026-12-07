#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "vmar_adtr/maturity.h"
#include "fixture.h"
static const vmar_adtr_maturity_node nodes[]={{"y","punto_factual_observado",1},{"loss","senal_interna_transformacional",1},{"eta","senal_interna_transformacional",1}};
static const vmar_adtr_projection rows[]={{"y","S_obs","dato","entrada","medir","factual","a",""},{"loss","S_apr","loss","aprendizaje","medir","senal","b",""},{"eta","S_ctrl","tasa","control","ajustar","senal","c",""},{"y","S_learned","evidencia aprendida","salida","predecir","modelo","d",""}};
static const vmar_adtr_maturity_edge edges[]={{"y","loss","relacion_sistemico_funcional","a"},{"loss","eta","relacion_por_sistema","b"},{"loss","eta","relacion_dinamica_coordinada","c"},{"eta","y","acoplamiento_interpretado_fuerte","d"}};
int main(int argc,char **argv){vmar_adtr_maturity_result r; int emit=argc>1&&!strcmp(argv[1],"--csv");if(emit)puts("case,indicator,value,meets,weight,score,category,decision,l1,l2,l3,l4,l5,flags");
 for(size_t k=1;k<=4;k++){assert(vmar_adtr_maturity_compute(nodes,3,edges,k,rows,4,NULL,&r)==0);assert(r.met_count==14&&fabs(r.score-1)<1e-12);assert(r.levels[3]==(k>=3)&&r.levels[4]==(k>=4));if(emit)for(size_t i=0;i<14;i++)printf("full%zu,%s,%.17g,%d,%.17g,%.17g,%s,%s,%d,%d,%d,%d,%d,%u\n",k,vmar_adtr_maturity_indicator(i),r.value[i],r.meets[i],r.weight[i],r.score,r.category,r.decision,r.levels[0],r.levels[1],r.levels[2],r.levels[3],r.levels[4],r.interpretation_flags);}
 vmar_adtr_maturity_node sparse[]={{"y","punto_factual_observado",.5},{"loss","otro",.5}};assert(vmar_adtr_maturity_compute(sparse,2,edges,1,rows,1,NULL,&r)==0);assert(r.met_count==5);if(emit)for(size_t i=0;i<14;i++)printf("sparse,%s,%.17g,%d,%.17g,%.17g,%s,%s,%d,%d,%d,%d,%d,%u\n",vmar_adtr_maturity_indicator(i),r.value[i],r.meets[i],r.weight[i],r.score,r.category,r.decision,r.levels[0],r.levels[1],r.levels[2],r.levels[3],r.levels[4],r.interpretation_flags);
 double w[14]={0};assert(vmar_adtr_maturity_compute(nodes,3,edges,1,rows,4,w,&r)==VMAR_ADTR_ERR_NUMERIC);w[0]=-1;assert(vmar_adtr_maturity_compute(nodes,3,edges,1,rows,4,w,&r)==VMAR_ADTR_ERR_NUMERIC);w[0]=NAN;assert(vmar_adtr_maturity_compute(nodes,3,edges,1,rows,4,w,&r)==VMAR_ADTR_ERR_NUMERIC);w[0]=1;assert(vmar_adtr_maturity_compute(nodes,3,edges,1,rows,4,w,&r)==0&&r.score==1);assert(vmar_adtr_maturity_compute(nodes,3,edges,0,rows,4,NULL,&r)==VMAR_ADTR_ERR_ARGUMENT);assert(vmar_adtr_maturity_compute(nodes,1,edges,1,rows,4,NULL,&r)==VMAR_ADTR_ERR_ARGUMENT);
 vmar_adtr_evidence_dimension d[6]={0};vmar_adtr_evidence_summary s;assert(vmar_adtr_evidence_evaluate(d,&s)==0&&s.unknown==6&&s.coverage==0);d[0]=(vmar_adtr_evidence_dimension){VMAR_ADTR_EVIDENCE_CONFIRMED,.7,"source","route","artifact","reason"};d[1]=(vmar_adtr_evidence_dimension){VMAR_ADTR_EVIDENCE_NOT_APPLICABLE,0,NULL,NULL,NULL,"not relevant"};assert(vmar_adtr_evidence_evaluate(d,&s)==0&&s.confirmed==1&&s.not_applicable==1&&fabs(s.coverage-.2)<1e-12);d[0].artifact=NULL;assert(vmar_adtr_evidence_evaluate(d,&s)==VMAR_ADTR_ERR_ARGUMENT);
 vmar_adtr_model *m=NULL;assert(adtr_f2_fixture_create(&m)==0);assert(vmar_adtr_maturity_from_model(m,NULL,&r)==0);assert(!r.levels[3]&&!r.levels[4]);vmar_adtr_model_release(m);if(!emit)puts("F6 maturity PASS");return 0;}
