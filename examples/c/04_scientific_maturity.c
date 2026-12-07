#include <stdio.h>
#include "vmar_adtr/maturity_science.h"
int main(void){
    const double x[]={.6,.5,.4,.5,.2,.3};
    vmar_adtr_evidence_dimension d[6];
    for(size_t i=0;i<6;i++) d[i]=(vmar_adtr_evidence_dimension){VMAR_ADTR_EVIDENCE_CONFIRMED,x[i],"synthetic","example","fixture","controlled"};
    d[4].state=VMAR_ADTR_EVIDENCE_UNKNOWN;
    vmar_adtr_science_result r;
    if(vmar_adtr_science_compute(d,NULL,&r)!=VMAR_ADTR_OK)return 1;
    printf("%s: [%.6f, %.6f], coverage=%.6f, identified=%d\n",VMAR_ADTR_SCIENCE_PROFILE,r.lower,r.upper,r.evidence_coverage,r.identified);
    return 0;
}
