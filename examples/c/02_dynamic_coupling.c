#include "vmar_adtr/dynamics.h"
#include <stdio.h>

int main(void) {
    const vmar_adtr_sample states[] = {
        {1, 0.12, 0.90, 0.10}, {2, 0.08, 0.65, 0.10},
        {3, 0.05, 0.40, 0.08}, {4, 0.03, 0.22, 0.08},
        {5, 0.02, 0.10, 0.05}
    };
    const vmar_adtr_trajectory trace = {
        "f3-demo", "loss", "example-data", "external-engine", states, 5
    };
    vmar_adtr_dynamic_report report = {0};
    const vmar_adtr_status st = vmar_adtr_dynamics_analyze(&trace, &report);
    if (st != VMAR_ADTR_OK) {
        fprintf(stderr, "ADTR-F3: %s\n", vmar_adtr_status_message(st));
        return 1;
    }
    printf("profile=%s transitions=%zu level4=%d level5=%d consistency=%s coupling=%s\n",
           vmar_adtr_profile(), report.transitions, report.level4_present,
           report.level5_present, report.consistency_class, report.coupling_class);
    return 0;
}
