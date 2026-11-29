#ifndef VMAR_ADTR_DYNAMICS_H
#define VMAR_ADTR_DYNAMICS_H

#include "vmar_adtr/adtr.h"

#ifdef __cplusplus
extern "C" {
#endif

/* F3: observational analysis of an externally produced training trajectory.
 * The caller owns the samples and contextual strings; no training, predictions,
 * intervention, or reinterpretation of the original engine is performed. */
typedef struct vmar_adtr_sample {
    double iteration;
    double loss;
    double gradient_norm;
    double eta;
} vmar_adtr_sample;

typedef struct vmar_adtr_trajectory {
    const char *run_id;
    const char *variable_id;
    const char *dataset_id;
    const char *source_engine;
    const vmar_adtr_sample *samples;
    size_t count;
} vmar_adtr_trajectory;

/* The three ordered pairs are (loss,grad_norm), (loss,eta), (grad_norm,eta). */
typedef struct vmar_adtr_dynamic_pair {
    const char *first;
    const char *second;
    size_t coincidences;
    size_t transitions;
    double agreement;
    const char *coordination_class;
    double correlation; /* NAN when either delta has zero variance. */
    const char *correlation_class;
    const char *level4_relation;
} vmar_adtr_dynamic_pair;

typedef struct vmar_adtr_transition {
    double iteration;
    double delta_loss;
    double delta_grad_norm;
    double delta_eta;
    double improvement_loss;
    double previous_eta_gradient_product;
    const char *direction_loss;
    const char *direction_grad_norm;
    const char *direction_eta;
    const char *direction_improvement;
} vmar_adtr_transition;

typedef struct vmar_adtr_dynamic_report {
    size_t transitions;
    vmar_adtr_dynamic_pair pairs[3];
    double relative_loss_reduction;
    double relative_gradient_reduction;
    double relative_eta_change;
    const char *stabilization_pattern;
    size_t level4_relation_count; /* 3 pair relations, plus joint pattern if any. */
    size_t level4_coordinated_count;
    int level4_present;
    const char *level4_decision;
    double rule_correlation; /* NAN if variance is zero. */
    const char *rule_class;
    double improvement_fraction;
    size_t improved_gradient_decreased;
    size_t eta_nonincreasing;
    size_t complete_pattern;
    double improved_gradient_decreased_fraction;
    double eta_nonincreasing_fraction;
    double complete_pattern_fraction;
    const char *consistency_class;
    double regression_r2;  /* NAN if transitions < 4. */
    double regression_slope;
    double regression_intercept;
    const char *dependence_class;
    size_t criteria_met;
    double criteria_score;
    const char *coupling_class;
    int level5_present;
    const char *level5_decision;
} vmar_adtr_dynamic_report;

/* Requires count >= 4, finite samples and nonempty contextual IDs.
 * Iterations are processed in supplied order, without sorting or mutation.
 * For >=4 transitions, an unidentifiable linear model (zero predictor
 * variance) returns ERR_NUMERIC; it is never assigned a strong classification.
 * On error, outputs remain unchanged. */
vmar_adtr_status vmar_adtr_transition_get(const vmar_adtr_trajectory *trajectory,
                                          size_t index, vmar_adtr_transition *out);
vmar_adtr_status vmar_adtr_dynamics_analyze(const vmar_adtr_trajectory *trajectory,
                                            vmar_adtr_dynamic_report *out);

#ifdef __cplusplus
}
#endif
#endif
