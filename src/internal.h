#ifndef VMAR_ADTR_INTERNAL_H
#define VMAR_ADTR_INTERNAL_H

#include "vmar_adtr/adtr.h"
#include <stdint.h>
#include <string.h>

typedef struct vmar_adtr_row {
    char *fields[8];
} vmar_adtr_row;

struct vmar_adtr_model {
    vmar_adtr_row *rows;
    size_t length;
    size_t capacity;
    int sealed;
};

static inline int vmar_adtr_same(const char *a, const char *b) {
    return a != NULL && b != NULL && strcmp(a, b) == 0;
}

static inline vmar_adtr_status vmar_adtr_require_sealed(const vmar_adtr_model *m) {
    if (m == NULL) return VMAR_ADTR_ERR_ARGUMENT;
    return m->sealed ? VMAR_ADTR_OK : VMAR_ADTR_ERR_STATE;
}

/* Internal operation on first-occurrence-ordered point identifiers. */
size_t vmar_adtr_unique_points(const vmar_adtr_model *m);
const char *vmar_adtr_nth_point(const vmar_adtr_model *m, size_t index);
size_t vmar_adtr_count_rows_for(const vmar_adtr_model *m, const char *point);
const vmar_adtr_row *vmar_adtr_nth_row_for(const vmar_adtr_model *m,
                                         const char *point, size_t index);

#endif
