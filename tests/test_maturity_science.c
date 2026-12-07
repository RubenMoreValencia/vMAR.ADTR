#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "vmar_adtr/maturity_science.h"
static vmar_adtr_evidence_dimension observed(double x) {
    return (vmar_adtr_evidence_dimension){VMAR_ADTR_EVIDENCE_CONFIRMED,x,"synthetic","fixture","case","controlled value"};
}
static int near(double a,double b){return fabs(a-b)<1e-12;}
int main(int argc,char **argv){
    int emit=argc>1 && !strcmp(argv[1],"--csv");
    const char *names[]={"baseline","trace_improved","dynamic_improved","risk_increased","unknown_risk","unknown_dynamic","not_applicable_dynamic","weighted","unknown_zero_weight","all_unknown","negative_score","not_met"};
    if(emit) puts("case,lower,upper,score,coverage,weighted_coverage,identified,applicable,observed");
    for(int k=0;k<12;k++){
        vmar_adtr_evidence_dimension d[6]; double w[6]={1,1,1,1,1,1};
        const double base[]={.6,.5,.4,.5,.2,.3};
        for(size_t i=0;i<6;i++) d[i]=observed(base[i]);
        switch(k){case 1:d[0].value=.9;break;case 2:d[4].value=.8;break;case 3:d[5].value=.9;break;case 4:d[5].state=0;break;case 5:d[4].state=0;break;case 6:d[4].state=3;break;case 7:w[0]=3;w[5]=2;break;case 8:d[4].state=0;w[4]=0;break;case 9:for(size_t i=0;i<6;i++)d[i].state=0;break;case 10:for(size_t i=0;i<5;i++)d[i].value=0;d[5].value=1;break;case 11:d[4].state=2;d[4].value=0;break;}
        vmar_adtr_science_result r;assert(vmar_adtr_science_compute(d,w,&r)==0);
        const double lower[]={1.9/6,2.2/6,2.5/6,1.3/6,1.2/6,1.7/6,1.7/5,2.8/9,1.7/5,-1.0/6,-1.0/6,1.7/6};
        const double upper[]={1.9/6,2.2/6,2.5/6,1.3/6,2.2/6,2.7/6,1.7/5,2.8/9,1.7/5,5.0/6,-1.0/6,1.7/6};
        assert(near(r.lower,lower[k])&&near(r.upper,upper[k]));
        assert(r.identified==(k!=4&&k!=5&&k!=9));assert(r.identified?near(r.score,r.lower):isnan(r.score));
        if(emit)printf("%s,%.17g,%.17g,%.17g,%.17g,%.17g,%d,%zu,%zu\n",names[k],r.lower,r.upper,r.score,r.evidence_coverage,r.weighted_coverage,r.identified,r.applicable,r.observed);
    }
    vmar_adtr_evidence_dimension d[6]={0};vmar_adtr_science_result r;
    double w[6]={0};assert(vmar_adtr_science_compute(d,w,&r)==VMAR_ADTR_ERR_INSUFFICIENT);w[0]=-1;assert(vmar_adtr_science_compute(d,w,&r)==VMAR_ADTR_ERR_NUMERIC);w[0]=NAN;assert(vmar_adtr_science_compute(d,w,&r)==VMAR_ADTR_ERR_NUMERIC);
    for(size_t i=0;i<6;i++){d[i].state=3;d[i].justification="not applicable";}assert(vmar_adtr_science_compute(d,NULL,&r)==VMAR_ADTR_ERR_INSUFFICIENT);
    d[0]=observed(.7);d[0].artifact=NULL;assert(vmar_adtr_science_compute(d,NULL,&r)==VMAR_ADTR_ERR_ARGUMENT);
    if(!emit)puts("F6 science PASS: 12 scenarios and invalid inputs");return 0;
}
