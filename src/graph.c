#include "internal.h"

const char *vmar_adtr_relation_name(vmar_adtr_relation relation) {
    switch (relation) {
        case VMAR_ADTR_RELATION_COEXISTENCE: return "relacion_de_coexistencia";
        case VMAR_ADTR_RELATION_SYSTEM: return "relacion_por_sistema";
        case VMAR_ADTR_RELATION_FUNCTION: return "relacion_por_funcion";
        case VMAR_ADTR_RELATION_SYSTEM_FUNCTION: return "relacion_sistemico_funcional";
        default: return NULL;
    }
}

static int common_field(const vmar_adtr_model *m, const char *from,
                        const char *to, size_t field) {
    for (size_t i = 0; i < m->length; ++i) {
        if (!vmar_adtr_same(m->rows[i].fields[0], from)) continue;
        for (size_t j = 0; j < m->length; ++j) {
            if (vmar_adtr_same(m->rows[j].fields[0], to) &&
                vmar_adtr_same(m->rows[i].fields[field], m->rows[j].fields[field]))
                return 1;
        }
    }
    return 0;
}

vmar_adtr_status vmar_adtr_graph_edge_count(const vmar_adtr_model *m,
                                            size_t *count) {
    if (count == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    vmar_adtr_status st = vmar_adtr_require_sealed(m);
    if (st != VMAR_ADTR_OK) return st;
    const size_t n = vmar_adtr_unique_points(m);
    if (n < 2) return VMAR_ADTR_ERR_INSUFFICIENT;
    if (n > SIZE_MAX / (n - 1)) return VMAR_ADTR_ERR_OVERFLOW;
    *count = n * (n - 1);
    return VMAR_ADTR_OK;
}

vmar_adtr_status vmar_adtr_graph_edge_at(const vmar_adtr_model *m,
                                         size_t index, vmar_adtr_edge *out) {
    if (out == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    size_t count = 0;
    vmar_adtr_status st = vmar_adtr_graph_edge_count(m, &count);
    if (st != VMAR_ADTR_OK) return st;
    if (index >= count) return VMAR_ADTR_ERR_NOT_FOUND;
    const size_t n = vmar_adtr_unique_points(m);
    const size_t destination = index / (n - 1);
    const size_t offset = index % (n - 1);
    const size_t origin = offset >= destination ? offset + 1 : offset;
    const char *from = vmar_adtr_nth_point(m, origin);
    const char *to = vmar_adtr_nth_point(m, destination);
    const int common_system = common_field(m, from, to, 1);
    const int common_function = common_field(m, from, to, 4);
    vmar_adtr_relation kind = VMAR_ADTR_RELATION_COEXISTENCE;
    if (common_system && common_function) kind = VMAR_ADTR_RELATION_SYSTEM_FUNCTION;
    else if (common_system) kind = VMAR_ADTR_RELATION_SYSTEM;
    else if (common_function) kind = VMAR_ADTR_RELATION_FUNCTION;
    *out = (vmar_adtr_edge){from, to, kind,
        kind == VMAR_ADTR_RELATION_SYSTEM_FUNCTION ? 2.0 :
        (kind == VMAR_ADTR_RELATION_SYSTEM ? 1.0 : 0.5)};
    return VMAR_ADTR_OK;
}

static const char *node_type(const vmar_adtr_model *m, const char *point) {
    int obs = 0, control = 0, learned = 0;
    for (size_t i = 0; i < m->length; ++i) {
        if (!vmar_adtr_same(m->rows[i].fields[0], point)) continue;
        const char *system = m->rows[i].fields[1];
        if (vmar_adtr_same(system, "S_obs")) obs = 1;
        if (vmar_adtr_same(system, "S_ctrl")) control = 1;
        if (vmar_adtr_same(system, "S_learned")) learned = 1;
    }
    if (obs) return "punto_factual_observado";
    if (control && learned) return "senal_interna_transformacional";
    return "punto_referencial_interno";
}

static vmar_adtr_status node_raw(const vmar_adtr_model *m, const char *point,
                                 vmar_adtr_node_metrics *out) {
    size_t edge_count = 0;
    vmar_adtr_status st = vmar_adtr_graph_edge_count(m, &edge_count);
    if (st != VMAR_ADTR_OK) return st;
    vmar_adtr_node_metrics tmp = {0};
    for (size_t i = 0; i < edge_count; ++i) {
        vmar_adtr_edge edge = {0};
        st = vmar_adtr_graph_edge_at(m, i, &edge);
        if (st != VMAR_ADTR_OK) return st;
        if (vmar_adtr_same(edge.from, point)) {
            ++tmp.out_degree;
            tmp.out_weight += edge.weight;
        }
        if (vmar_adtr_same(edge.to, point)) {
            ++tmp.in_degree;
            tmp.in_weight += edge.weight;
        }
    }
    tmp.total_degree = tmp.in_degree + tmp.out_degree;
    tmp.total_weight = tmp.in_weight + tmp.out_weight;
    tmp.node_type = node_type(m, point);
    *out = tmp;
    return VMAR_ADTR_OK;
}

vmar_adtr_status vmar_adtr_graph_node_metrics_compute(const vmar_adtr_model *m,
                                                       const char *point,
                                                       vmar_adtr_node_metrics *out) {
    if (point == NULL || out == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    vmar_adtr_status st = vmar_adtr_require_sealed(m);
    if (st != VMAR_ADTR_OK) return st;
    if (vmar_adtr_count_rows_for(m, point) == 0) return VMAR_ADTR_ERR_NOT_FOUND;
    vmar_adtr_node_metrics result = {0};
    st = node_raw(m, point, &result);
    if (st != VMAR_ADTR_OK) return st;
    size_t max_degree = 0;
    double max_weight = 0.0;
    const size_t points = vmar_adtr_unique_points(m);
    for (size_t i = 0; i < points; ++i) {
        vmar_adtr_node_metrics candidate = {0};
        st = node_raw(m, vmar_adtr_nth_point(m, i), &candidate);
        if (st != VMAR_ADTR_OK) return st;
        if (candidate.total_degree > max_degree) max_degree = candidate.total_degree;
        if (candidate.total_weight > max_weight) max_weight = candidate.total_weight;
    }
    result.degree_centrality = max_degree == 0 ? 0.0 :
        (double)result.total_degree / (double)max_degree;
    result.weight_centrality = max_weight == 0 ? 0.0 :
        result.total_weight / max_weight;
    *out = result;
    return VMAR_ADTR_OK;
}
