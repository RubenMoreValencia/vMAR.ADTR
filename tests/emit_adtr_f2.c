#include "fixture.h"

#include <stdio.h>
#include <string.h>

static void csv_cell(const char *s) {
    if (s == NULL) s = "";
    putchar('"');
    for (; *s != '\0'; ++s) {
        if (*s == '"') putchar('"');
        putchar((unsigned char)*s);
    }
    putchar('"');
}

static void emit(const char *section, const char *point, const char *origin,
                 const char *destination, const char *metric,
                 const char *value, const char *label) {
    const char *const cells[7] = {section, point, origin, destination, metric, value, label};
    for (size_t i = 0; i < 7; ++i) {
        if (i) putchar(',');
        csv_cell(cells[i]);
    }
    putchar('\n');
}

static void number(const char *section, const char *point,
                   const char *origin, const char *destination,
                   const char *metric, double value) {
    char buf[64];
    (void)snprintf(buf, sizeof(buf), "%.17g", value);
    emit(section, point, origin, destination, metric, buf, "");
}

static void count_row(const char *section, const char *point,
                      const char *origin, const char *destination,
                      const char *metric, size_t value) {
    number(section, point, origin, destination, metric, (double)value);
}

static int error(vmar_adtr_status st) {
    if (st == VMAR_ADTR_OK) return 0;
    fprintf(stderr, "emit_adtr_f2: %s\n", vmar_adtr_status_message(st));
    return 1;
}

int main(void) {
    vmar_adtr_model *m = NULL;
    if (error(adtr_f2_fixture_create(&m))) return 1;
    puts("section,point,origin,destination,metric,value,label");

    size_t nrows = 0, npoints = 0, nedges = 0;
    if (error(vmar_adtr_projection_count(m, &nrows)) ||
        error(vmar_adtr_point_count(m, &npoints)) ||
        error(vmar_adtr_graph_edge_count(m, &nedges))) return 1;

    count_row("summary", "", "", "", "projection_count", nrows);
    count_row("summary", "", "", "", "point_count", npoints);
    count_row("summary", "", "", "", "edge_count", nedges);

    const char *const field_names[] = {
        "system", "representation", "role", "function", "nature", "source", "observation"
    };
    const char *previous = NULL;
    size_t local = 0;
    for (size_t i = 0; i < nrows; ++i) {
        vmar_adtr_projection row = {0};
        if (error(vmar_adtr_projection_get(m, i, &row))) return 1;
        if (previous == NULL || strcmp(previous, row.point) != 0) local = 0;
        previous = row.point;
        ++local;
        char index[32];
        (void)snprintf(index, sizeof(index), "%zu", local);
        const char *const values[] = {
            row.system, row.representation, row.role, row.function,
            row.nature, row.source, row.observation
        };
        for (size_t k = 0; k < 7; ++k)
            emit("M", row.point, index, "", field_names[k], "", values[k]);
    }

    for (size_t i = 0; i < npoints; ++i) {
        const char *point = NULL;
        if (error(vmar_adtr_point_at(m, i, &point))) return 1;
        vmar_adtr_point_metrics pm = {0};
        vmar_adtr_transform_metrics tm = {0};
        vmar_adtr_node_metrics nm = {0};
        if (error(vmar_adtr_point_metrics_compute(m, point, &pm)) ||
            error(vmar_adtr_transform_metrics_compute(m, point, &tm)) ||
            error(vmar_adtr_graph_node_metrics_compute(m, point, &nm))) return 1;

        count_row("M_metrics", point, "", "", "rows", pm.row_count);
        count_row("M_metrics", point, "", "", "coverage", pm.reference_coverage);
        count_row("M_metrics", point, "", "", "representations", pm.representation_diversity);
        count_row("M_metrics", point, "", "", "roles", pm.role_diversity);
        count_row("M_metrics", point, "", "", "functions", pm.function_diversity);
        count_row("M_metrics", point, "", "", "natures", pm.nature_diversity);
        number("M_metrics", point, "", "", "traceability", pm.traceability_index);

        count_row("K_metrics", point, "", "", "total", tm.total);
        for (size_t k = 0; k < VMAR_ADTR_CLASS_COUNT; ++k) {
            char metric[90];
            (void)snprintf(metric, sizeof(metric), "count_%s", vmar_adtr_class_name((vmar_adtr_class)k));
            count_row("K_metrics", point, "", "", metric, tm.counts[k]);
            (void)snprintf(metric, sizeof(metric), "index_%s", vmar_adtr_class_name((vmar_adtr_class)k));
            number("K_metrics", point, "", "", metric, tm.rates[k]);
        }
        number("K_metrics", point, "", "", "index_equivalencia_parcial_total", tm.equivalence_partial_total);
        number("K_metrics", point, "", "", "index_no_reducibilidad_total", tm.nonreducibility_total);

        double complexity = 0.0;
        if (error(vmar_adtr_complexity_compute(m, point, NULL, 1, &complexity))) return 1;
        number("I", point, "", "", "complejidad_punto", complexity);

        emit("G_node", point, "", "", "type", "", nm.node_type);
        count_row("G_node", point, "", "", "in_degree", nm.in_degree);
        count_row("G_node", point, "", "", "out_degree", nm.out_degree);
        count_row("G_node", point, "", "", "degree", nm.total_degree);
        number("G_node", point, "", "", "in_weight", nm.in_weight);
        number("G_node", point, "", "", "out_weight", nm.out_weight);
        number("G_node", point, "", "", "weight", nm.total_weight);
        number("G_node", point, "", "", "degree_centrality", nm.degree_centrality);
        number("G_node", point, "", "", "weight_centrality", nm.weight_centrality);

        size_t nk = 0;
        if (error(vmar_adtr_transform_count(m, point, &nk))) return 1;
        for (size_t j = 0; j < nk; ++j) {
            vmar_adtr_transformation t = {0};
            if (error(vmar_adtr_transform_at(m, point, j, &t))) return 1;
            char origin[32], dest[32];
            (void)snprintf(origin, sizeof(origin), "%zu", t.origin + 1);
            (void)snprintf(dest, sizeof(dest), "%zu", t.destination + 1);
            emit("K", point, origin, dest, "class", "", vmar_adtr_class_name(t.classification));
            emit("K", point, origin, dest, "justification", "", t.justification);
        }
    }

    for (size_t i = 0; i < nedges; ++i) {
        vmar_adtr_edge edge = {0};
        if (error(vmar_adtr_graph_edge_at(m, i, &edge))) return 1;
        emit("G_edge", "", edge.from, edge.to, "type", "", vmar_adtr_relation_name(edge.relation));
        number("G_edge", "", edge.from, edge.to, "weight", edge.weight);
    }
    vmar_adtr_model_release(m);
    return 0;
}
