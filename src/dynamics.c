#include "vmar_adtr/dynamics.h"

#include <math.h>
#include <string.h>

typedef struct moments {
    size_t n;
    double mean_x, mean_y, sxx, syy, sxy;
} moments;

static void moments_add(moments *m, double x, double y) {
    ++m->n;
    const double dx = x - m->mean_x;
    m->mean_x += dx / (double)m->n;
    const double dy = y - m->mean_y;
    m->mean_y += dy / (double)m->n;
    m->sxx += dx * (x - m->mean_x);
    m->syy += dy * (y - m->mean_y);
    m->sxy += dx * (y - m->mean_y);
}

static double corr(const moments *m) {
    if (m->sxx <= 0.0 || m->syy <= 0.0) return NAN;
    return m->sxy / sqrt(m->sxx * m->syy);
}

static const char *direction(double x) {
    return x < 0.0 ? "disminuye" : (x > 0.0 ? "aumenta" : "estable");
}

static const char *relation_class(double score) {
    return score >= 0.75 ? "coordinacion_direccional_alta" :
           (score >= 0.50 ? "coordinacion_direccional_moderada" :
                            "coordinacion_direccional_baja");
}

static const char *correlation_class(double r, const char *prefix) {
    if (isnan(r)) return "no_calculable_por_varianza_cero";
    if (strcmp(prefix, "funcional") == 0) {
        return fabs(r) >= 0.70 ? "evidencia_funcional_alta" :
               (fabs(r) >= 0.40 ? "evidencia_funcional_moderada" : "evidencia_funcional_baja");
    }
    return fabs(r) >= 0.70 ? "correlacion_dinamica_alta" :
           (fabs(r) >= 0.40 ? "correlacion_dinamica_moderada" : "correlacion_dinamica_baja");
}

static int valid_id(const char *value) { return value != NULL && value[0] != '\0'; }

static vmar_adtr_status validate(const vmar_adtr_trajectory *t) {
    if (t == NULL || t->samples == NULL || !valid_id(t->run_id) ||
        !valid_id(t->variable_id) || !valid_id(t->dataset_id) ||
        !valid_id(t->source_engine)) return VMAR_ADTR_ERR_ARGUMENT;
    if (t->count < 4) return VMAR_ADTR_ERR_INSUFFICIENT;
    for (size_t i = 0; i < t->count; ++i) {
        const vmar_adtr_sample *s = &t->samples[i];
        if (!isfinite(s->iteration) || !isfinite(s->loss) ||
            !isfinite(s->gradient_norm) || !isfinite(s->eta)) return VMAR_ADTR_ERR_NUMERIC;
    }
    return VMAR_ADTR_OK;
}

static vmar_adtr_transition transition(const vmar_adtr_sample *a,
                                      const vmar_adtr_sample *b) {
    vmar_adtr_transition d = {0};
    d.iteration = b->iteration;
    d.delta_loss = b->loss - a->loss;
    d.delta_grad_norm = b->gradient_norm - a->gradient_norm;
    d.delta_eta = b->eta - a->eta;
    d.improvement_loss = -d.delta_loss;
    d.previous_eta_gradient_product = a->eta * a->gradient_norm;
    d.direction_loss = direction(d.delta_loss);
    d.direction_grad_norm = direction(d.delta_grad_norm);
    d.direction_eta = direction(d.delta_eta);
    d.direction_improvement = d.improvement_loss > 0 ? "mejora" :
                              (d.improvement_loss < 0 ? "empeora" : "estable");
    return d;
}

vmar_adtr_status vmar_adtr_transition_get(const vmar_adtr_trajectory *trajectory,
                                          size_t index, vmar_adtr_transition *out) {
    if (out == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    vmar_adtr_status st = validate(trajectory);
    if (st != VMAR_ADTR_OK) return st;
    if (index >= trajectory->count - 1) return VMAR_ADTR_ERR_NOT_FOUND;
    *out = transition(&trajectory->samples[index], &trajectory->samples[index + 1]);
    return VMAR_ADTR_OK;
}

static double relative_reduction(double start, double end) {
    return start == 0.0 ? NAN : (start - end) / start;
}

vmar_adtr_status vmar_adtr_dynamics_analyze(const vmar_adtr_trajectory *t,
                                            vmar_adtr_dynamic_report *out) {
    if (out == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    vmar_adtr_status st = validate(t);
    if (st != VMAR_ADTR_OK) return st;
    const size_t n = t->count - 1;
    const char *const first[3] = {"loss", "loss", "grad_norm"};
    const char *const second[3] = {"grad_norm", "eta", "eta"};
    vmar_adtr_dynamic_report d = {0};
    d.transitions = n;
    moments pair_moments[3] = {{0}, {0}, {0}};
    moments rule_moments = {0};
    for (size_t k = 0; k < 3; ++k) {
        d.pairs[k].first = first[k];
        d.pairs[k].second = second[k];
        d.pairs[k].transitions = n;
    }
    for (size_t i = 1; i < t->count; ++i) {
        const vmar_adtr_transition z = transition(&t->samples[i-1], &t->samples[i]);
        const double x[3] = {z.delta_loss, z.delta_grad_norm, z.delta_eta};
        moments_add(&pair_moments[0], x[0], x[1]);
        moments_add(&pair_moments[1], x[0], x[2]);
        moments_add(&pair_moments[2], x[1], x[2]);
        if (strcmp(direction(x[0]), direction(x[1])) == 0) ++d.pairs[0].coincidences;
        if (strcmp(direction(x[0]), direction(x[2])) == 0) ++d.pairs[1].coincidences;
        if (strcmp(direction(x[1]), direction(x[2])) == 0) ++d.pairs[2].coincidences;
        moments_add(&rule_moments, z.previous_eta_gradient_product, z.improvement_loss);
        if (z.improvement_loss > 0.0) ++d.improvement_fraction; /* count until normalized below */
        if (z.improvement_loss > 0.0 && z.delta_grad_norm < 0.0)
            ++d.improved_gradient_decreased;
        if (z.delta_eta <= 0.0) ++d.eta_nonincreasing;
        if (z.improvement_loss > 0.0 && z.delta_grad_norm < 0.0 && z.delta_eta <= 0.0)
            ++d.complete_pattern;
    }
    for (size_t k = 0; k < 3; ++k) {
        vmar_adtr_dynamic_pair *p = &d.pairs[k];
        p->agreement = (double)p->coincidences / (double)n;
        p->coordination_class = relation_class(p->agreement);
        p->correlation = corr(&pair_moments[k]);
        p->correlation_class = correlation_class(p->correlation, "dinamica");
        const int coordinated = p->agreement >= 0.50;
        p->level4_relation = coordinated ? "relacion_dinamica_coordinada" : "relacion_dinamica_debil";
        if (coordinated) ++d.level4_coordinated_count;
    }
    d.relative_loss_reduction = relative_reduction(t->samples[0].loss, t->samples[n].loss);
    d.relative_gradient_reduction = relative_reduction(t->samples[0].gradient_norm, t->samples[n].gradient_norm);
    d.relative_eta_change = t->samples[0].eta == 0.0 ? NAN :
                             (t->samples[n].eta - t->samples[0].eta) / t->samples[0].eta;
    if (d.relative_loss_reduction > 0.50 && d.relative_gradient_reduction > 0.50 &&
        d.relative_eta_change < 0.0) {
        d.stabilization_pattern = "estabilizacion_progresiva_con_reduccion_de_intensidad";
        d.level4_relation_count = 4;
    } else if (d.relative_loss_reduction > 0.30 && d.relative_gradient_reduction > 0.30) {
        d.stabilization_pattern = "mejora_dinamica_parcial";
        d.level4_relation_count = 3;
    } else {
        d.stabilization_pattern = "sin_patron_claro_de_estabilizacion";
        d.level4_relation_count = 3;
    }
    d.level4_present = d.level4_coordinated_count > 0 || d.level4_relation_count == 4;
    d.level4_decision = d.level4_present ? "base_ecosistemica_con_evidencia_dinamica" :
                           "mantener_como_base_ecosistemica_preliminar";
    d.rule_correlation = corr(&rule_moments);
    d.rule_class = correlation_class(d.rule_correlation, "funcional");
    d.improvement_fraction /= (double)n;
    d.improved_gradient_decreased_fraction = (double)d.improved_gradient_decreased / (double)n;
    d.eta_nonincreasing_fraction = (double)d.eta_nonincreasing / (double)n;
    d.complete_pattern_fraction = (double)d.complete_pattern / (double)n;
    d.consistency_class = d.complete_pattern_fraction >= 0.75 ? "consistencia_alta" :
                          (d.complete_pattern_fraction >= 0.50 ? "consistencia_moderada" : "consistencia_baja");
    d.regression_r2 = NAN;
    d.regression_slope = NAN;
    d.regression_intercept = NAN;
    if (n < 4) {
        d.dependence_class = "muestra_insuficiente_para_modelo_estable";
    } else {
        if (rule_moments.sxx <= 0.0) return VMAR_ADTR_ERR_NUMERIC;
        d.regression_slope = rule_moments.sxy / rule_moments.sxx;
        d.regression_intercept = rule_moments.mean_y - d.regression_slope * rule_moments.mean_x;
        d.regression_r2 = rule_moments.syy <= 0 ? 0 :
            fmin(1.0, (rule_moments.sxy * rule_moments.sxy) / (rule_moments.sxx * rule_moments.syy));
        d.dependence_class = d.regression_r2 >= 0.70 ? "dependencia_funcional_exploratoria_alta" :
                             (d.regression_r2 >= 0.40 ? "dependencia_funcional_exploratoria_moderada" :
                                                        "dependencia_funcional_exploratoria_baja");
    }
    if (!isnan(d.rule_correlation) && fabs(d.rule_correlation) >= 0.40) ++d.criteria_met;
    if (d.complete_pattern_fraction >= 0.50) ++d.criteria_met;
    if (n >= 4 && d.regression_r2 >= 0.40) ++d.criteria_met;
    d.criteria_score = (double)d.criteria_met / 3.0;
    const char *const coupling_names[4] = {
        "sin_evidencia_suficiente_de_acoplamiento", "acoplamiento_interpretado_debil",
        "acoplamiento_interpretado_moderado", "acoplamiento_interpretado_fuerte"
    };
    d.coupling_class = coupling_names[d.criteria_met];
    d.level5_present = d.criteria_met >= 2;
    d.level5_decision = d.level5_present ? "posible_ecosistema_dinamico_aprendido_exploratorio" :
                                             "base_ecosistemica_con_evidencia_dinamica";
    *out = d;
    return VMAR_ADTR_OK;
}
