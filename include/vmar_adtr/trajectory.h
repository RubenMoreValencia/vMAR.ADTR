#ifndef VMAR_ADTR_TRAJECTORY_H
#define VMAR_ADTR_TRAJECTORY_H
#include "adtr.h"
#include <stdint.h>
#include <stdio.h>
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_ADTR_TRAJECTORY_PROFILE "generalized_trajectory_v1"
typedef struct vmar_adtr_trajectory vmar_adtr_trajectory;
typedef enum { VMAR_ADTR_COORD_TIME, VMAR_ADTR_COORD_ITERATION, VMAR_ADTR_COORD_REVISION, VMAR_ADTR_COORD_EVENT, VMAR_ADTR_COORD_VERSION, VMAR_ADTR_COORD_TRANSFORMATION } vmar_adtr_coordinate_kind;
typedef enum { VMAR_ADTR_RECORD_OBSERVATION, VMAR_ADTR_RECORD_EVENT, VMAR_ADTR_RECORD_REVISION, VMAR_ADTR_RECORD_TRANSFORMATION } vmar_adtr_record_kind;
typedef enum { VMAR_ADTR_ARTIFACT_ABSENT, VMAR_ADTR_ARTIFACT_DECLARED, VMAR_ADTR_ARTIFACT_MATCH, VMAR_ADTR_ARTIFACT_MISMATCH } vmar_adtr_integrity;
/* Identity is (namespace_id, point_id); object_id and run_id are provenance.
 * record_id unique in ledger. Predecessors are explicit, not inferred from
 * row order or coordinates; same point identity, may cross runs/contexts.
 * Numeric coordinate finite for time/iteration/revision; latter two integral,
 * nonnegative and <= 2^53-1. Other kinds use coordinate_label, numeric ignored.
 * State vector has schema and unit; empty vector allowed for non-observations.
 * All strings UTF-8 bytes, no ASCII controls; no Unicode normalization. */
typedef struct {
    const char *record_id,*namespace_id,*point_id,*object_id,*run_id;
    const char *context,*representation,*role,*function,*nature;
    vmar_adtr_record_kind kind;
    vmar_adtr_coordinate_kind coordinate_kind;
    double coordinate;
    const char *coordinate_label;
    const char *schema,*unit;
    const double *values;
    size_t value_count;
    const char *source,*route,*artifact,*justification,*sha256;
    const char *const *predecessors;
    size_t predecessor_count;
} vmar_adtr_observation;
typedef struct { vmar_adtr_observation observation; vmar_adtr_integrity integrity; } vmar_adtr_record;
typedef struct { size_t records, roots, edges, complete_provenance, declared, matched, mismatched, absent; } vmar_adtr_trajectory_summary;
vmar_adtr_status vmar_adtr_trajectory_create(vmar_adtr_trajectory **out);
void vmar_adtr_trajectory_release(vmar_adtr_trajectory *t);
/* Deep copy, transactional on error; all predecessor IDs must exist. */
vmar_adtr_status vmar_adtr_trajectory_append(vmar_adtr_trajectory *t,const vmar_adtr_observation *o);
vmar_adtr_status vmar_adtr_trajectory_count(const vmar_adtr_trajectory *t,size_t *out);
/* Borrowed contents valid until release, integrity snapshot may become stale. */
vmar_adtr_status vmar_adtr_trajectory_get(const vmar_adtr_trajectory *t,size_t index,vmar_adtr_record *out);
vmar_adtr_status vmar_adtr_trajectory_find(const vmar_adtr_trajectory *t,const char *id,size_t *out);
/* Strict precedence: true only via explicit directed path, not reflexive. */
vmar_adtr_status vmar_adtr_trajectory_precedes(const vmar_adtr_trajectory *t,const char *a,const char *b,int *out);
vmar_adtr_status vmar_adtr_trajectory_summarize(const vmar_adtr_trajectory *t,vmar_adtr_trajectory_summary *out);
/* SHA-256 over exact bytes; digest comparison is integrity, not authenticity.
 * Empty bytes allowed with NULL, len=0. Lowercase hex digest required. */
vmar_adtr_status vmar_adtr_sha256(const void *bytes,size_t len,char out[65]);
vmar_adtr_status vmar_adtr_trajectory_verify(vmar_adtr_trajectory *t,const char *id,const void *bytes,size_t len,vmar_adtr_integrity *out);
/* Structured TSV snapshot, including provenance, edges, values and last check;
 * caller owns stream and must check fclose. Use C numeric locale. No importer. */
vmar_adtr_status vmar_adtr_trajectory_export(const vmar_adtr_trajectory *t,FILE *stream);
#ifdef __cplusplus
}
#endif
#endif
