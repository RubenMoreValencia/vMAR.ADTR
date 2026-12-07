#include "probe_common.h"
#include "vmar_mlp_rl/rl.h"
int main(void){const double x[]={0},nx[]={1};const vmar_mlp_rl_transition t[]={{x,0,1,nx,0,0},{x,1,2,NULL,1,0},{nx,1,-1,x,0,1},{nx,0,5,x,0,0}};const double q[]={3,9,0,0,-2,4,-7,5};const unsigned char mask[]={1,0,1,1,1,1,1,1};double y[4];if(vmar_mlp_rl_bellman_targets(t,4,q,2,mask,.5,y))return 1;for(size_t i=0;i<4;i++)emit("vMAR.MLP.RL","0.0.1","frozen-batch","bellman_target","reward","iteration","batch_row","vmar_mlp_rl_bellman_targets",i,i,y[i],0);return 0;}
