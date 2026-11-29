#include "vmar_adtr/adtr.h"

#include <stdio.h>

int main(void) {
    vmar_adtr_model *model = NULL;
    if (vmar_adtr_model_create(&model) != VMAR_ADTR_OK) return 1;

    const vmar_adtr_projection readings[] = {
        {"loss", "S_apr", "training loss", "learning signal", "measure error",
         "learning", "run-01/loss", "observed trajectory"},
        {"loss", "S_ctrl", "loss trend", "diagnostic", "observe correction",
         "control", "run-01/loss-trend", "interpretative projection"},
        {"loss", "S_learned", "summary", "relational signal", "describe trajectory",
         "learned", "run-01/summary", "interpretative projection"},
        {"eta", "S_apr", "learning rate", "parameter", "regulate update",
         "learning", "run-01/eta", "observed parameter"},
        {"eta", "S_ctrl", "rate trend", "diagnostic", "observe correction",
         "control", "run-01/eta-trend", "interpretative projection"}
    };
    for (size_t i = 0; i < sizeof(readings) / sizeof(readings[0]); ++i) {
        if (vmar_adtr_model_append(model, &readings[i]) != VMAR_ADTR_OK) {
            vmar_adtr_model_release(model);
            return 2;
        }
    }
    if (vmar_adtr_model_seal(model) != VMAR_ADTR_OK) return 3;

    vmar_adtr_point_metrics referential = {0};
    vmar_adtr_transform_metrics transforms = {0};
    size_t edges = 0;
    if (vmar_adtr_point_metrics_compute(model, "loss", &referential) != VMAR_ADTR_OK ||
        vmar_adtr_transform_metrics_compute(model, "loss", &transforms) != VMAR_ADTR_OK ||
        vmar_adtr_graph_edge_count(model, &edges) != VMAR_ADTR_OK) {
        vmar_adtr_model_release(model);
        return 4;
    }

    printf("profile=%s point=loss projections=%zu systems=%zu K=%zu edges=%zu\n",
           vmar_adtr_profile(), referential.row_count,
           referential.reference_coverage, transforms.total, edges);
    vmar_adtr_model_release(model);
    return 0;
}
