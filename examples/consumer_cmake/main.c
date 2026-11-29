/* Independent consumer of the installed vMAR.ADTR C23 FFI (ABI 1.0).
 * No private headers, exported struct layouts, or Python runtime needed. */
#include "vmar_adtr/ffi.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int report_error(const char *operation, int32_t code) {
    char message[256] = {0};
    uint64_t required = 0;
    (void)vmar_adtr_ffi_status_message(code, message, sizeof(message), &required);
    fprintf(stderr, "%s failed (%" PRId32 "): %s\n", operation, code, message);
    return EXIT_FAILURE;
}

int main(void) {
    /* Flat rows: iteration, loss, real gradient norm, learning rate. */
    const double observations[] = {
        1.0, 0.120, 0.90, 0.10,
        2.0, 0.080, 0.65, 0.10,
        3.0, 0.050, 0.40, 0.08,
        4.0, 0.030, 0.22, 0.08,
        5.0, 0.020, 0.10, 0.05
    };
    const uint32_t abi = vmar_adtr_ffi_abi_version();
    if (abi != VMAR_ADTR_FFI_ABI_VERSION) {
        fprintf(stderr, "Unsupported ABI: %" PRIu32 "\n", abi);
        return EXIT_FAILURE;
    }

    uint64_t handle = 0;
    int32_t status = vmar_adtr_ffi_analyze(
        observations, 5, "consumer-demo", "loss", "demonstration",
        "external-c23", &handle);
    if (status != 0) return report_error("analyze", status);

    double transitions = 0.0;
    status = vmar_adtr_ffi_metric(handle, "transitions", &transitions);
    if (status != 0) {
        (void)vmar_adtr_ffi_release(handle);
        return report_error("metric", status);
    }

    uint64_t required = 0;
    status = vmar_adtr_ffi_copy_text(handle, "coupling_class", NULL, 0, &required);
    if (status != 0 || required == 0 || required > SIZE_MAX) {
        (void)vmar_adtr_ffi_release(handle);
        return report_error("text capacity", status);
    }
    char *label = malloc((size_t)required);
    if (!label) {
        (void)vmar_adtr_ffi_release(handle);
        fputs("Allocation failed\n", stderr);
        return EXIT_FAILURE;
    }
    status = vmar_adtr_ffi_copy_text(handle, "coupling_class", label,
                                     required, &required);
    if (status == 0) {
        printf("ffi_abi=%" PRIu32 ".%" PRIu32 " transitions=%.0f coupling=%s\n",
               abi >> 16, abi & UINT32_C(0xFFFF), transitions, label);
    }
    free(label);
    const int32_t release_status = vmar_adtr_ffi_release(handle);
    if (status != 0) return report_error("text", status);
    if (release_status != 0) return report_error("release", release_status);
    return EXIT_SUCCESS;
}
