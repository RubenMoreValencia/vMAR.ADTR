#include "fixture_f3.h"
#include "vmar_adtr/ffi.h"

/* Assertions are part of the test contract, even for Release builds. */
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static const double VALUES[] = {
    1, .120, .90, .10,
    2, .080, .65, .10,
    3, .050, .40, .08,
    4, .030, .22, .08,
    5, .020, .10, .05
};

int main(void) {
    assert(vmar_adtr_ffi_abi_version() == VMAR_ADTR_FFI_ABI_VERSION);
    assert(vmar_adtr_ffi_kernel_version() == (0u << 16 | 3u << 8));
    assert(vmar_adtr_ffi_pointer_width() == 8 * sizeof(void *));
    assert(vmar_adtr_ffi_features() == UINT64_C(7));
    uint64_t handle = 0;
    assert(vmar_adtr_ffi_analyze(VALUES, 5, "run-ffi", "loss", "train",
                                 "vmar-ml", &handle) == VMAR_ADTR_OK);
    assert(handle != 0);

    double number = -999.0;
    assert(vmar_adtr_ffi_metric(handle, "transitions", &number) == VMAR_ADTR_OK);
    assert(number == 4.0);
    assert(vmar_adtr_ffi_metric(handle, "pair0.agreement", &number) == VMAR_ADTR_OK);
    assert(number == 1.0);
    assert(vmar_adtr_ffi_metric(handle, "regression_r2", &number) == VMAR_ADTR_OK);
    assert(number > .95 && number < 1.0);
    number = -999.0;
    assert(vmar_adtr_ffi_metric(handle, "nonexistent", &number) == VMAR_ADTR_ERR_NOT_FOUND);
    assert(number == -999.0);

    uint64_t required = 0;
    assert(vmar_adtr_ffi_copy_text(handle, "coupling_class", NULL, 0, &required) == VMAR_ADTR_OK);
    char small[3] = {'Z', 'Z', 'Z'};
    assert(vmar_adtr_ffi_copy_text(handle, "coupling_class", small, sizeof(small),
                                  &required) == VMAR_ADTR_FFI_ERR_BUFFER);
    assert(small[0] == 'Z' && small[2] == 'Z');
    char full[128] = {0};
    assert(required <= sizeof(full));
    assert(vmar_adtr_ffi_copy_text(handle, "coupling_class", full, sizeof(full),
                                  &required) == VMAR_ADTR_OK);
    assert(strcmp(full, "acoplamiento_interpretado_fuerte") == 0);
    assert(vmar_adtr_ffi_copy_text(handle, "run_id", full, sizeof(full),
                                  &required) == VMAR_ADTR_OK);
    assert(strcmp(full, "run-ffi") == 0);
    assert(vmar_adtr_ffi_copy_text(handle, "pair1.coordination_class", full,
                                  sizeof(full), &required) == VMAR_ADTR_OK);
    assert(strcmp(full, "coordinacion_direccional_moderada") == 0);

    uint64_t invalid = UINT64_C(123456789);
    assert(vmar_adtr_ffi_analyze(VALUES, 3, "bad", "loss", "test", "engine",
                                 &invalid) == VMAR_ADTR_ERR_INSUFFICIENT);
    assert(invalid == UINT64_C(123456789));
    double broken[20];
    for (size_t i = 0; i < 20; ++i) broken[i] = VALUES[i];
    broken[7] = NAN;
    assert(vmar_adtr_ffi_analyze(broken, 5, "bad", "loss", "test", "engine",
                                 &invalid) == VMAR_ADTR_ERR_NUMERIC);
    assert(invalid == UINT64_C(123456789));
    assert(vmar_adtr_ffi_analyze(VALUES, 5, NULL, "loss", "test", "engine",
                                 &invalid) == VMAR_ADTR_ERR_ARGUMENT);

    assert(vmar_adtr_ffi_release(handle) == VMAR_ADTR_OK);
    assert(vmar_adtr_ffi_release(handle) == VMAR_ADTR_FFI_ERR_HANDLE);
    assert(vmar_adtr_ffi_metric(handle, "transitions", &number) == VMAR_ADTR_FFI_ERR_HANDLE);
    assert(vmar_adtr_ffi_copy_text(handle, "run_id", full, sizeof(full),
                                  &required) == VMAR_ADTR_FFI_ERR_HANDLE);
    assert(vmar_adtr_ffi_status_message(VMAR_ADTR_FFI_ERR_HANDLE, full,
                                        sizeof(full), &required) == VMAR_ADTR_OK);
    assert(strstr(full, "released") != NULL);
    puts("test_ffi PASS");
    return 0;
}
