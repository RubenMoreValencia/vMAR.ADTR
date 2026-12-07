#ifndef VMAR_ADTR_CONSUMER_H
#define VMAR_ADTR_CONSUMER_H
#include "network_science.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_ADTR_CONSUMER_PROFILE "scientific_consumer_v1"
/* Paths are borrowed. Output is unchanged on failure. Caller owns objects
 * returned by the underlying API and any output streams. No learning or inference. */
vmar_adtr_status vmar_adtr_consumer_archive_open(const char *path, vmar_adtr_archive **out);
vmar_adtr_status vmar_adtr_consumer_bundle_open(const char *path, vmar_adtr_network_bundle **out);
vmar_adtr_status vmar_adtr_consumer_archive_summary(const char *path, const char *recovered_path, vmar_adtr_trajectory_summary *summary, vmar_adtr_trace_result *trace);
vmar_adtr_status vmar_adtr_consumer_network_summary(const char *path, vmar_adtr_relation_summary *summary, size_t *archives);
vmar_adtr_status vmar_adtr_consumer_network_science(const char *path, const char *recovered_path, const vmar_adtr_network_scope *scope, const vmar_adtr_evidence_dimension *ed, const vmar_adtr_evidence_dimension *rm, const double weights[6], vmar_adtr_network_science *out);
#ifdef __cplusplus
}
#endif
#endif
