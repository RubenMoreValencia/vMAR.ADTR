#include "vmar_adtr/maturity_science.h"
#include <math.h>
vmar_adtr_status vmar_adtr_science_compute(const vmar_adtr_evidence_dimension d[6], const double w[6], vmar_adtr_science_result *out) {
    if (!d || !out) return VMAR_ADTR_ERR_ARGUMENT;
    vmar_adtr_evidence_summary summary;
    vmar_adtr_status status = vmar_adtr_evidence_evaluate(d, &summary);
    if (status != VMAR_ADTR_OK) return status;
    long double total = 0, lo = 0, hi = 0, known = 0;
    vmar_adtr_science_result r = {0};
    r.applicable = 6 - summary.not_applicable;
    r.observed = summary.confirmed + summary.not_met;
    r.evidence_coverage = summary.coverage;
    for (size_t i=0; i<6; ++i) {
        double wi = w ? w[i] : 1.0;
        if (!isfinite(wi) || wi < 0) return VMAR_ADTR_ERR_NUMERIC;
        if (d[i].state != VMAR_ADTR_EVIDENCE_NOT_APPLICABLE) total += wi;
    }
    if (!(total > 0) || !isfinite(total)) return VMAR_ADTR_ERR_INSUFFICIENT;
    r.identified = 1;
    for (size_t i=0; i<6; ++i) {
        if (d[i].state == VMAR_ADTR_EVIDENCE_NOT_APPLICABLE) continue;
        long double wi = (w ? w[i] : 1.0) / total;
        r.normalized_weights[i] = (double)wi;
        long double a, b;
        if (d[i].state == VMAR_ADTR_EVIDENCE_UNKNOWN) {
            a = i==5 ? -wi : 0; b = i==5 ? 0 : wi;
            if (wi>0) r.identified=0;
        } else {
            a = b = wi * d[i].value * (i==5 ? -1 : 1);
            known += wi;
        }
        r.contribution_lower[i]=(double)a; r.contribution_upper[i]=(double)b;
        lo += a; hi += b;
    }
    r.lower=(double)lo; r.upper=(double)hi;
    r.score=r.identified?r.lower:NAN;
    r.weighted_coverage=(double)known;
    *out=r; return VMAR_ADTR_OK;
}
