#include "ledger.h"
#include "vmar_mlp/mlp.h"
#include "vmar_ml/meta_execution.h"
#include <math.h>
#define TRY(x) do{if((x)!=0)goto done;}while(0)
static const double x[]={-1,0,1},y[]={-1,.3,1.6};
typedef struct {vmar_mlp_model *model;double time;} ctx;
static vmar_ml_status observe(void *p,double *theta,size_t n,double *loss,double *grad){ctx *c=p;double g[2];if(n!=2||vmar_mlp_loss_gradient(c->model,x,y,3,loss,g))return VMAR_ML_ERR_STATE;memcpy(theta,vmar_mlp_parameters(c->model),2*sizeof(double));*grad=hypot(g[0],g[1]);return VMAR_ML_OK;}
static vmar_ml_status apply(void *p,double eta,vmar_ml_mc_engine_reply *r){ctx *c=p;if(vmar_mlp_step(c->model,x,y,3,VMAR_EULER,c->time,.1,eta))return VMAR_ML_ERR_STATE;c->time+=.1;*r=(vmar_ml_mc_engine_reply){.struct_size=sizeof *r,.accepted=1,.eta_applied=eta,.effective_step=.1};return VMAR_ML_OK;}
int main(int argc,char **argv){
 if(argc!=6)return 1;ledger *l=calloc(1,sizeof *l);if(!l)return 1;l->fingerprint=argv[1];l->run=argv[2];int rc=1;FILE *f=fopen(argv[3],"w");vmar_adtr_archive *archive=NULL;vmar_mlp_model *m=NULL;
 if(!f)goto done;fputs("arm,step,event,eta_reference,factor,eta_proposed,eta_applied,effective_step,loss_before,loss_after,grad_before,grad_after,w_before,b_before,w_after,b_after,displacement,accepted\n",f);
 for(size_t arm=0;arm<2;arm++){
  const char *name=arm?"adaptive":"fixed",*context=arm?"meta_adaptive":"meta_fixed";
  const size_t widths[]={1,1};const vmar_activation acts[]={VMAR_ACT_IDENTITY};m=vmar_mlp_create(widths,2,acts,42);if(!m)goto done;memset(vmar_mlp_parameters(m),0,2*sizeof(double));ctx c={m,0};
  vmar_ml_mc_policy_config cfg={.struct_size=sizeof cfg};TRY(vmar_ml_mc_policy_legacy(VMAR_ML_MC_REACTIVE,VMAR_ML_MC_LOCAL,&cfg));if(!arm)for(size_t j=0;j<VMAR_ML_MC_EVENT_COUNT;j++)cfg.factor[j]=1;
  vmar_ml_mc_engine_adapter a={sizeof a,&c,2,observe,apply};double previous=0,velocity=0,eta=.03;char point[80],id[80],parent[80],row[1024];snprintf(point,sizeof point,"%s_theta",name);
  for(size_t k=1;k<=12;k++){
   double before[2],after[2],loss,grad;TRY(observe(&c,before,2,&loss,&grad));vmar_ml_mc_observation ob={.struct_size=sizeof ob,.loss=loss,.previous_loss=previous,.gradient_norm=grad,.parameter_velocity=velocity,.has_previous_loss=k>1};vmar_ml_mc_classification cl={.struct_size=sizeof cl};TRY(vmar_ml_mc_classify_online(&cfg,&ob,&cl));vmar_ml_mc_decision de={.struct_size=sizeof de};TRY(vmar_ml_mc_decide(&cfg,cl.event,eta,&de));vmar_ml_mc_application_receipt r={.struct_size=sizeof r};TRY(vmar_ml_mc_execute(&a,&de,k,before,after,2,&r));if(!r.accepted||!r.eta_applied_available)goto done;
   snprintf(row,sizeof row,"%s,%zu,%d,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%d\n",name,k,(int)r.event,de.eta_reference,de.factor,r.eta_proposed,r.eta_applied,r.effective_step,r.loss_before,r.loss_after,r.gradient_norm_before,r.gradient_norm_after,before[0],before[1],after[0],after[1],r.theta_displacement,r.accepted);fputs(row,f);
   if(k==1){snprintf(id,sizeof id,"meta:%s:theta:0",name);TRY(add(l,"vMAR.MLP","0.1.2",id,point,name,context,"theta","weight,bias","parameter","vmar_mlp_parameters",VMAR_ADTR_COORD_ITERATION,0,NULL,before,2,NULL,row));}
   snprintf(id,sizeof id,"meta:%s:theta:%zu",name,k);snprintf(parent,sizeof parent,"meta:%s:theta:%zu",name,k-1);TRY(add(l,"vMAR.MLP","0.1.2",id,point,name,context,"theta","weight,bias","parameter","vmar_ml_mc_execute+vmar_mlp_step",VMAR_ADTR_COORD_ITERATION,k,NULL,after,2,parent,row));
   char ep[80];snprintf(ep,sizeof ep,"%s_event",name);snprintf(id,sizeof id,"meta:%s:event:%zu",name,k);TRY(add(l,"vMAR.ML","0.1.0",id,ep,name,context,"meta_event","legacy_event_id","","vmar_ml_mc_classify_online",VMAR_ADTR_COORD_EVENT,0,de.event_id,NULL,0,NULL,row));
   snprintf(ep,sizeof ep,"%s_eta_proposed",name);snprintf(id,sizeof id,"meta:%s:proposed:%zu",name,k);TRY(add(l,"vMAR.ML","0.1.0",id,ep,name,context,"eta_proposed","learning_rate","eta","vmar_ml_mc_decide",VMAR_ADTR_COORD_ITERATION,k,NULL,&r.eta_proposed,1,NULL,row));
   snprintf(ep,sizeof ep,"%s_eta_applied",name);snprintf(id,sizeof id,"meta:%s:applied:%zu",name,k);TRY(add(l,"vMAR.ML","0.1.0",id,ep,name,context,"eta_applied","learning_rate","eta","vmar_ml_mc_execute:actual_adapter_reply",VMAR_ADTR_COORD_ITERATION,k,NULL,&r.eta_applied,1,NULL,row));
   previous=loss;velocity=r.theta_displacement/.1;eta=r.eta_applied;
  }
  vmar_mlp_free(m);m=NULL;
 }
 TRY(persist(l,argv[4],argv[5],&archive));rc=0;
 done:if(f&&fclose(f))rc=1;vmar_mlp_free(m);vmar_adtr_archive_release(archive);free(l);return rc;
}
