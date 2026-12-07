#ifndef VMAR_ADTR_MATURITY_SCIENCE_H
#define VMAR_ADTR_MATURITY_SCIENCE_H
#include "maturity.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_ADTR_SCIENCE_PROFILE "evidence_interval_v1"
/* Order T, DR, DF, CG, ED, RM. Weights are nonnegative, normalized over
 * applicable dimensions. NULL = equal weights (exploratory, not calibrated).
 * Unknown dimensions contribute an interval, never a point estimate.
 * Risk is subtracted; raw range [-1,1]. No historical maturity thresholds. */
typedef struct {
    double normalized_weights[6], contribution_lower[6], contribution_upper[6];
    double lower, upper, score, evidence_coverage, weighted_coverage;
    size_t applicable, observed;
    int identified;
} vmar_adtr_science_result;
/* Does not authenticate artifacts. Output unchanged on error. */
vmar_adtr_status vmar_adtr_science_compute(const vmar_adtr_evidence_dimension dimensions[6], const double weights[6], vmar_adtr_science_result *out);
#ifdef __cplusplus
}
#endif
#endif
