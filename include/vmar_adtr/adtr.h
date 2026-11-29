#ifndef VMAR_ADTR_ADTR_H
#define VMAR_ADTR_ADTR_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define VMAR_ADTR_VERSION_MAJOR 0
#define VMAR_ADTR_VERSION_MINOR 3
#define VMAR_ADTR_VERSION_PATCH 0
#define VMAR_ADTR_PROFILE_LEGACY "legacy_r_0_1_0"

/* ADTR-F2/F3/F4: read-only interpretation, never training or intervention. */
typedef enum vmar_adtr_status {
    VMAR_ADTR_OK = 0,
    VMAR_ADTR_ERR_ARGUMENT = 1,
    VMAR_ADTR_ERR_MEMORY = 2,
    VMAR_ADTR_ERR_OVERFLOW = 3,
    VMAR_ADTR_ERR_STATE = 4,
    VMAR_ADTR_ERR_NOT_FOUND = 5,
    VMAR_ADTR_ERR_INSUFFICIENT = 6,
    VMAR_ADTR_ERR_NUMERIC = 7
} vmar_adtr_status;

const char *vmar_adtr_status_message(vmar_adtr_status status);
const char *vmar_adtr_profile(void);

typedef struct vmar_adtr_model vmar_adtr_model;

/* Strings are copied deeply on append. All fields except source and
 * observation must be non-NULL/nonempty; source may be empty or NULL and then
 * contributes zero to the legacy traceability index. No normalization is
 * performed on UTF-8 strings. R categories are compared byte-for-byte. */
typedef struct vmar_adtr_projection {
    const char *point;
    const char *system;
    const char *representation;
    const char *role;
    const char *function;
    const char *nature;
    const char *source;
    const char *observation;
} vmar_adtr_projection;

vmar_adtr_status vmar_adtr_model_create(vmar_adtr_model **out);
void vmar_adtr_model_release(vmar_adtr_model *model);
vmar_adtr_status vmar_adtr_model_append(vmar_adtr_model *model,
                                       const vmar_adtr_projection *projection);
vmar_adtr_status vmar_adtr_model_seal(vmar_adtr_model *model);
vmar_adtr_status vmar_adtr_projection_count(const vmar_adtr_model *model,
                                           size_t *count);
/* Returned strings are borrowed and remain valid until model_release. */
vmar_adtr_status vmar_adtr_projection_get(const vmar_adtr_model *model,
                                         size_t index,
                                         vmar_adtr_projection *out);
vmar_adtr_status vmar_adtr_point_count(const vmar_adtr_model *model,
                                      size_t *count);
vmar_adtr_status vmar_adtr_point_at(const vmar_adtr_model *model,
                                   size_t index, const char **point);

typedef enum vmar_adtr_class {
    VMAR_ADTR_EQUIVALENCE_STRONG = 0,
    VMAR_ADTR_EQUIVALENCE_PARTIAL = 1,
    VMAR_ADTR_EQUIVALENCE_PARTIAL_INVERSE = 2,
    VMAR_ADTR_COMPLEMENTARITY = 3,
    VMAR_ADTR_NONREDUCIBILITY = 4,
    VMAR_ADTR_NONREDUCIBILITY_INVERSE = 5,
    VMAR_ADTR_FUNCTIONAL_EMERGENCE = 6,
    VMAR_ADTR_INDETERMINATE = 7,
    VMAR_ADTR_CLASS_COUNT = 8
} vmar_adtr_class;

const char *vmar_adtr_class_name(vmar_adtr_class kind);

typedef struct vmar_adtr_transformation {
    /* Zero-based indices local to point, not global projection indices. */
    size_t origin;
    size_t destination;
    vmar_adtr_class classification;
    const char *justification; /* static string owned by the library */
} vmar_adtr_transformation;

/* K(p) includes all ordered pairs of distinct rows, including pairs of
 * projections in the same referential system: n*(n-1). Index order follows
 * R's expand.grid(origen=1:n, destino=1:n), minus diagonal rows. */
vmar_adtr_status vmar_adtr_transform_count(const vmar_adtr_model *model,
                                           const char *point, size_t *count);
vmar_adtr_status vmar_adtr_transform_at(const vmar_adtr_model *model,
                                        const char *point, size_t index,
                                        vmar_adtr_transformation *out);

typedef struct vmar_adtr_point_metrics {
    size_t row_count;
    size_t reference_coverage;
    size_t representation_diversity;
    size_t role_diversity;
    size_t function_diversity;
    size_t nature_diversity;
    double traceability_index;
} vmar_adtr_point_metrics;

typedef struct vmar_adtr_transform_metrics {
    size_t total;
    size_t counts[VMAR_ADTR_CLASS_COUNT];
    double rates[VMAR_ADTR_CLASS_COUNT];
    double equivalence_partial_total;
    double nonreducibility_total;
} vmar_adtr_transform_metrics;

vmar_adtr_status vmar_adtr_point_metrics_compute(const vmar_adtr_model *model,
                                                 const char *point,
                                                 vmar_adtr_point_metrics *out);
vmar_adtr_status vmar_adtr_transform_metrics_compute(const vmar_adtr_model *model,
                                                     const char *point,
                                                     vmar_adtr_transform_metrics *out);

/* weights order: reference_coverage, roles, functions, traceability,
 * nonreducibility_total, functional_emergence. NULL means R defaults
 * (0.15, 0.20, 0.20, 0.10, 0.20, 0.15). Positive weights normalized to 1.
 * 'single_point_basis' reproduces the R one-row input's normalization.
 * Otherwise the maxima are computed across points in this model. */
vmar_adtr_status vmar_adtr_complexity_compute(const vmar_adtr_model *model,
                                              const char *point,
                                              const double weights[6],
                                              int single_point_basis,
                                              double *out);

typedef enum vmar_adtr_relation {
    VMAR_ADTR_RELATION_COEXISTENCE = 0,
    VMAR_ADTR_RELATION_SYSTEM = 1,
    VMAR_ADTR_RELATION_FUNCTION = 2,
    VMAR_ADTR_RELATION_SYSTEM_FUNCTION = 3
} vmar_adtr_relation;

const char *vmar_adtr_relation_name(vmar_adtr_relation relation);

typedef struct vmar_adtr_edge {
    const char *from;
    const char *to;
    vmar_adtr_relation relation;
    double weight;
} vmar_adtr_edge;

typedef struct vmar_adtr_node_metrics {
    size_t in_degree;
    size_t out_degree;
    size_t total_degree;
    double in_weight;
    double out_weight;
    double total_weight;
    double degree_centrality;
    double weight_centrality;
    const char *node_type; /* static R-compatible label */
} vmar_adtr_node_metrics;

vmar_adtr_status vmar_adtr_graph_edge_count(const vmar_adtr_model *model,
                                           size_t *count);
vmar_adtr_status vmar_adtr_graph_edge_at(const vmar_adtr_model *model,
                                        size_t index, vmar_adtr_edge *out);
vmar_adtr_status vmar_adtr_graph_node_metrics_compute(const vmar_adtr_model *model,
                                                      const char *point,
                                                      vmar_adtr_node_metrics *out);

#ifdef __cplusplus
}
#endif
#endif
