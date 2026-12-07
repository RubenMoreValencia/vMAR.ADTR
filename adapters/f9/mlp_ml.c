#include "probe_common.h"
#include "vmar_mlp/training.h"
#include "vmar_ml/metrics.h"
int main(void){const size_t widths[]={2,3,2};const vmar_activation acts[]={VMAR_ACT_TANH,VMAR_ACT_IDENTITY};const double x[]={0,0,0,1,1,0,1,1},y[]={0,0,1,0,1,0,0,1};vmar_mlp_model *m=vmar_mlp_create(widths,3,acts,42);vmar_mlp_training_result *r=NULL;vmar_ml_trace *t=NULL;int rc=1;
 vmar_mlp_training_config c={.integrator=VMAR_RK4,.dynamics={VMAR_MLP_M0,.8,1.5,0,{0,.5,6,0,0}},.initial_memory=.2,.initial_time=0,.target_time=.5,.nominal_step=.05,.max_proposals=20};
 if(!m||vmar_mlp_train(m,x,y,4,&c,&r)!=VMAR_OK||!r||r->status!=VMAR_MLP_REACHED_TARGET)goto done;
 vmar_ml_trace_config tc={.struct_size=sizeof tc,.api_version=VMAR_ML_API_VERSION,.parameter_count=r->parameter_count,.state_capacity=r->trace_count,.attempt_capacity=r->trace_count-1,.theta_capture=VMAR_ML_THETA_NONE,.run_id="F9-controlled",.variable_id="loss",.dataset_id="xor",.source_engine="vMAR.MLP",.source_revision="0.1.2",.loss_definition="mse"};if(vmar_ml_trace_create(&tc,&t))goto done;
 for(size_t i=0;i<r->trace_count;i++){vmar_mlp_trace_point p=r->trace[i];if(i){if(!p.accepted||p.rejected)goto done;vmar_ml_attempt_summary a={.struct_size=sizeof a,.proposal_id=i,.base_k=i-1,.attempts=1,.accepted=1,.field_evaluations=p.field_evaluations,.requested_step=p.effective_step,.effective_step=p.effective_step};if(vmar_ml_trace_append_attempt(t,&a))goto done;}
 vmar_ml_state_input s={.struct_size=sizeof s,.k=i,.present=VMAR_ML_HAS_LOSS|VMAR_ML_HAS_GRAD_NORM|VMAR_ML_HAS_LEARNING_TIME,.loss=p.loss,.gradient_norm=p.gradient_norm,.learning_time=p.time};if(vmar_ml_trace_append_state(t,&s))goto done;
 emit("vMAR.MLP","0.1.2","xor","loss","mse","iteration","confirmed_state","vmar_mlp_train",i,i,p.loss,i>0);emit("vMAR.MLP","0.1.2","xor","gradient_norm","parameter_gradient_norm","iteration","confirmed_state","vmar_mlp_train",i,i,p.gradient_norm,i>0);}
 if(vmar_ml_trace_seal(t))goto done;
 for(size_t i=0;i<r->trace_count;i++){vmar_ml_metrics v={.struct_size=sizeof v};if(vmar_ml_metrics_compute(t,i,.1,&v))goto done;if(v.available&VMAR_ML_METRIC_ENERGY_PROXY)emit("vMAR.ML","0.1.0","xor-observer","energy_proxy","loss_plus_scaled_gradient_squared","iteration","confirmed_state","vmar_ml_metrics_compute",i,i,v.energy_proxy,i>0);if(v.available&VMAR_ML_METRIC_DELTA_LOSS)emit("vMAR.ML","0.1.0","xor-observer","delta_loss","mse","iteration","confirmed_state","vmar_ml_metrics_compute",i,i,v.delta_loss,i>1);}
 rc=0;done:vmar_ml_trace_free(t);vmar_mlp_training_result_free(r);vmar_mlp_free(m);return rc;}
