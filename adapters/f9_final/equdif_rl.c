#include "ledger.h"
#include "vmar_equdif/ffi.h"
#include "vmar_mlp_rl/rl.h"
#include <math.h>
#define N 18
#define E 12
#define TRY(x) do{if((x)!=0)goto done;}while(0)
static int advance(const double s[2],size_t action,double next[2]){
 void *p=NULL,*t=NULL;double end=0;int rc=1;
 if(vmar_equdif_ffi_problem_editable("1","0.3","1",action?"1":"-1",0,s[0],s[1],.2,NULL,&p)||vmar_equdif_ffi_integrate(p,2,20,&t)||vmar_equdif_ffi_trajectory_copy_state(t,20,&end,next,2))goto done;
 if(fabs(end-.2)>1e-12)goto done;rc=0;
 done:vmar_equdif_ffi_trajectory_release(&t);vmar_equdif_ffi_problem_release(&p);return rc;
}
static double reward(const double next[2]){return -(next[0]*next[0]+.25*next[1]*next[1])-.02;}
static int rollout(FILE *f,ledger *l,const vmar_mlp_model *m,const char *phase,int trial){
 double s[2]={trial? -1:1,0},next[2],q[2],sum=0;vmar_mlp_rl_rng rng; if(vmar_mlp_rl_seed(&rng,42))return 1;
 char obj[80];snprintf(obj,sizeof obj,"%s_%d",phase,trial);
 for(size_t i=0;i<10;i++){
  size_t act;if(vmar_mlp_predict(m,s,q)||vmar_mlp_rl_action(q,NULL,2,0,&rng,&act)||advance(s,act,next))return 1;double r=reward(next);sum+=r;
  char row[1024],id[80],point[80],label[80],prev[80];snprintf(row,sizeof row,"%s,%d,%zu,%.17g,%.17g,%.17g,%.17g,%zu,%.17g,%.17g,%.17g,%.17g\n",phase,trial,i,s[0],s[1],q[0],q[1],act,next[0],next[1],r,sum);fputs(row,f);
  snprintf(id,sizeof id,"policy:%s:%d:%zu:state",phase,trial,i);snprintf(point,sizeof point,"%s_%d_state",phase,trial);
  if(add(l,i?"vMAR.EQUDIF":"F9.protocol",i?"0.2.0":"1",id,point,obj,"forced_rollout","state","position,velocity","position,position/time",i?"previous_solver_output":"declared_initial_condition",VMAR_ADTR_COORD_TIME,.2*i,NULL,s,2,NULL,row))return 1;
  snprintf(id,sizeof id,"policy:%s:%d:%zu:q",phase,trial,i);snprintf(point,sizeof point,"%s_%d_q",phase,trial);
  if(add(l,"vMAR.MLP","0.1.2",id,point,obj,"forced_rollout","q_scores","Q_action0,Q_action1","reward","vmar_mlp_predict",VMAR_ADTR_COORD_TIME,.2*i,NULL,q,2,NULL,row))return 1;
  snprintf(id,sizeof id,"policy:%s:%d:%zu:action",phase,trial,i);snprintf(point,sizeof point,"%s_%d_action",phase,trial);snprintf(label,sizeof label,"action_%zu",act);
  if(add(l,"vMAR.MLP.RL","0.0.1",id,point,obj,"forced_rollout","action","binary_force","","vmar_mlp_rl_action",VMAR_ADTR_COORD_EVENT,0,label,NULL,0,NULL,row))return 1;
  snprintf(id,sizeof id,"policy:%s:%d:%zu:next",phase,trial,i);snprintf(point,sizeof point,"%s_%d_next",phase,trial);if(i)snprintf(prev,sizeof prev,"policy:%s:%d:%zu:next",phase,trial,i-1);
  if(add(l,"vMAR.EQUDIF","0.2.0",id,point,obj,"forced_rollout","next_state","position,velocity","position,position/time","vmar_equdif_ffi_integrate",VMAR_ADTR_COORD_TIME,.2*(i+1),NULL,next,2,i?prev:NULL,row))return 1;
  snprintf(id,sizeof id,"policy:%s:%d:%zu:reward",phase,trial,i);snprintf(point,sizeof point,"%s_%d_reward",phase,trial);
  if(add(l,"F9.protocol","1",id,point,obj,"forced_rollout","reward","negative_state_cost","reward","declared_cost_function",VMAR_ADTR_COORD_TIME,.2*(i+1),NULL,&r,1,NULL,row))return 1;
  memcpy(s,next,sizeof s);
 }return 0;
}
int main(int argc,char **argv){
 if(argc!=8)return 1; /* digest, run, transitions, training, policy, archive, tsv */
 ledger *l=calloc(1,sizeof *l);if(!l)return 1;l->fingerprint=argv[1];l->run=argv[2];int rc=1;
 FILE *f=fopen(argv[3],"w"),*g=fopen(argv[4],"w"),*policy=fopen(argv[5],"w");
 vmar_mlp_model *online=NULL,*target=NULL;vmar_adtr_archive *archive=NULL;
 if(!f||!g||!policy)goto done;
 const size_t widths[]={2,2};const vmar_activation acts[]={VMAR_ACT_IDENTITY};online=vmar_mlp_create(widths,2,acts,42);target=vmar_mlp_create(widths,2,acts,42);if(!online||!target||vmar_mlp_parameter_count(online)!=6)goto done;
 memset(vmar_mlp_parameters(online),0,6*sizeof(double));memset(vmar_mlp_parameters(target),0,6*sizeof(double));
 double states[N][2],next[N][2];vmar_mlp_rl_transition tr[N];char ids[E+1][80];
 fputs("index,x,v,action,next_x,next_v,reward\n",f);
 for(size_t i=0;i<N;i++){
  states[i][0]=(double)(i/6)-1;states[i][1]=(double)((i/2)%3)-1;size_t action=i%2;TRY(advance(states[i],action,next[i]));tr[i]=(vmar_mlp_rl_transition){states[i],action,reward(next[i]),next[i],0,0};
  char row[1024],id[80],label[80];snprintf(row,sizeof row,"%zu,%.17g,%.17g,%zu,%.17g,%.17g,%.17g\n",i,states[i][0],states[i][1],action,next[i][0],next[i][1],tr[i].reward);fputs(row,f);
  snprintf(id,sizeof id,"state:%zu",i);TRY(add(l,"F9.protocol","1",id,"batch_input","oscillator","forced_batch","state","position,velocity","position,position/time","balanced_grid_initial_condition",VMAR_ADTR_COORD_ITERATION,i,NULL,states[i],2,NULL,row));
  snprintf(id,sizeof id,"next:%zu",i);TRY(add(l,"vMAR.EQUDIF","0.2.0",id,"batch_next","oscillator","forced_batch","next_state","position,velocity","position,position/time","vmar_equdif_ffi_integrate",VMAR_ADTR_COORD_ITERATION,i,NULL,next[i],2,NULL,row));
  snprintf(id,sizeof id,"action:%zu",i);snprintf(label,sizeof label,"action_%zu",action);TRY(add(l,"F9.protocol","1",id,"batch_action","training_batch","forced_batch","action","binary_force","","balanced_experimental_design",VMAR_ADTR_COORD_EVENT,0,label,NULL,0,NULL,row));
  snprintf(id,sizeof id,"reward:%zu",i);TRY(add(l,"F9.protocol","1",id,"batch_reward","training_batch","forced_batch","reward","negative_state_cost","reward","declared_cost_function",VMAR_ADTR_COORD_ITERATION,i,NULL,&tr[i].reward,1,NULL,row));
 }
 fputs("phase,trial,step,x,v,q0,q1,action,next_x,next_v,reward,cumulative_reward\n",policy);for(int trial=0;trial<2;trial++)TRY(rollout(policy,l,online,"initial",trial));
 fputs("epoch,w00,w01,w10,w11,b0,b1,target_w00,target_w01,target_w10,target_w11,target_b0,target_b1,td_rmse\n",g);
 for(size_t epoch=0;epoch<=E;epoch++){
  double *w=vmar_mlp_parameters(online),*t=vmar_mlp_parameters(target),sq=0;
  for(size_t i=0;i<N;i++){double q[2],nq[2];TRY(vmar_mlp_predict(online,states[i],q));TRY(vmar_mlp_predict(target,next[i],nq));double d=q[tr[i].action]-(tr[i].reward+.8*fmax(nq[0],nq[1]));sq+=d*d;}
  char row[1024];snprintf(row,sizeof row,"%zu,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g,%.17g\n",epoch,w[0],w[1],w[2],w[3],w[4],w[5],t[0],t[1],t[2],t[3],t[4],t[5],sqrt(sq/N));fputs(row,g);snprintf(ids[epoch],sizeof ids[epoch],"theta:%zu",epoch);
  TRY(add(l,"vMAR.MLP.RL","0.0.1",ids[epoch],"online_parameters","linear_q","forced_batch","parameters","W00,W01,W10,W11,b0,b1","Q_coefficients","vmar_mlp_rl_train_batch+vmar_mlp_parameters",VMAR_ADTR_COORD_ITERATION,epoch,NULL,w,6,epoch?ids[epoch-1]:NULL,row));
  if(epoch==E)break;
  TRY(vmar_mlp_rl_train_batch(online,target,tr,N,NULL,.8,VMAR_EULER,epoch*.1,.1,.5));
  if((epoch+1)%4==0)memcpy(vmar_mlp_parameters(target),vmar_mlp_parameters(online),6*sizeof(double));
 }
 for(int trial=0;trial<2;trial++)TRY(rollout(policy,l,online,"trained",trial));
 TRY(persist(l,argv[6],argv[7],&archive));rc=0;
 done:if(f&&fclose(f))rc=1;if(g&&fclose(g))rc=1;if(policy&&fclose(policy))rc=1;vmar_mlp_free(online);vmar_mlp_free(target);vmar_adtr_archive_release(archive);free(l);return rc;
}
