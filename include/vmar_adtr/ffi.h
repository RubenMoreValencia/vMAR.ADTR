#ifndef VMAR_ADTR_FFI_H
#define VMAR_ADTR_FFI_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* F4.0 foreign-language boundary. Numeric 64-bit tokens are NOT pointers;
 * invalid and released tokens are rejected. No C struct layout is exported. */
#define VMAR_ADTR_FFI_ABI_MAJOR UINT32_C(1)
#define VMAR_ADTR_FFI_ABI_MINOR UINT32_C(0)
#define VMAR_ADTR_FFI_ABI_VERSION ((VMAR_ADTR_FFI_ABI_MAJOR << 16) | VMAR_ADTR_FFI_ABI_MINOR)
#define VMAR_ADTR_FFI_FEATURE_DYNAMICS UINT64_C(1)
#define VMAR_ADTR_FFI_FEATURE_CONTEXT UINT64_C(2)
#define VMAR_ADTR_FFI_FEATURE_PAIR_DETAILS UINT64_C(4)

enum {
    VMAR_ADTR_FFI_ERR_HANDLE = 1001,
    VMAR_ADTR_FFI_ERR_BUFFER = 1002
};

uint32_t vmar_adtr_ffi_abi_version(void);
uint32_t vmar_adtr_ffi_kernel_version(void);
uint64_t vmar_adtr_ffi_features(void);
uint32_t vmar_adtr_ffi_pointer_width(void);

/* Flat row-major doubles: [iteration, loss, gradient_norm, eta] repeated
 * count times. The call copies its input into temporary C-owned memory,
 * analyzes synchronously, and retains only a detached report + metadata.
 * out_handle remains unchanged on any failure. */
int32_t vmar_adtr_ffi_analyze(const double *rows, uint64_t count,
                             const char *run_id, const char *variable_id,
                             const char *dataset_id, const char *source_engine,
                             uint64_t *out_handle);
int32_t vmar_adtr_ffi_release(uint64_t handle);

/* Supported documented metric keys: transitions, level4_present,
 * level4_relation_count, level5_present, criteria_met, criteria_score,
 * relative_loss_reduction, relative_gradient_reduction,
 * relative_eta_change, rule_correlation, improvement_fraction,
 * improved_gradient_decreased_fraction, eta_nonincreasing_fraction,
 * complete_pattern_fraction, regression_r2, regression_slope,
 * regression_intercept, and pair{0,1,2}.{agreement,correlation,coincidences}.
 * NAN is a valid successful return for unavailable metrics. */
int32_t vmar_adtr_ffi_metric(uint64_t handle, const char *key, double *out);

/* Supported text keys: run_id, variable_id, dataset_id, source_engine,
 * stabilization_pattern, level4_decision, level5_decision, rule_class,
 * consistency_class, dependence_class, coupling_class, and
 * pair{0,1,2}.{first,second,coordination_class,correlation_class,level4_relation}.
 * Query required capacity (including NUL) with buffer=NULL, capacity=0.
 * Buffer capacity is uint64_t bytes. A short buffer is left untouched. */
int32_t vmar_adtr_ffi_copy_text(uint64_t handle, const char *key,
                               char *buffer, uint64_t capacity,
                               uint64_t *required);
int32_t vmar_adtr_ffi_status_message(int32_t code, char *buffer,
                                    uint64_t capacity, uint64_t *required);

#ifdef __cplusplus
}
#endif
#endif
