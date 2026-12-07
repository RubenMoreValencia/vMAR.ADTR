#ifndef VMAR_ADTR_TRAJECTORY_ARCHIVE_H
#define VMAR_ADTR_TRAJECTORY_ARCHIVE_H
#include "trajectory.h"
#include "maturity_science.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_ADTR_ARCHIVE_PROFILE "trajectory_archive_v1"
#define VMAR_ADTR_TRACE_PROFILE "traceability_interval_v1"
typedef struct vmar_adtr_archive vmar_adtr_archive;
typedef enum { VMAR_ADTR_ARTIFACT_REQUIRED, VMAR_ADTR_ARTIFACT_NOT_REQUIRED } vmar_adtr_artifact_policy;
typedef struct { const char *record_id,*verifier,*context,*expected,*computed; size_t ordinal,byte_count; vmar_adtr_integrity integrity; } vmar_adtr_check;
typedef struct { double lower[6],upper[6], aggregate_lower,aggregate_upper,coverage; size_t applicable,identified; } vmar_adtr_trace_result;
typedef struct { vmar_adtr_science_result conservative; double lower,upper; } vmar_adtr_trace_maturity;
vmar_adtr_status vmar_adtr_archive_create(vmar_adtr_archive **out);
void vmar_adtr_archive_release(vmar_adtr_archive *a);
const vmar_adtr_trajectory *vmar_adtr_archive_trajectory(const vmar_adtr_archive *a);
/* Explicit coordinate unit for numeric coordinates; empty for label coordinates.
 * Artifact applicability is caller-declared. No implicit unit conversion. */
vmar_adtr_status vmar_adtr_archive_append(vmar_adtr_archive *a,const vmar_adtr_observation *o,const char *coordinate_unit,vmar_adtr_artifact_policy policy);
vmar_adtr_status vmar_adtr_archive_metadata(const vmar_adtr_archive *a,size_t i,const char **unit,vmar_adtr_artifact_policy *policy);
/* Copies actual bytes, including mismatches. Do not use for sensitive artifacts
 * unless storage is authorized. Append-only through this API, not signed. */
vmar_adtr_status vmar_adtr_archive_verify(vmar_adtr_archive *a,const char *id,const char *verifier,const char *context,const void *bytes,size_t len);
size_t vmar_adtr_archive_check_count(const vmar_adtr_archive *a);
vmar_adtr_status vmar_adtr_archive_get_check(const vmar_adtr_archive *a,size_t i,vmar_adtr_check *out);
/* Borrowed verified bytes (including mismatches), valid until archive release. */
vmar_adtr_status vmar_adtr_archive_check_bytes(const vmar_adtr_archive *a,size_t i,const void **bytes,size_t *len);
/* Binary canonical snapshot; import replays checks from bytes, verifies footer,
 * rejects extra/truncated data; out unchanged on failure. Caller owns stream. */
vmar_adtr_status vmar_adtr_archive_write(const vmar_adtr_archive *a,FILE *stream);
vmar_adtr_status vmar_adtr_archive_read(FILE *stream,vmar_adtr_archive **out);
/* Six equal-weight components: source/route, declaration, integrity, justification,
 * schema/unit consistency, recovery (unknown unless compared with a separate ledger).
 * Empty archives have no trace result. No historical threshold. */
vmar_adtr_status vmar_adtr_archive_trace(const vmar_adtr_archive *a,vmar_adtr_trace_result *out);
/* Compare full canonical snapshot with independently recovered ledger. */
vmar_adtr_status vmar_adtr_archive_trace_recovered(const vmar_adtr_archive *a,const vmar_adtr_archive *recovered,vmar_adtr_trace_result *out);
/* F6 dimensions 1..5 supplied independently; dimension 0 replaced by T interval.
 * Returns original conservative F6 result plus tightened interval. */
vmar_adtr_status vmar_adtr_archive_maturity(const vmar_adtr_archive *a,const vmar_adtr_evidence_dimension dimensions[6],const double weights[6],vmar_adtr_trace_maturity *out);
vmar_adtr_status vmar_adtr_archive_maturity_recovered(const vmar_adtr_archive *a,const vmar_adtr_archive *recovered,const vmar_adtr_evidence_dimension dimensions[6],const double weights[6],vmar_adtr_trace_maturity *out);
#ifdef __cplusplus
}
#endif
#endif
