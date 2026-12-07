#ifndef VMAR_ADTR_ENGINE_OBSERVATION_H
#define VMAR_ADTR_ENGINE_OBSERVATION_H
#include "trajectory_archive.h"
#define VMAR_ADTR_ENGINE_PROFILE "engine_observation_v1"
/* Scalar observations: schema/units stay channel-specific. Missing channels
 * are omitted, never replaced by zero. Evidence bytes are caller supplied.
 * Builds a new archive atomically; no engine dependency or intervention. */
typedef struct {
 const char *engine,*revision,*run,*object,*channel,*record,*parent;
 const char *context,*unit,*coordinate_unit,*route;
 vmar_adtr_coordinate_kind coordinate_kind;
 double coordinate,value;
 const void *evidence; size_t evidence_size;
} vmar_adtr_engine_sample;
vmar_adtr_status vmar_adtr_engine_archive(const vmar_adtr_engine_sample *samples,size_t count,vmar_adtr_archive **out);
#endif
