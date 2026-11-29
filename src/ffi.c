#include "vmar_adtr/ffi.h"
#include "vmar_adtr/dynamics.h"

#include <math.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Registry-backed, generation-monotone token ownership. Registry operations
 * only hold a C11 atomic_flag lock while copying scalar/label data. */
typedef struct report_entry {
    uint64_t id;
    vmar_adtr_dynamic_report report;
    char *run_id;
    char *variable_id;
    char *dataset_id;
    char *source_engine;
    struct report_entry *next;
} report_entry;

static atomic_flag entry_lock = ATOMIC_FLAG_INIT;
static report_entry *entry_head = NULL;
static uint64_t next_id = UINT64_C(1);

static void lock_entries(void) {
    while (atomic_flag_test_and_set_explicit(&entry_lock, memory_order_acquire)) { }
}
static void unlock_entries(void) {
    atomic_flag_clear_explicit(&entry_lock, memory_order_release);
}

static report_entry *find_locked(uint64_t id) {
    for (report_entry *e = entry_head; e != NULL; e = e->next)
        if (e->id == id) return e;
    return NULL;
}

static char *copy_name(const char *s) {
    if (s == NULL || s[0] == '\0') return NULL;
    const size_t n = strlen(s);
    if (n == SIZE_MAX) return NULL;
    char *d = malloc(n + 1);
    if (d != NULL) memcpy(d, s, n + 1);
    return d;
}

static void free_entry(report_entry *e) {
    if (e == NULL) return;
    free(e->run_id);
    free(e->variable_id);
    free(e->dataset_id);
    free(e->source_engine);
    free(e);
}

uint32_t vmar_adtr_ffi_abi_version(void) { return VMAR_ADTR_FFI_ABI_VERSION; }
uint32_t vmar_adtr_ffi_kernel_version(void) {
    return (uint32_t)((VMAR_ADTR_VERSION_MAJOR << 16) |
                      (VMAR_ADTR_VERSION_MINOR << 8) | VMAR_ADTR_VERSION_PATCH);
}
uint64_t vmar_adtr_ffi_features(void) {
    return VMAR_ADTR_FFI_FEATURE_DYNAMICS |
           VMAR_ADTR_FFI_FEATURE_CONTEXT |
           VMAR_ADTR_FFI_FEATURE_PAIR_DETAILS;
}
uint32_t vmar_adtr_ffi_pointer_width(void) { return (uint32_t)(sizeof(void *) * 8); }

int32_t vmar_adtr_ffi_analyze(const double *rows, uint64_t count,
                             const char *run_id, const char *variable_id,
                             const char *dataset_id, const char *source_engine,
                             uint64_t *out_handle) {
    if (rows == NULL || out_handle == NULL || run_id == NULL || variable_id == NULL ||
        dataset_id == NULL || source_engine == NULL || !*run_id || !*variable_id ||
        !*dataset_id || !*source_engine) return VMAR_ADTR_ERR_ARGUMENT;
    if (count < 4) return VMAR_ADTR_ERR_INSUFFICIENT;
    if (count > (uint64_t)(SIZE_MAX / sizeof(vmar_adtr_sample)) ||
        count > (uint64_t)(SIZE_MAX / (4 * sizeof(double)))) return VMAR_ADTR_ERR_OVERFLOW;

    const size_t n = (size_t)count;
    vmar_adtr_sample *samples = malloc(n * sizeof(*samples));
    if (samples == NULL) return VMAR_ADTR_ERR_MEMORY;
    for (size_t i = 0; i < n; ++i) {
        samples[i] = (vmar_adtr_sample){rows[4*i], rows[4*i+1], rows[4*i+2], rows[4*i+3]};
    }
    const vmar_adtr_trajectory t = {
        run_id, variable_id, dataset_id, source_engine, samples, n
    };
    vmar_adtr_dynamic_report result = {0};
    const vmar_adtr_status st = vmar_adtr_dynamics_analyze(&t, &result);
    free(samples);
    if (st != VMAR_ADTR_OK) return st;

    report_entry *e = calloc(1, sizeof(*e));
    if (e == NULL) return VMAR_ADTR_ERR_MEMORY;
    e->run_id = copy_name(run_id);
    e->variable_id = copy_name(variable_id);
    e->dataset_id = copy_name(dataset_id);
    e->source_engine = copy_name(source_engine);
    if (!e->run_id || !e->variable_id || !e->dataset_id || !e->source_engine) {
        free_entry(e);
        return VMAR_ADTR_ERR_MEMORY;
    }
    e->report = result;
    lock_entries();
    if (next_id == UINT64_MAX) {
        unlock_entries();
        free_entry(e);
        return VMAR_ADTR_ERR_OVERFLOW;
    }
    e->id = next_id++;
    e->next = entry_head;
    entry_head = e;
    *out_handle = e->id;
    unlock_entries();
    return VMAR_ADTR_OK;
}

int32_t vmar_adtr_ffi_release(uint64_t handle) {
    if (handle == 0) return VMAR_ADTR_FFI_ERR_HANDLE;
    lock_entries();
    report_entry **cur = &entry_head;
    while (*cur != NULL && (*cur)->id != handle) cur = &(*cur)->next;
    if (*cur == NULL) {
        unlock_entries();
        return VMAR_ADTR_FFI_ERR_HANDLE;
    }
    report_entry *removed = *cur;
    *cur = removed->next;
    unlock_entries();
    free_entry(removed);
    return VMAR_ADTR_OK;
}

static int choose_pair(const char *key, const char **remainder) {
    if (strncmp(key, "pair", 4) || key[4] < '0' || key[4] > '2' || key[5] != '.')
        return -1;
    *remainder = key + 6;
    return key[4] - '0';
}

static int lookup_number(const vmar_adtr_dynamic_report *r,
                         const char *key, double *out) {
#define NUMBER(NAME, VALUE) if (strcmp(key, (NAME)) == 0) { *out = (double)(VALUE); return 1; }
    NUMBER("transitions", r->transitions)
    NUMBER("level4_present", r->level4_present)
    NUMBER("level4_relation_count", r->level4_relation_count)
    NUMBER("level5_present", r->level5_present)
    NUMBER("criteria_met", r->criteria_met)
    NUMBER("criteria_score", r->criteria_score)
    NUMBER("relative_loss_reduction", r->relative_loss_reduction)
    NUMBER("relative_gradient_reduction", r->relative_gradient_reduction)
    NUMBER("relative_eta_change", r->relative_eta_change)
    NUMBER("rule_correlation", r->rule_correlation)
    NUMBER("improvement_fraction", r->improvement_fraction)
    NUMBER("improved_gradient_decreased_fraction", r->improved_gradient_decreased_fraction)
    NUMBER("eta_nonincreasing_fraction", r->eta_nonincreasing_fraction)
    NUMBER("complete_pattern_fraction", r->complete_pattern_fraction)
    NUMBER("regression_r2", r->regression_r2)
    NUMBER("regression_slope", r->regression_slope)
    NUMBER("regression_intercept", r->regression_intercept)
#undef NUMBER
    const char *suffix = NULL;
    const int idx = choose_pair(key, &suffix);
    if (idx >= 0) {
        const vmar_adtr_dynamic_pair *p = &r->pairs[idx];
        if (strcmp(suffix, "coincidences") == 0) *out = (double)p->coincidences;
        else if (strcmp(suffix, "agreement") == 0) *out = p->agreement;
        else if (strcmp(suffix, "correlation") == 0) *out = p->correlation;
        else return 0;
        return 1;
    }
    return 0;
}

int32_t vmar_adtr_ffi_metric(uint64_t handle, const char *key, double *out) {
    if (out == NULL || key == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    lock_entries();
    const report_entry *e = find_locked(handle);
    if (e == NULL) { unlock_entries(); return VMAR_ADTR_FFI_ERR_HANDLE; }
    double value = 0;
    const int found = lookup_number(&e->report, key, &value);
    if (found) *out = value;
    unlock_entries();
    return found ? VMAR_ADTR_OK : VMAR_ADTR_ERR_NOT_FOUND;
}

static const char *lookup_text(const report_entry *e, const char *key) {
#define STRING(NAME, VALUE) if (strcmp(key, (NAME)) == 0) return (VALUE);
    STRING("run_id", e->run_id)
    STRING("variable_id", e->variable_id)
    STRING("dataset_id", e->dataset_id)
    STRING("source_engine", e->source_engine)
    STRING("stabilization_pattern", e->report.stabilization_pattern)
    STRING("level4_decision", e->report.level4_decision)
    STRING("level5_decision", e->report.level5_decision)
    STRING("rule_class", e->report.rule_class)
    STRING("consistency_class", e->report.consistency_class)
    STRING("dependence_class", e->report.dependence_class)
    STRING("coupling_class", e->report.coupling_class)
#undef STRING
    const char *suffix = NULL;
    const int idx = choose_pair(key, &suffix);
    if (idx < 0) return NULL;
    const vmar_adtr_dynamic_pair *p = &e->report.pairs[idx];
    if (strcmp(suffix, "first") == 0) return p->first;
    if (strcmp(suffix, "second") == 0) return p->second;
    if (strcmp(suffix, "coordination_class") == 0) return p->coordination_class;
    if (strcmp(suffix, "correlation_class") == 0) return p->correlation_class;
    if (strcmp(suffix, "level4_relation") == 0) return p->level4_relation;
    return NULL;
}

static int32_t copy_string(const char *s, char *buffer,
                           uint64_t capacity, uint64_t *required) {
    if (required == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    const size_t len = strlen(s) + 1;
    *required = (uint64_t)len;
    if (buffer == NULL && capacity == 0) return VMAR_ADTR_OK;
    if (buffer == NULL || capacity < (uint64_t)len) return VMAR_ADTR_FFI_ERR_BUFFER;
    memcpy(buffer, s, len);
    return VMAR_ADTR_OK;
}

int32_t vmar_adtr_ffi_copy_text(uint64_t handle, const char *key,
                               char *buffer, uint64_t capacity, uint64_t *required) {
    if (key == NULL || required == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    lock_entries();
    const report_entry *e = find_locked(handle);
    if (e == NULL) { unlock_entries(); return VMAR_ADTR_FFI_ERR_HANDLE; }
    const char *s = lookup_text(e, key);
    if (s == NULL) { unlock_entries(); return VMAR_ADTR_ERR_NOT_FOUND; }
    const int32_t st = copy_string(s, buffer, capacity, required);
    unlock_entries();
    return st;
}

int32_t vmar_adtr_ffi_status_message(int32_t code, char *buffer,
                                    uint64_t capacity, uint64_t *required) {
    const char *s = code == VMAR_ADTR_FFI_ERR_HANDLE ? "invalid or released handle" :
                    (code == VMAR_ADTR_FFI_ERR_BUFFER ? "buffer too small" :
                     vmar_adtr_status_message((vmar_adtr_status)code));
    return copy_string(s, buffer, capacity, required);
}
