#include "fixture_f3.h"

/* Assertions are part of the test contract, even for Release builds. */
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static void near(double x, double y) { assert(fabs(x-y) < 1e-11); }

int main(void) {
    const vmar_adtr_trajectory demo = f3_trajectory(&F3_CASES[0]);
    vmar_adtr_dynamic_report r = {0};
    assert(vmar_adtr_dynamics_analyze(&demo, &r) == VMAR_ADTR_OK);
    assert(r.transitions == 4);
    assert(r.pairs[0].coincidences == 4);
    near(r.pairs[0].agreement, 1);
    near(r.relative_loss_reduction, (0.120-0.020)/0.120);
    near(r.relative_gradient_reduction, (0.90-0.10)/0.90);
    near(r.relative_eta_change, -0.5);
    assert(strcmp(r.stabilization_pattern, "estabilizacion_progresiva_con_reduccion_de_intensidad") == 0);
    assert(r.level4_present && r.level4_relation_count == 4);
    assert(r.improved_gradient_decreased == 4);
    assert(r.eta_nonincreasing == 4);
    assert(r.complete_pattern == 4);
    near(r.complete_pattern_fraction, 1);
    assert(isfinite(r.regression_r2));
    assert(strcmp(r.coupling_class, "acoplamiento_interpretado_fuerte") == 0);
    vmar_adtr_transition z = {0};
    assert(vmar_adtr_transition_get(&demo, 0, &z) == VMAR_ADTR_OK);
    near(z.delta_loss, -0.040);
    near(z.improvement_loss, 0.040);
    near(z.previous_eta_gradient_product, 0.090);
    assert(strcmp(z.direction_eta, "estable") == 0);
    assert(vmar_adtr_transition_get(&demo, 4, &z) == VMAR_ADTR_ERR_NOT_FOUND);

    const vmar_adtr_trajectory variation = f3_trajectory(&F3_CASES[1]);
    assert(vmar_adtr_dynamics_analyze(&variation, &r) == VMAR_ADTR_OK);
    assert(r.transitions == 5);
    assert(isfinite(r.rule_correlation));
    assert(isfinite(r.regression_r2));
    assert(strcmp(r.coupling_class, "acoplamiento_interpretado_moderado") == 0);

    const vmar_adtr_trajectory flat = f3_trajectory(&F3_CASES[2]);
    assert(vmar_adtr_dynamics_analyze(&flat, &r) == VMAR_ADTR_OK);
    assert(r.transitions == 3);
    assert(isnan(r.rule_correlation));
    assert(isnan(r.regression_r2));
    assert(strcmp(r.dependence_class, "muestra_insuficiente_para_modelo_estable") == 0);
    assert(!r.level5_present);
    assert(strcmp(r.coupling_class, "sin_evidencia_suficiente_de_acoplamiento") == 0);
    /* The legacy R rule includes two simultaneous 'stable' directions as
     * matching. This is a documented interpretive limitation, not motion. */
    assert(r.level4_present);

    vmar_adtr_dynamic_report sentinel = {0};
    sentinel.transitions = 12345;
    vmar_adtr_trajectory malformed = demo;
    malformed.count = 3;
    assert(vmar_adtr_dynamics_analyze(&malformed, &sentinel) == VMAR_ADTR_ERR_INSUFFICIENT);
    assert(sentinel.transitions == 12345);
    vmar_adtr_sample broken[5] = {0};
    for (size_t i = 0; i < 5; ++i) broken[i] = F3_DEMO[i];
    broken[2].loss = NAN;
    malformed.samples = broken;
    malformed.count = 5;
    assert(vmar_adtr_dynamics_analyze(&malformed, &sentinel) == VMAR_ADTR_ERR_NUMERIC);
    assert(sentinel.transitions == 12345);
    malformed = demo;
    malformed.run_id = NULL;
    assert(vmar_adtr_dynamics_analyze(&malformed, &sentinel) == VMAR_ADTR_ERR_ARGUMENT);
    puts("test_dynamics PASS");
    return 0;
}
