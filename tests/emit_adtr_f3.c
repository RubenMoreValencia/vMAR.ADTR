#include "fixture_f3.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

static void cell(const char *s) {
    putchar('"');
    if (s != NULL) for (; *s; ++s) {
        if (*s == '"') putchar('"');
        putchar((unsigned char)*s);
    }
    putchar('"');
}

static void emit(const char *section, const char *scenario, const char *origin,
                 const char *destination, const char *metric,
                 const char *value, const char *label) {
    const char *const fields[7] = {section, scenario, origin, destination,
                                    metric, value, label};
    for (size_t i = 0; i < 7; ++i) {
        if (i) putchar(',');
        cell(fields[i]);
    }
    putchar('\n');
}

static void text_value(const char *section, const char *scenario,
                       const char *origin, const char *destination,
                       const char *metric, const char *label) {
    emit(section, scenario, origin, destination, metric, "", label);
}

static void value(const char *section, const char *scenario,
                  const char *origin, const char *destination,
                  const char *metric, double x) {
    char buffer[64];
    if (!isfinite(x)) buffer[0] = '\0';
    else (void)snprintf(buffer, sizeof(buffer), "%.17g", x);
    emit(section, scenario, origin, destination, metric, buffer, "");
}

#define NUM(S,P,Q,M,X) value((S),(P),(Q),"",(M),(X))
#define TXT(S,P,Q,M,X) text_value((S),(P),(Q),"",(M),(X))

int main(void) {
    puts("section,scenario,origin,destination,metric,value,label");
    for (size_t j = 0; j < sizeof(F3_CASES) / sizeof(F3_CASES[0]); ++j) {
        const f3_case *c = &F3_CASES[j];
        const vmar_adtr_trajectory t = f3_trajectory(c);
        vmar_adtr_dynamic_report r = {0};
        if (vmar_adtr_dynamics_analyze(&t, &r) != VMAR_ADTR_OK) return 2;
        NUM("summary", c->name, "", "transitions", r.transitions);
        for (size_t i = 0; i < r.transitions; ++i) {
            vmar_adtr_transition z = {0};
            if (vmar_adtr_transition_get(&t, i, &z) != VMAR_ADTR_OK) return 3;
            char idx[32];
            (void)snprintf(idx, sizeof(idx), "%zu", i+1);
            NUM("T", c->name, idx, "iteration", z.iteration);
            NUM("T", c->name, idx, "delta_loss", z.delta_loss);
            NUM("T", c->name, idx, "delta_grad_norm", z.delta_grad_norm);
            NUM("T", c->name, idx, "delta_eta", z.delta_eta);
            NUM("T", c->name, idx, "improvement_loss", z.improvement_loss);
            NUM("T", c->name, idx, "previous_eta_gradient_product", z.previous_eta_gradient_product);
            TXT("T", c->name, idx, "direction_loss", z.direction_loss);
            TXT("T", c->name, idx, "direction_grad_norm", z.direction_grad_norm);
            TXT("T", c->name, idx, "direction_eta", z.direction_eta);
            TXT("T", c->name, idx, "direction_improvement", z.direction_improvement);
        }
        for (size_t i = 0; i < 3; ++i) {
            const vmar_adtr_dynamic_pair *p = &r.pairs[i];
            value("pair", c->name, p->first, p->second, "coincidences", p->coincidences);
            value("pair", c->name, p->first, p->second, "agreement", p->agreement);
            text_value("pair", c->name, p->first, p->second, "coordination_class", p->coordination_class);
            value("pair", c->name, p->first, p->second, "correlation", p->correlation);
            text_value("pair", c->name, p->first, p->second, "correlation_class", p->correlation_class);
            text_value("pair", c->name, p->first, p->second, "level4_relation", p->level4_relation);
        }
        NUM("stabilization", c->name, "", "relative_loss_reduction", r.relative_loss_reduction);
        NUM("stabilization", c->name, "", "relative_gradient_reduction", r.relative_gradient_reduction);
        NUM("stabilization", c->name, "", "relative_eta_change", r.relative_eta_change);
        TXT("stabilization", c->name, "", "pattern", r.stabilization_pattern);

        NUM("level4", c->name, "", "relation_count", r.level4_relation_count);
        NUM("level4", c->name, "", "present", r.level4_present);
        TXT("level4", c->name, "", "decision", r.level4_decision);

        NUM("rule", c->name, "", "correlation", r.rule_correlation);
        TXT("rule", c->name, "", "class", r.rule_class);
        NUM("rule", c->name, "", "improvement_fraction", r.improvement_fraction);

        NUM("consistency", c->name, "", "improved_gradient_decreased", r.improved_gradient_decreased);
        NUM("consistency", c->name, "", "eta_nonincreasing", r.eta_nonincreasing);
        NUM("consistency", c->name, "", "complete_pattern", r.complete_pattern);
        NUM("consistency", c->name, "", "improved_gradient_decreased_fraction", r.improved_gradient_decreased_fraction);
        NUM("consistency", c->name, "", "eta_nonincreasing_fraction", r.eta_nonincreasing_fraction);
        NUM("consistency", c->name, "", "complete_pattern_fraction", r.complete_pattern_fraction);
        TXT("consistency", c->name, "", "class", r.consistency_class);

        NUM("regression", c->name, "", "r2", r.regression_r2);
        NUM("regression", c->name, "", "slope", r.regression_slope);
        NUM("regression", c->name, "", "intercept", r.regression_intercept);
        TXT("regression", c->name, "", "class", r.dependence_class);

        NUM("level5", c->name, "", "criteria_met", r.criteria_met);
        NUM("level5", c->name, "", "score", r.criteria_score);
        NUM("level5", c->name, "", "present", r.level5_present);
        TXT("level5", c->name, "", "coupling_class", r.coupling_class);
        TXT("level5", c->name, "", "decision", r.level5_decision);
    }
    return 0;
}
