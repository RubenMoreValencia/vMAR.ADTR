#ifndef VMAR_ADTR_RELATIONAL_NETWORK_H
#define VMAR_ADTR_RELATIONAL_NETWORK_H
#include "trajectory_archive.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_ADTR_RELATIONAL_PROFILE "relational_network_v1"
#define VMAR_ADTR_RELATIONAL_TEXT 256
#define VMAR_ADTR_RELATIONAL_MAX_NODES 256
#define VMAR_ADTR_RELATIONAL_MAX_EDGES 1024
#define VMAR_ADTR_RELATIONAL_MAX_EVIDENCE 4096
typedef struct vmar_adtr_relational_network vmar_adtr_relational_network;
typedef enum { VMAR_ADTR_REL_IDENTITY, VMAR_ADTR_REL_REFERENTIAL, VMAR_ADTR_REL_TRANSFORMATION, VMAR_ADTR_REL_ASSOCIATION, VMAR_ADTR_REL_FUNCTIONAL, VMAR_ADTR_REL_COORDINATED, VMAR_ADTR_REL_COUPLING, VMAR_ADTR_REL_CAUSAL } vmar_adtr_relation_kind;
typedef enum { VMAR_ADTR_REL_UNKNOWN, VMAR_ADTR_REL_SUPPORTED, VMAR_ADTR_REL_REFUTED, VMAR_ADTR_REL_CONFLICT } vmar_adtr_relation_state;
typedef enum { VMAR_ADTR_EVIDENCE_SUPPORT, VMAR_ADTR_EVIDENCE_REFUTE, VMAR_ADTR_EVIDENCE_UNRESOLVED } vmar_adtr_relation_polarity;
typedef struct {char id[256],archive_id[256],record_id[256],namespace_id[256],point_id[256],context[256],function[256],object_id[256],run_id[256],representation[256],role[256],nature[256];} vmar_adtr_relation_node;
typedef struct {char id[256],context[256],criterion[256];size_t from,to;vmar_adtr_relation_kind kind;int directed,has_strength;double strength;} vmar_adtr_network_edge;
typedef struct {char id[256],archive_id[256],record_id[256],expected[65],computed[65],verifier[256],context[256],justification[256];size_t relation,ordinal;vmar_adtr_relation_polarity polarity;vmar_adtr_integrity integrity;int eligible;} vmar_adtr_relation_evidence;
typedef struct {size_t nodes,points,relations,evidence,eligible,states[4],types,functions,structural_arcs,supported_arcs,structural_components,supported_components,reciprocal_arcs;double density,supported_density,supported_fraction,evidence_coverage,conflict_fraction,reciprocity;} vmar_adtr_relation_summary;
vmar_adtr_status vmar_adtr_network_create(vmar_adtr_relational_network **out);
void vmar_adtr_network_release(vmar_adtr_relational_network *n);
/* Deep snapshot of public F7 metadata. archive_id is caller-assigned; a given
 * (archive_id,record_id) may be registered only once. No ownership of archive. */
vmar_adtr_status vmar_adtr_network_add_node(vmar_adtr_relational_network *n,const char *id,const char *archive_id,const vmar_adtr_archive *a,const char *record_id);
vmar_adtr_status vmar_adtr_network_add_relation(vmar_adtr_relational_network *n,const char *id,size_t from,size_t to,vmar_adtr_relation_kind kind,int directed,const char *context,const char *criterion,int has_strength,double strength);
/* Snapshot a specific archived check index, not the mutable latest status.
 * Only MATCH + explicit criterion/justification admits a polarity; no causal inference. */
vmar_adtr_status vmar_adtr_network_add_evidence(vmar_adtr_relational_network *n,const char *id,size_t relation,const char *archive_id,const vmar_adtr_archive *a,size_t check_index,vmar_adtr_relation_polarity polarity,const char *justification);
vmar_adtr_status vmar_adtr_network_node(const vmar_adtr_relational_network *n,size_t i,vmar_adtr_relation_node *out);
vmar_adtr_status vmar_adtr_network_relation(const vmar_adtr_relational_network *n,size_t i,vmar_adtr_network_edge *out);
vmar_adtr_status vmar_adtr_network_evidence(const vmar_adtr_relational_network *n,size_t i,vmar_adtr_relation_evidence *out);
vmar_adtr_status vmar_adtr_network_state(const vmar_adtr_relational_network *n,size_t i,vmar_adtr_relation_state *out);
vmar_adtr_status vmar_adtr_network_summarize(const vmar_adtr_relational_network *n,vmar_adtr_relation_summary *out);
vmar_adtr_status vmar_adtr_network_export(const vmar_adtr_relational_network *n,FILE *stream);
#ifdef __cplusplus
}
#endif
#endif
