#ifndef VMAR_ADTR_FIXTURE_F3_H
#define VMAR_ADTR_FIXTURE_F3_H

#include "vmar_adtr/dynamics.h"

/* Scenario 1 is the original ADTR R functional demonstrator trajectory. */
static const vmar_adtr_sample F3_DEMO[] = {
    {1, 0.120, 0.90, 0.10}, {2, 0.080, 0.65, 0.10},
    {3, 0.050, 0.40, 0.08}, {4, 0.030, 0.22, 0.08},
    {5, 0.020, 0.10, 0.05}
};
/* A non-monotonic observation sequence exercises exploratory categories. */
static const vmar_adtr_sample F3_OSCILLATION[] = {
    {1, 0.120, 0.90, 0.10}, {2, 0.090, 0.65, 0.09},
    {3, 0.110, 0.68, 0.11}, {4, 0.080, 0.52, 0.08},
    {5, 0.060, 0.40, 0.08}, {6, 0.055, 0.34, 0.05}
};
/* Three transitions: R/09 deliberately declines fitting a regression. */
static const vmar_adtr_sample F3_CONSTANT_SHORT[] = {
    {1, 0.120, 0.90, 0.10}, {2, 0.120, 0.90, 0.10},
    {3, 0.120, 0.90, 0.10}, {4, 0.120, 0.90, 0.10}
};
typedef struct f3_case {
    const char *name;
    const vmar_adtr_sample *samples;
    size_t count;
} f3_case;
static const f3_case F3_CASES[] = {
    {"original", F3_DEMO, sizeof(F3_DEMO) / sizeof(F3_DEMO[0])},
    {"oscilacion", F3_OSCILLATION, sizeof(F3_OSCILLATION) / sizeof(F3_OSCILLATION[0])},
    {"corto_constante", F3_CONSTANT_SHORT, sizeof(F3_CONSTANT_SHORT) / sizeof(F3_CONSTANT_SHORT[0])}
};
static inline vmar_adtr_trajectory f3_trajectory(const f3_case *c) {
    const vmar_adtr_trajectory t = {
        "run-adtr-f3", "rl_loss", "adtr-r-original", "vmar-ml", c->samples, c->count
    };
    return t;
}
#endif
