#ifndef VMAR_ADTR_NETWORK_SCIENCE_H
#define VMAR_ADTR_NETWORK_SCIENCE_H
#include "relational_network.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_ADTR_NETWORK_BUNDLE_PROFILE "network_bundle_v1"
#define VMAR_ADTR_NETWORK_SCIENCE_PROFILE "contextual_network_interval_v1"
#define VMAR_ADTR_NETWORK_MAX_ARCHIVES 32
/* Bindings are borrowed for write/evaluation. Bundle read owns all recovered data. */
typedef struct {const char *id; const vmar_adtr_archive *archive;} vmar_adtr_network_binding;
typedef struct vmar_adtr_network_bundle vmar_adtr_network_bundle;
vmar_adtr_status vmar_adtr_network_bundle_write(const vmar_adtr_relational_network *n,const vmar_adtr_network_binding *bindings,size_t count,FILE *stream);
vmar_adtr_status vmar_adtr_network_bundle_read(FILE *stream,vmar_adtr_network_bundle **out);
void vmar_adtr_network_bundle_release(vmar_adtr_network_bundle *b);
const vmar_adtr_relational_network *vmar_adtr_network_bundle_network(const vmar_adtr_network_bundle *b);
size_t vmar_adtr_network_bundle_count(const vmar_adtr_network_bundle *b);
vmar_adtr_status vmar_adtr_network_bundle_binding(const vmar_adtr_network_bundle *b,size_t i,vmar_adtr_network_binding *out);
/* Fixed, explicit reference/function universes. Exact context and optional criterion
 * filters; NULL means all. Out-of-universe endpoint labels rejected. No causal inference.
 * Upper bound includes unknown/conflict but excludes refuted relations. */
typedef struct {const char *context,*criterion;const char *const *references,*const *functions;size_t reference_count,function_count;} vmar_adtr_network_scope;
typedef struct {size_t points,relations,states[4],arcs_lower,arcs_upper,reference_lower,reference_upper,function_lower,function_upper;double lower[3],upper[3];} vmar_adtr_network_interval;
vmar_adtr_status vmar_adtr_network_interval_compute(const vmar_adtr_relational_network *n,const vmar_adtr_network_scope *scope,vmar_adtr_network_interval *out);
/* Exact claim comparability: same endpoint records (unordered for undirected),
 * type, direction, criterion, optional strength and context. Different contexts
 * are reported separately; no semantic inference from identical labels. */
typedef enum {VMAR_ADTR_CLAIM_DIFFERENT,VMAR_ADTR_CLAIM_DIFFERENT_CONTEXT,VMAR_ADTR_CLAIM_COMPARABLE} vmar_adtr_claim_comparability;
typedef struct {vmar_adtr_claim_comparability comparability;vmar_adtr_relation_state left,right,combined;int combined_applicable;} vmar_adtr_claim_comparison;
vmar_adtr_status vmar_adtr_network_compare_claims(const vmar_adtr_relational_network *n,size_t left,size_t right,vmar_adtr_claim_comparison *out);
/* T is equal-archive average (no recovery credit unless separately compared).
 * ED and RM explicitly supplied; no automatic contradiction penalty.
 * F6 conservative output retained, final bounds tightened using T,DR,DF,CG. */
typedef struct {vmar_adtr_network_interval network;vmar_adtr_science_result conservative;double lower[6],upper[6],score_lower,score_upper;int identified;} vmar_adtr_network_science;
vmar_adtr_status vmar_adtr_network_science_compute(const vmar_adtr_network_bundle *b,const vmar_adtr_network_scope *scope,const vmar_adtr_evidence_dimension *ed,const vmar_adtr_evidence_dimension *rm,const double weights[6],vmar_adtr_network_science *out);
/* Recovery comparison uses separate recovered bundle and identical network snapshot;
 * archive-level equivalence is then evaluated by the original F7 API. */
vmar_adtr_status vmar_adtr_network_science_compute_recovered(const vmar_adtr_network_bundle *b,const vmar_adtr_network_bundle *recovered,const vmar_adtr_network_scope *scope,const vmar_adtr_evidence_dimension *ed,const vmar_adtr_evidence_dimension *rm,const double weights[6],vmar_adtr_network_science *out);
#ifdef __cplusplus
}
#endif
#endif
