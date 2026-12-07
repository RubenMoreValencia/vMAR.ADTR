#include "probe_common.h"
#include "vmar/vmar.h"
static vmar_status decay(double time,const double *x,size_t n,double *d,void *ctx){(void)time;(void)ctx;if(n!=1)return VMAR_ERR_DIMENSION;d[0]=-x[0];return VMAR_OK;}
int main(void){double x=1,next=0,w[5]={0};for(size_t i=0;i<=10;i++){emit("vMAR","0.1.16","decay","state","dimensionless","time","model_time","vmar_step",i,.1*i,x,i>0);if(i<10){if(vmar_step(VMAR_RK4,.1*i,.1,decay,NULL,&x,1,w,5,&next)!=VMAR_OK)return 1;x=next;}}return 0;}
