#ifndef VMAR_ADTR_ENGINE_OBSERVATION_V2_H
#define VMAR_ADTR_ENGINE_OBSERVATION_V2_H
#include "trajectory_archive.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_ADTR_ENGINE_PROFILE_V2 "engine_observation_v2"
/* Caller supplies producer fingerprint and evidence; no authenticity claim.
 * Identity includes engine and source fingerprint; run and channel explicit.
 * F7 supports vector states and label coordinates; categorical/structural
 * events use schema plus explicit representation and evidence, not fake numbers. */
typedef struct {
 const char *engine,*revision,*fingerprint;
 vmar_adtr_observation observation;
 const char *coordinate_unit;
 const void *evidence;
 size_t evidence_size;
} vmar_adtr_engine_sample_v2;
vmar_adtr_status vmar_adtr_engine_archive_v2(const vmar_adtr_engine_sample_v2 *samples,size_t count,vmar_adtr_archive **out);
#ifdef __cplusplus
}
#endif
#endif
