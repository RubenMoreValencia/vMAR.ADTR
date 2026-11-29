#include "fixture.h"

/* Assertions are part of the test contract, even for Release builds. */
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static int near(double actual, double expected) {
    return fabs(actual - expected) < 1e-12;
}

static void test_historical_fixture(void) {
    vmar_adtr_model *m = NULL;
    assert(adtr_f2_fixture_create(&m) == VMAR_ADTR_OK);
    assert(strcmp(vmar_adtr_profile(), "legacy_r_0_1_0") == 0);

    size_t n = 999;
    assert(vmar_adtr_projection_count(m, &n) == VMAR_ADTR_OK && n == 14);
    assert(vmar_adtr_point_count(m, &n) == VMAR_ADTR_OK && n == 4);
    const char *name = NULL;
    assert(vmar_adtr_point_at(m, 0, &name) == VMAR_ADTR_OK);
    assert(strcmp(name, "y") == 0);
    assert(vmar_adtr_transform_count(m, "y", &n) == VMAR_ADTR_OK && n == 20);
    assert(vmar_adtr_graph_edge_count(m, &n) == VMAR_ADTR_OK && n == 12);

    vmar_adtr_projection p = {0};
    assert(vmar_adtr_projection_get(m, 4, &p) == VMAR_ADTR_OK);
    assert(strcmp(p.system, "S_learned") == 0);
    assert(vmar_adtr_projection_get(m, 14, &p) == VMAR_ADTR_ERR_NOT_FOUND);

    vmar_adtr_point_metrics pm = {0};
    assert(vmar_adtr_point_metrics_compute(m, "y", &pm) == VMAR_ADTR_OK);
    assert(pm.row_count == 5 && pm.reference_coverage == 4);
    assert(pm.role_diversity == 5 && pm.function_diversity == 5);
    assert(pm.nature_diversity == 5 && near(pm.traceability_index, 1.0));

    vmar_adtr_transform_metrics tm = {0};
    assert(vmar_adtr_transform_metrics_compute(m, "y", &tm) == VMAR_ADTR_OK);
    assert(tm.total == 20 && near(tm.equivalence_partial_total, 0.45));
    assert(near(tm.nonreducibility_total, 0.30));
    assert(near(tm.rates[VMAR_ADTR_FUNCTIONAL_EMERGENCE], 0.10));

    double complexity = -9;
    assert(vmar_adtr_complexity_compute(m, "y", NULL, 1, &complexity) == VMAR_ADTR_OK);
    assert(near(complexity, 0.725));

    vmar_adtr_transformation t = {0};
    assert(vmar_adtr_transform_at(m, "y", 0, &t) == VMAR_ADTR_OK);
    assert(t.origin == 1 && t.destination == 0);
    assert(t.classification == VMAR_ADTR_EQUIVALENCE_PARTIAL_INVERSE);
    assert(vmar_adtr_transform_at(m, "y", 20, &t) == VMAR_ADTR_ERR_NOT_FOUND);

    vmar_adtr_edge edge = {0};
    assert(vmar_adtr_graph_edge_at(m, 0, &edge) == VMAR_ADTR_OK);
    assert(strcmp(edge.from, "loss") == 0 && strcmp(edge.to, "y") == 0);
    assert(vmar_adtr_graph_edge_at(m, 12, &edge) == VMAR_ADTR_ERR_NOT_FOUND);

    vmar_adtr_node_metrics node = {0};
    assert(vmar_adtr_graph_node_metrics_compute(m, "y", &node) == VMAR_ADTR_OK);
    assert(node.in_degree == 3 && node.out_degree == 3);
    assert(node.total_degree == 6);
    assert(strcmp(node.node_type, "punto_factual_observado") == 0);
    assert(node.degree_centrality >= 0.0 && node.degree_centrality <= 1.0);
    assert(node.weight_centrality >= 0.0 && node.weight_centrality <= 1.0);

    assert(vmar_adtr_model_append(m, &ADTR_F2_ROWS[0]) == VMAR_ADTR_ERR_STATE);
    assert(vmar_adtr_model_seal(m) == VMAR_ADTR_ERR_STATE);
    vmar_adtr_model_release(m);
}

static void test_errors_and_atomicity(void) {
    vmar_adtr_model *m = NULL;
    assert(vmar_adtr_model_create(NULL) == VMAR_ADTR_ERR_ARGUMENT);
    assert(vmar_adtr_model_create(&m) == VMAR_ADTR_OK);
    size_t sentinel = 754;
    assert(vmar_adtr_projection_count(m, &sentinel) == VMAR_ADTR_ERR_STATE);
    assert(sentinel == 754);
    assert(vmar_adtr_model_seal(m) == VMAR_ADTR_ERR_INSUFFICIENT);

    vmar_adtr_projection invalid = ADTR_F2_ROWS[0];
    invalid.system = "";
    assert(vmar_adtr_model_append(m, &invalid) == VMAR_ADTR_ERR_ARGUMENT);

    char source[] = "source-owned";
    vmar_adtr_projection owned = {"p", "S_extra", "x", "r", "f", "n", source, ""};
    assert(vmar_adtr_model_append(m, &owned) == VMAR_ADTR_OK);
    source[0] = 'X';
    owned.source = "";
    owned.role = "different";
    assert(vmar_adtr_model_append(m, &owned) == VMAR_ADTR_OK);
    assert(vmar_adtr_model_seal(m) == VMAR_ADTR_OK);

    vmar_adtr_projection copy = {0};
    assert(vmar_adtr_projection_get(m, 0, &copy) == VMAR_ADTR_OK);
    assert(strcmp(copy.source, "source-owned") == 0);
    assert(vmar_adtr_projection_count(m, &sentinel) == VMAR_ADTR_OK && sentinel == 2);
    vmar_adtr_point_metrics pm = {0};
    assert(vmar_adtr_point_metrics_compute(m, "p", &pm) == VMAR_ADTR_OK);
    assert(near(pm.traceability_index, 0.5));

    vmar_adtr_transformation t = {0};
    assert(vmar_adtr_transform_at(m, "p", 0, &t) == VMAR_ADTR_OK);
    assert(t.classification == VMAR_ADTR_EQUIVALENCE_PARTIAL);
    assert(vmar_adtr_graph_edge_count(m, &sentinel) == VMAR_ADTR_ERR_INSUFFICIENT);
    assert(vmar_adtr_transform_count(m, "other", &sentinel) == VMAR_ADTR_ERR_NOT_FOUND);

    double result = 42.0;
    const double wrong_weights[6] = {1, 1, 1, -1, 1, 1};
    assert(vmar_adtr_complexity_compute(m, "p", wrong_weights, 1, &result) == VMAR_ADTR_ERR_NUMERIC);
    assert(near(result, 42.0));
    assert(vmar_adtr_point_metrics_compute(m, "not found", &pm) == VMAR_ADTR_ERR_NOT_FOUND);
    vmar_adtr_model_release(m);
}

static void test_indeterminate_and_identical(void) {
    vmar_adtr_model *m = NULL;
    assert(vmar_adtr_model_create(&m) == VMAR_ADTR_OK);
    const vmar_adtr_projection a = {"z", "S_new1", "rep_a", "role", "func", "nature", "src", ""};
    const vmar_adtr_projection b = {"z", "S_new2", "rep_b", "role", "func", "nature", "src", ""};
    const vmar_adtr_projection c = {"z", "S_new2", "rep_c", "role", "func", "nature", "src", ""};
    assert(vmar_adtr_model_append(m, &a) == VMAR_ADTR_OK);
    assert(vmar_adtr_model_append(m, &b) == VMAR_ADTR_OK);
    assert(vmar_adtr_model_append(m, &c) == VMAR_ADTR_OK);
    assert(vmar_adtr_model_seal(m) == VMAR_ADTR_OK);
    vmar_adtr_transform_metrics tm = {0};
    assert(vmar_adtr_transform_metrics_compute(m, "z", &tm) == VMAR_ADTR_OK);
    assert(tm.total == 6);
    assert(tm.counts[VMAR_ADTR_INDETERMINATE] == 4);
    assert(tm.counts[VMAR_ADTR_EQUIVALENCE_STRONG] == 2);
    vmar_adtr_model_release(m);
}

int main(void) {
    test_historical_fixture();
    test_errors_and_atomicity();
    test_indeterminate_and_identical();
    puts("test_adtr PASS");
    return 0;
}
