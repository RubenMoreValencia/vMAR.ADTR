#ifndef VMAR_ADTR_MATURITY_H
#define VMAR_ADTR_MATURITY_H
#include "adtr.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_ADTR_MATURITY_COUNT 14
#define VMAR_ADTR_MATURITY_RULES "legacy_r_0_1_0/F6-v1"
typedef struct { const char *id, *type; double traceability; } vmar_adtr_maturity_node;
typedef struct { const char *from, *to, *type, *justification; } vmar_adtr_maturity_edge;
typedef struct { double value[14], weight[14], score; int meets[14], levels[5]; size_t met_count; const char *category, *decision, *justification; unsigned interpretation_flags; } vmar_adtr_maturity_result;
const char *vmar_adtr_maturity_indicator(size_t i);
/* All strings borrowed during call. Finite traceability in [0,1], unique IDs,
 * nonempty collection and edges; dangling endpoints rejected intentionally.
 * NULL weights uses original R defaults. Output unchanged on failure. */
vmar_adtr_status vmar_adtr_maturity_compute(const vmar_adtr_maturity_node *nodes, size_t nn, const vmar_adtr_maturity_edge *edges, size_t ne, const vmar_adtr_projection *rows, size_t nr, const double weights[14], vmar_adtr_maturity_result *out);
/* Convenience adapter for sealed native model; historical graph only (levels 1–3). */
vmar_adtr_status vmar_adtr_maturity_from_model(const vmar_adtr_model *model, const double weights[14], vmar_adtr_maturity_result *out);
/* Independent evidence dimensions; no automatic inference from legacy labels. */
typedef enum { VMAR_ADTR_EVIDENCE_UNKNOWN=0, VMAR_ADTR_EVIDENCE_CONFIRMED=1, VMAR_ADTR_EVIDENCE_NOT_MET=2, VMAR_ADTR_EVIDENCE_NOT_APPLICABLE=3 } vmar_adtr_evidence_state;
#define VMAR_ADTR_EVIDENCE_PROFILE "evidence_verified_v1"
typedef struct { vmar_adtr_evidence_state state; double value; const char *source,*route,*artifact,*justification; } vmar_adtr_evidence_dimension;
typedef struct { size_t confirmed, not_met, unknown, not_applicable; double coverage; } vmar_adtr_evidence_summary;
/* Six dimensions T, DR, DF, CG, ED, RM. Confirmed/not_met values in [0,1],
 * require all four provenance strings. No aggregate score until calibrated. */
vmar_adtr_status vmar_adtr_evidence_evaluate(const vmar_adtr_evidence_dimension dimensions[6], vmar_adtr_evidence_summary *out);
#ifdef __cplusplus
}
#endif
#endif
