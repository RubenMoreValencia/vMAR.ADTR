#include "internal.h"

#include <math.h>

static size_t unique_field(const vmar_adtr_model *m, const char *point,
                           size_t field, size_t count) {
    size_t unique = 0;
    for (size_t i = 0; i < count; ++i) {
        const vmar_adtr_row *r = vmar_adtr_nth_row_for(m, point, i);
        size_t j = 0;
        for (; j < i; ++j) {
            const vmar_adtr_row *previous = vmar_adtr_nth_row_for(m, point, j);
            if (vmar_adtr_same(r->fields[field], previous->fields[field])) break;
        }
        if (j == i) ++unique;
    }
    return unique;
}

vmar_adtr_status vmar_adtr_point_metrics_compute(const vmar_adtr_model *m,
                                                  const char *point,
                                                  vmar_adtr_point_metrics *out) {
    if (point == NULL || out == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    vmar_adtr_status st = vmar_adtr_require_sealed(m);
    if (st != VMAR_ADTR_OK) return st;
    const size_t n = vmar_adtr_count_rows_for(m, point);
    if (n == 0) return VMAR_ADTR_ERR_NOT_FOUND;
    size_t traced = 0;
    for (size_t i = 0; i < n; ++i) {
        const vmar_adtr_row *r = vmar_adtr_nth_row_for(m, point, i);
        if (r->fields[6][0] != '\0') ++traced;
    }
    const vmar_adtr_point_metrics temp = {
        n, unique_field(m, point, 1, n), unique_field(m, point, 2, n),
        unique_field(m, point, 3, n), unique_field(m, point, 4, n),
        unique_field(m, point, 5, n), (double)traced / (double)n
    };
    *out = temp;
    return VMAR_ADTR_OK;
}

vmar_adtr_status vmar_adtr_transform_metrics_compute(const vmar_adtr_model *m,
                                                      const char *point,
                                                      vmar_adtr_transform_metrics *out) {
    if (out == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    size_t n = 0;
    vmar_adtr_status st = vmar_adtr_transform_count(m, point, &n);
    if (st != VMAR_ADTR_OK) return st;
    vmar_adtr_transform_metrics result = {0};
    result.total = n;
    for (size_t i = 0; i < n; ++i) {
        vmar_adtr_transformation item = {0};
        st = vmar_adtr_transform_at(m, point, i, &item);
        if (st != VMAR_ADTR_OK) return st;
        ++result.counts[item.classification];
    }
    for (size_t i = 0; i < VMAR_ADTR_CLASS_COUNT; ++i)
        result.rates[i] = (double)result.counts[i] / (double)n;
    result.equivalence_partial_total =
        result.rates[VMAR_ADTR_EQUIVALENCE_PARTIAL] +
        result.rates[VMAR_ADTR_EQUIVALENCE_PARTIAL_INVERSE];
    result.nonreducibility_total =
        result.rates[VMAR_ADTR_NONREDUCIBILITY] +
        result.rates[VMAR_ADTR_NONREDUCIBILITY_INVERSE];
    *out = result;
    return VMAR_ADTR_OK;
}

static double scaled_count(size_t numerator, size_t maximum) {
    return maximum == 0 ? 0.0 : (double)numerator / (double)maximum;
}

vmar_adtr_status vmar_adtr_complexity_compute(const vmar_adtr_model *m,
                                               const char *point,
                                               const double weights[6],
                                               int single_point_basis,
                                               double *out) {
    if (point == NULL || out == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    const double default_weights[6] = {0.15, 0.20, 0.20, 0.10, 0.20, 0.15};
    const double *w = weights == NULL ? default_weights : weights;
    double sum = 0;
    for (size_t i = 0; i < 6; ++i) {
        if (!isfinite(w[i]) || w[i] < 0) return VMAR_ADTR_ERR_NUMERIC;
        sum += w[i];
    }
    if (!isfinite(sum) || sum <= 0) return VMAR_ADTR_ERR_NUMERIC;
    vmar_adtr_point_metrics pm = {0};
    vmar_adtr_transform_metrics tm = {0};
    vmar_adtr_status st = vmar_adtr_point_metrics_compute(m, point, &pm);
    if (st != VMAR_ADTR_OK) return st;
    st = vmar_adtr_transform_metrics_compute(m, point, &tm);
    if (st != VMAR_ADTR_OK) return st;

    size_t max_cover = pm.reference_coverage;
    size_t max_roles = pm.role_diversity;
    size_t max_functions = pm.function_diversity;
    if (!single_point_basis) {
        const size_t n = vmar_adtr_unique_points(m);
        for (size_t i = 0; i < n; ++i) {
            vmar_adtr_point_metrics other = {0};
            st = vmar_adtr_point_metrics_compute(m, vmar_adtr_nth_point(m, i), &other);
            if (st != VMAR_ADTR_OK) return st;
            if (other.reference_coverage > max_cover) max_cover = other.reference_coverage;
            if (other.role_diversity > max_roles) max_roles = other.role_diversity;
            if (other.function_diversity > max_functions) max_functions = other.function_diversity;
        }
    }
    const double v =
        w[0] * scaled_count(pm.reference_coverage, max_cover) +
        w[1] * scaled_count(pm.role_diversity, max_roles) +
        w[2] * scaled_count(pm.function_diversity, max_functions) +
        w[3] * pm.traceability_index +
        w[4] * tm.nonreducibility_total +
        w[5] * tm.rates[VMAR_ADTR_FUNCTIONAL_EMERGENCE];
    *out = v / sum;
    return VMAR_ADTR_OK;
}
